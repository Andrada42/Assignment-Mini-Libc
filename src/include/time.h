#ifndef __TIME_H__
#define __TIME_H__	1

#ifdef __cplusplus
extern "C" {
#endif

#include <sys/time.h>

int nanosleep(const timespec *rqtp, timespec *rmtp);

#ifdef __cplusplus
}
#endif

#endif
