#ifndef COMMON_H_
#define COMMON_H_

#include "hal_data.h"

#define RECORD_PCM_LENGTH_BYTES    (100000U)

void Audio_Record_Basic_Example();

extern volatile uint8_t Audio_Playback_Complete;
extern volatile uint8_t Audio_Record_Complete;

extern uint16_t record_pcm_data_buffer[RECORD_PCM_LENGTH_BYTES / sizeof(uint16_t)];

#endif                                 /* COMMON_H_ */
