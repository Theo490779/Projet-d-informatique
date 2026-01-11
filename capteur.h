#ifndef CAPTEUR_H
#define CAPTEUR_H

#include "paquet.h"
#include <stdio.h>

typedef struct {
    float batterie;
    float x, y;
    Paquet* buffer_tete;
    int buffer_usage;
    int total_transmis;
} Capteur;

void init_capteur(Capteur* c);
void produire_paquet(Capteur* c, long timestamp);
void transmettre_paquets(Capteur* c, FILE* log_file);
void afficher_etat(Capteur* c);
void liberer_capteur(Capteur* c);

void sauvegarder_etat(Capteur* c, const char* fichier);
int charger_etat(Capteur* c, const char* fichier);

#endif
