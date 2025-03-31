#include "userlib/syscall.h"
#include "userlib/libnachos.h"


#ifndef ETUDIANTS_TP
int main(){}
#else

#define N 3

int ressource_grave_importante = 42;
LockId lock;

void threadFunction1() {
    for (int i = 0; i < N; i++) {
        LockAcquire(lock);
        n_printf("Thread 0 acquired lock\n");
    
        n_printf("Thread 0 in critical section\n");
        ressource_grave_importante++;
        n_printf("Thread 0 incremented resource to %d\n", ressource_grave_importante);
        LockRelease(lock);
        n_printf("Thread 0 released lock\n");
    }

}


void threadFunction2() {
    for (int i = 0; i < N; i++) {
        LockAcquire(lock);
        n_printf("Thread 1 acquired lock\n");
    
        n_printf("Thread 1 in critical section\n");
        ressource_grave_importante--;
        n_printf("Thread 1 incremented resource to %d\n", ressource_grave_importante);
        LockRelease(lock);
        n_printf("Thread 1 released lock\n");
    }

}


int main() {
    lock = LockCreate("lock");
    threadCreate("proc1", threadFunction2);
    threadFunction1();
    
/*
    if (LockDestroy(lock)) {
        n_printf("Lock destroyed successfully\n");
    } else {
        n_printf("Failed to destroy lock\n");
    }*/
    
}

#endif //ETUDIANTS_TP

