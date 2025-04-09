#include "userlib/libnachos.h"


#ifndef ETUDIANTS_TP
int main(){}
#else



SemId sem ;

int main() {
    SemId sem = SemCreate("semProd", 0);
    if (TryP(sem) == -1) {
        n_printf("Test OK : Semaphore is busy \n");
    }
    else {
        n_printf("Test KO : Semaphore is busy but TryP succeed \n");
    }
    V(sem);
    if(TryP(sem) == -1) {
        n_printf("Test KO : Semaphore is free but TryP failed \n");
    }
    else {
        n_printf("Test OK : Semaphore is free \n");
    }

    SemDestroy(sem);
    
}


#endif //ETUDIANTS_TP