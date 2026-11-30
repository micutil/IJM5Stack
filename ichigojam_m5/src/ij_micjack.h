#ifndef __IJ_MICJACK_H__
#define __IJ_MICJACK_H__

#include <stdint.h>

void ij_micjack_init(void);
void ij_micjack_loop(void);
void ij_micjack_feed_byte(uint8_t b);

#endif
