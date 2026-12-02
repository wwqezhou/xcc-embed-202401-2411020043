#pragma once
/* Set LAB3_PROFILE to BASELINE, ARR_TEST or FAST_BLINK. */
#define BASELINE   0
#define ARR_TEST   1
#define FAST_BLINK 2
#ifndef LAB3_PROFILE
#define LAB3_PROFILE BASELINE
#endif
void App_Start(void);
void App_Run(void);
