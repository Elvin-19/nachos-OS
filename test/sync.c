#include "userlib/libnachos.h"
#include "userlib/syscall.h"

#ifndef ETUDIANTS_TP
int main(){}
#else

int main() {
    n_printf("--- Testing Semaphores ---\n");
    SemId sem = SemCreate("sem", 0);
    t_error ret = TryP(sem);
    if (ret == -1) {
        n_printf("Semaphore is busy\n");
    } else {
        n_printf("Semaphore is free\n");
    }
    n_printf("Freeing semaphore\n");
    V(sem);
    ret = TryP(sem);
    if (ret == -1) {
        n_printf("Semaphore is busy\n");
    } else {
        n_printf("Semaphore is free\n");
    }
    SemDestroy(sem);

    n_printf("--- Testing Locks ---\n");
    LockId lock = LockCreate("lock");
    LockAcquire(lock);
    LockRelease(lock);
    LockDestroy(lock);

    n_printf("--- Testing Conditions ---\n");
    CondId cond = CondCreate("cond");
    //CondWait(cond);
    CondSignal(cond);

    return 0;
}

#endif //ETUDIANTS_TP