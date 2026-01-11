#ifndef PAQUET_H
#define PAQUET_H

typedef struct Paquet {
    int id;
    float humidite_degres;
    int temps_secondes;
    struct Paquet* suivant;
} Paquet;

Paquet* creer_paquet(int id, float humidite, int temps);
void liberer_paquet(Paquet* p);

#endif
