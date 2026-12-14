/*
 * The YM2413 interface src/YM2413.cpp expects, on top of emu2413 (MIT).
 *
 * Added for Gamuroid, copyright (C) 2026 dmnhat97, GPL-3.0-or-later like the rest of Gearsystem.
 */
#ifndef YM2413_ADAPTER_H
#define YM2413_ADAPTER_H

#include "emu2413.h"

/* Save state of the chip. Pointers inside opll are cleared on save and rebuilt by YM2413ValidateContext(). */
typedef struct {
  unsigned char address;
  unsigned char status;
  OPLL opll;
} YM2413_OPLL;

#ifdef __cplusplus
extern "C" {
#endif

void YM2413Init(void);
void YM2413ResetChip(void);
int YM2413Update(void);
void YM2413Write(unsigned int a, unsigned int v);
unsigned int YM2413Read(void);
/* Returns a copy of the state. Write a loaded state over it, then call YM2413ValidateContext(). */
unsigned char *YM2413GetContextPtr(void);
unsigned int YM2413GetContextSize(void);
void YM2413ValidateContext(void);

#ifdef __cplusplus
}
#endif

#endif
