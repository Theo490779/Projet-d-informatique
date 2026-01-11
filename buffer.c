#include "buffer.h"
#include <stdlib.h>
#include <stdio.h>

void init_buffer(Buffer* b) {
    b->batterie_pct = 100.0;
    b->x = 200.0;
    b->y = 150.0;
    b->tete = NULL;
    b->usage = 0;
}

void ajouter_paquet(Buffer* b, Paquet* nouveau) {
    if (!nouveau) return;

    printf("Humidite %.1f%% prise a %ds\n", nouveau->humidite_degres, nouveau->temps_secondes);

    if (b->usage < 5) {
        if (!b->tete) {
            b->tete = nouveau;
        } else {
            Paquet* temp = b->tete;
            while (temp->suivant) temp = temp->suivant;
            temp->suivant = nouveau;
        }
        b->usage++;
    } else {
        printf("ALERTE : Memoire saturee. Suppression du paquet ID %d pour liberer de l'espace.\n", b->tete->id);
        Paquet* ancien = b->tete;
        b->tete = b->tete->suivant;
        liberer_paquet(ancien);

        Paquet* temp = b->tete;
        while (temp->suivant) temp = temp->suivant;
        temp->suivant = nouveau;
    }
}

void afficher_buffer(Buffer* b) {
    printf("=== BUFFER === Batterie: %.1f%%, Paquets: %d\n", b->batterie_pct, b->usage);
}

void liberer_buffer(Buffer* b) {
    Paquet* courant = b->tete;
    while (courant) {
        Paquet* suivant = courant->suivant;
        liberer_paquet(courant);
        courant = suivant;
    }
    b->tete = NULL;
    b->usage = 0;
}

// Sauvegarde binaire
void sauvegarder_etat(Buffer* b, const char* fichier) {
    FILE* f = fopen(fichier, "wb");
    if (!f) return;

    fwrite(&b->batterie_pct, sizeof(float), 1, f);
    fwrite(&b->x, sizeof(float), 1, f);
    fwrite(&b->y, sizeof(float), 1, f);
    fwrite(&b->usage, sizeof(int), 1, f);

    Paquet* courant = b->tete;
    while (courant) {
        fwrite(courant, sizeof(Paquet), 1, f);
        courant = courant->suivant;
    }
    fclose(f);
}

// Chargement binaire
void charger_etat(Buffer* b, const char* fichier) {
    FILE* f = fopen(fichier, "rb");
    if (!f) return;

    fread(&b->batterie_pct, sizeof(float), 1, f);
    fread(&b->x, sizeof(float), 1, f);
    fread(&b->y, sizeof(float), 1, f);
    fread(&b->usage, sizeof(int), 1, f);

    b->tete = NULL;
    Paquet* dernier = NULL;
    for (int i = 0; i < b->usage; i++) {
        Paquet* p = malloc(sizeof(Paquet));
        fread(p, sizeof(Paquet), 1, f);
        p->suivant = NULL;
        if (!b->tete) b->tete = p;
        else dernier->suivant = p;
        dernier = p;
    }
    fclose(f);
}
