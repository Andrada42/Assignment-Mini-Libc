#ifndef __SYS_TIME_H__      /* nu il numim tot TIME_H pt. ca pot exista conflicte cu ../time.h */
#define __SYS_TIME_H__	1

#ifdef __cplusplus
extern "C" {
#endif

#include <sys/types.h>

typedef struct timespec {
        time_t          tv_sec;        /* secunde */
        suseconds_t     tv_nsec;       /* nanosecunde */
} timespec;

#ifdef __cplusplus
}
#endif

#endif
