#ifdef ETUDIANTS_TP

#include "userlib/syscall.h"
#include "userlib/libnachos.h"

#define N 3

int ressource_grave_importante[N] = {0};
SemId semProd ;
SemId semCons ;

void producteur(){
    int i_plein = -1;
    while(1){
        P(semProd);
        ressource_grave_importante[++i_plein%N] = i_plein;
        V(semCons);
    }
}

void consommateur(){
    int i_plein = -1;
    int info;
    while(1){
        P(semCons);
        info = ressource_grave_importante[++i_plein%N];
        V(semProd);
        n_printf("info = %d\n", info);
        
    }
    

}
int main() {
    semProd = SemCreate("semProd", N);
    semCons = SemCreate("semCons", 0);
    ThreadId thread_producteur = threadCreate("sort", producteur);
    ThreadId thread_consommateur = threadCreate("sort", consommateur);



}


#endif //ETUDIANTS_TP