#include "userlib/syscall.h"
#include "userlib/libnachos.h"


#ifndef ETUDIANTS_TP
int main(){}
#else

#define NB_RDV_THREADS 3

CondId cond;
SemId sem;
LockId mutex;

int id_thread = 1;

void rdv_thread() {
    n_printf("Hello, I'm the thread %d !\n", id_thread);
    LockAcquire(mutex);
    id_thread++;
    LockRelease(mutex);
    
    //Telling the leading thread that I am ready
    V(sem);
    //Waiting for the leader to tell me to go
    CondWait(cond);
}

void leader_thread() {
    for(int i = 0; i < NB_RDV_THREADS; i++) {
        P(sem);
    }
    LockAcquire(mutex);
    n_printf("All threads are ready, let's go!\n");
    LockRelease(mutex);
    CondBroadcast(cond);
}

int main() {
    mutex = LockCreate("mutex");
    cond = CondCreate("cond");
    sem = SemCreate("sem", NB_RDV_THREADS );
    int i;
    for (i = 0; i < NB_RDV_THREADS; i++) {
        threadCreate("rdv_thread", rdv_thread);
    }
    leader_thread();
}

#endif // ETUDIANTS_TP