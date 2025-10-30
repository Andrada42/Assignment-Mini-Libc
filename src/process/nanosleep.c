#include <time.h>           // Header-ul unde e declarata functia sleep()
#include <internal/syscall.h>
#include <errno.h>

int nanosleep(const timespec *rqtp, timespec *rmtp) {
    // Pune in asteptare procesul pentru seconds secunde reale
    // OBS: Nu exista syscall numit sleep ci doar nanosleep => ne folosim de el
    //      => avem nevoie de structura timespec care se afla in ???
    // OBS: seteaza erori
    long ret = syscall(__NR_nanosleep, rqtp, rmtp);

    if (ret < 0) {
        errno = -ret;
        return -1;
    }
    return (int)ret;       // Succes => ret = 0
}
