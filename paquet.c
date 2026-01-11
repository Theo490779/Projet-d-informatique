#include "paquet.h"
#include <stdlib.h>

Paquet* creer_paquet(int id, float humidite, int temps) {
    Paquet* p = malloc(sizeof(Paquet));
    if (!p) return NULL;
    p->id = id;
    p->humidite_degres = humidite;
    p->temps_secondes = temps;
    p->suivant = NULL;
    return p;
}

void liberer_paquet(Paquet* p) {
    if (p) free(p);
}
