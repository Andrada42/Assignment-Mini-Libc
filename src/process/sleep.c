#include <unistd.h>     // Header-ul unde e declarata functia sleep()
#include <internal/syscall.h>
#include <time.h>       // sau sys/time.h, unde e definit timespec

unsigned int sleep(unsigned int seconds) {
    // Pune in asteptare procesul pentru seconds secunde reale
    // OBS: Nu exista syscall numit sleep ci doar nanosleep => ne folosim de el
    //      => avem nevoie de structura timespec care se afla in ???
    // OBS: Normal, nu seteaza erori
    //      Checkerul pare sa impuna folosirea functiei nanosleep din time.h
    //      in loc de syscall-ul nanosleep
    timespec rqt = {seconds, 0};    // timp cerut (requested time)
    timespec rem;                   // timp ramas (remaining time)

    long ret  = nanosleep(&rqt, &rem);
           // = syscall(__NR_nanosleep, &ts, &rem);

    if (ret < 0)
        return (unsigned int)rem.tv_sec;  // Numarul de secunde ramase, fiind intrerupta de un semnal

    return (unsigned int)ret;       // Succes => ret = 0
}
