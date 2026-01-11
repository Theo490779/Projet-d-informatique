#include "capteur.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

void init_capteur(Capteur* c) {
    c->batterie = 100.0;
    c->x = 50.0;
    c->y = 50.0;
    c->buffer_tete = NULL;
    c->buffer_usage = 0;
    c->total_transmis = 0;
}

void produire_paquet(Capteur* c, long timestamp) {
    if (!c) return;

    float valeur = (float)(rand() % 1001) / 10.0;
    Paquet* nouveau = creer_paquet(rand() % 10000 + 1, valeur, timestamp);

    if (!nouveau) return;

    if (c->buffer_usage < 5) {
        if (!c->buffer_tete) {
            c->buffer_tete = nouveau;
        } else {
            Paquet* temp = c->buffer_tete;
            while (temp->suivant) temp = temp->suivant;
            temp->suivant = nouveau;
        }
        c->buffer_usage++;
    } else {
        printf("ALERTE : Mémoire saturée. Suppression du paquet ID %d pour libérer de l'espace.\n",
               c->buffer_tete->id);
        Paquet* ancien = c->buffer_tete;
        c->buffer_tete = c->buffer_tete->suivant;
        liberer_paquet(ancien);

        Paquet* temp = c->buffer_tete;
        while (temp->suivant) temp = temp->suivant;
        temp->suivant = nouveau;
    }
}

void transmettre_paquets(Capteur* c, FILE* log_file) {
    if (!c || !c->buffer_tete) return;

    Paquet* courant = c->buffer_tete;
    Paquet* precedent = NULL;

    while (courant && c->batterie > 0) {
        float distance = sqrt(c->x * c->x + c->y * c->y);
        float energie = 0.05 + 0.01 * distance * distance;

        if (c->batterie >= energie) {
            c->batterie -= energie;
            c->total_transmis++;

            if (precedent) {
                precedent->suivant = courant->suivant;
            } else {
                c->buffer_tete = courant->suivant;
            }

            Paquet* temp = courant;
            courant = courant->suivant;
            liberer_paquet(temp);
            c->buffer_usage--;
        } else {
            break;
        }
    }
}

void afficher_etat(Capteur* c) {
    if (!c) return;
    printf("=== ETAT CAPTEUR === Batterie: %.2f J | Position: (%.1f, %.1f) | "
           "Paquets en attente: %d | Total transmis: %d\n",
           c->batterie, c->x, c->y, c->buffer_usage, c->total_transmis);
}

void liberer_capteur(Capteur* c) {
    if (!c) return;
    Paquet* courant = c->buffer_tete;
    while (courant) {
        Paquet* suivant = courant->suivant;
        liberer_paquet(courant);
        courant = suivant;
    }
    c->buffer_tete = NULL;
    c->buffer_usage = 0;
}

void sauvegarder_etat(Capteur* c, const char* fichier) {
    if (!c || !fichier) return;

    FILE* f = fopen(fichier, "wb");
    if (!f) return;

    fwrite(&c->batterie, sizeof(float), 1, f);
    fwrite(&c->x, sizeof(float), 1, f);
    fwrite(&c->y, sizeof(float), 1, f);
    fwrite(&c->buffer_usage, sizeof(int), 1, f);
    fwrite(&c->total_transmis, sizeof(int), 1, f);

    Paquet* courant = c->buffer_tete;
    while (courant) {
        fwrite(courant, sizeof(Paquet), 1, f);
        courant = courant->suivant;
    }
    fclose(f);
}

int charger_etat(Capteur* c, const char* fichier) {
    if (!c || !fichier) return 0;

    FILE* f = fopen(fichier, "rb");
    if (!f) return 0;

    liberer_capteur(c);

    if (!fread(&c->batterie, sizeof(float), 1, f) ||
        !fread(&c->x, sizeof(float), 1, f) ||
        !fread(&c->y, sizeof(float), 1, f) ||
        !fread(&c->buffer_usage, sizeof(int), 1, f) ||
        !fread(&c->total_transmis, sizeof(int), 1, f)) {
        fclose(f);
        return 0;
    }

    c->buffer_tete = NULL;
    Paquet* dernier = NULL;
    for (int i = 0; i < c->buffer_usage; i++) {
        Paquet* p = malloc(sizeof(Paquet));
        if (!fread(p, sizeof(Paquet), 1, f)) {
            free(p);
            break;
        }
        p->suivant = NULL;
        if (!c->buffer_tete) c->buffer_tete = p;
        else dernier->suivant = p;
        dernier = p;
    }
    fclose(f);
    return 1;
}
