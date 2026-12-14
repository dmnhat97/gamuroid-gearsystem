/*
 * The YM2413 interface src/YM2413.cpp expects, on top of emu2413 (MIT).
 *
 * Added for Gamuroid, copyright (C) 2026 dmnhat97, GPL-3.0-or-later like the rest of Gearsystem.
 */
#include "ym2413_adapter.h"

#include <string.h>

#define YM_CLOCK 3579545
#define YM_SLOTS 18
/* Brings emu2413 to the level src/Audio.cpp mixes with the PSG. */
#define YM_GAIN 2

static OPLL *chip;
static unsigned char address;
static unsigned char status;
static YM2413_OPLL context;

void YM2413Init(void) {
  /* clock / 72 is the chip's own sample rate, so emu2413 does no resampling. */
  if (!chip)
    chip = OPLL_new(YM_CLOCK, YM_CLOCK / 72);
}

void YM2413ResetChip(void) {
  OPLL_reset(chip);
  OPLL_resetPatch(chip, OPLL_2413_TONE);
  address = 0;
  status = 0;
}

int YM2413Update(void) {
  int out = chip ? OPLL_calc(chip) * YM_GAIN : 0;
  return out > 32767 ? 32767 : out < -32768 ? -32768 : out;
}

/* Ports: 0xF0 register number, 0xF1 register value, 0xF2 the FM unit's detection latch. */
void YM2413Write(unsigned int a, unsigned int v) {
  if (a & 2)
    status = v & 1;
  else if (a & 1)
    OPLL_writeReg(chip, address, (uint8_t)v);
  else
    address = v & 0x3f;
}

unsigned int YM2413Read(void) { return 0xf8 | status; }

unsigned int YM2413GetContextSize(void) { return sizeof(context); }

unsigned char *YM2413GetContextPtr(void) {
  int i;
  memset(&context, 0, sizeof(context));
  context.address = address;
  context.status = status;
  if (chip) {
    memcpy(&context.opll, chip, sizeof(OPLL));
    context.opll.conv = NULL;
    for (i = 0; i < YM_SLOTS; i++) {
      context.opll.slot[i].patch = NULL;
      context.opll.slot[i].wave_table = NULL;
    }
  }
  return (unsigned char *)&context;
}

void YM2413ValidateContext(void) {
  OPLL *in = &context.opll;
  OPLL_PATCH user[2];
  int i;

  if (!chip)
    return;
  address = context.address & 0x3f;
  status = context.status & 1;

  /* What does not change while a game runs comes from this chip, not from the file. */
  in->clk = chip->clk;
  in->rate = chip->rate;
  in->chip_type = chip->chip_type;
  in->inp_step = chip->inp_step;
  in->out_step = chip->out_step;
  in->inp_recip = chip->inp_recip;
  in->inp_shift = chip->inp_shift;
  in->out_time %= in->inp_step;
  in->conv = NULL;
  in->mask = 0;
  memcpy(in->pan, chip->pan, sizeof(in->pan));
  memcpy(in->pan_fine, chip->pan_fine, sizeof(in->pan_fine));

  /* A damaged file must not index outside emu2413's tables. */
  for (i = 0; i < 9; i++)
    if (in->patch_number[i] < 0 || in->patch_number[i] > 18)
      in->patch_number[i] = 0;
  for (i = 0; i < YM_SLOTS; i++) {
    OPLL_SLOT *slot = &in->slot[i];
    slot->number = chip->slot[i].number;
    slot->type = (slot->type & 1) == (chip->slot[i].type & 1) ? slot->type & 3 : chip->slot[i].type;
    slot->blk_fnum &= 0xfff;
    slot->fnum &= 0x1ff;
    slot->blk &= 7;
    slot->volume &= 0x3f;
    slot->eg_rate_h &= 15;
    slot->eg_rate_l &= 3;
    slot->eg_shift &= 15;
    if (slot->eg_out > 127)
      slot->eg_out = 127;
  }

  OPLL_load_state(chip, (const uint8_t *)in, sizeof(OPLL));
  /* The tone table is fixed except tone 0, which registers 0 to 7 define. */
  OPLL_resetPatch(chip, OPLL_2413_TONE);
  OPLL_dumpToPatch(chip->reg, user);
  OPLL_copyPatch(chip, 0, &user[0]);
  OPLL_copyPatch(chip, 1, &user[1]);
  OPLL_forceRefresh(chip);
}
