#include "userlib/libnachos.h"
#include "userlib/syscall.h"

int main() {
    n_printf("--- Testing Semaphores ---\n");
    SemId sem = SemCreate("sem", 1);
    P(sem);
    V(sem);
    SemDestroy(sem);

    n_printf("--- Testing Locks ---\n");
    LockId lock = LockCreate("lock");
    LockAcquire(lock);
    LockRelease(lock);
    LockDestroy(lock);

    n_printf("--- Testing Conditions ---\n");
    CondId cond = CondCreate("cond");
    CondWait(cond);
    CondSignal(cond);

    return 0;
}