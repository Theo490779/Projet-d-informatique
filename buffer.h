#ifndef BUFFER_H
#define BUFFER_H

#include "paquet.h"
#include <stdio.h>

typedef struct {
    float batterie_pct;
    float x, y;
    Paquet* tete;
    int usage;
} Buffer;

void init_buffer(Buffer* b);
void ajouter_paquet(Buffer* b, Paquet* p);
void afficher_buffer(Buffer* b);
void liberer_buffer(Buffer* b);

void sauvegarder_etat(Buffer* b, const char* fichier);
void charger_etat(Buffer* b, const char* fichier);

#endif
