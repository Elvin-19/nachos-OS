#include "userlib/syscall.h"
#include "userlib/libnachos.h"

#ifndef ETUDIANTS_TP
int main() {}
#else

#define NB_RDV_THREADS 3

CondId cond;
SemId sem;
LockId mutex;

int id_thread = 1;

void rdv_thread() {
    int local_id;

    LockAcquire(mutex);
    local_id = id_thread; // Capturer l'identifiant localement pour éviter les conflits
    id_thread++;
    LockRelease(mutex);

    n_printf("Hello, I'm the thread %d!\n", local_id);

    // Signaler au thread leader que ce thread est prêt
    V(sem);

    // Attendre que le leader donne le signal pour continuer
    LockAcquire(mutex);
    CondWait(cond);
    LockRelease(mutex);

    n_printf("Thread %d is proceeding!\n", local_id);
}

void leader_thread() {
    // Attendre que tous les threads soient prêts
    for (int i = 0; i < NB_RDV_THREADS; i++) {
        P(sem);
    }

    LockAcquire(mutex);
    n_printf("All threads are ready, let's go!\n");
    CondBroadcast(cond); // Réveiller tous les threads
    LockRelease(mutex);
}

int main() {
    // Initialisation des primitives de synchronisation
    mutex = LockCreate("mutex");
    cond = CondCreate("cond");
    sem = SemCreate("sem", 0); // Initialisé à 0 pour attendre les threads

    // Création des threads
    for (int i = 0; i < NB_RDV_THREADS; i++) {
        threadCreate("rdv_thread", rdv_thread);
    }

    // Exécution du thread leader
    leader_thread();

    // Nettoyage des ressources
    LockDestroy(mutex);
    CondDestroy(cond);
    SemDestroy(sem);

    return 0;
}

#endif // ETUDIANTS_TP