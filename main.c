#include "buffer.h"
#include "paquet.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int main() {
    srand((unsigned int)time(NULL));
    
    Buffer b;
    FILE* log_file = fopen("log.txt", "a");
    if (!log_file) {
        printf("Erreur : impossible de créer log.txt\n");
        return 1;
    }

    // Essaye de charger l'état précédent
    charger_etat(&b, "save.bin");

    if (b.batterie_pct <= 0 || b.usage == 0) {
        printf("Aucun état valide trouvé ou batterie vide. Initialisation...\n");
        fprintf(log_file, "\n=== NOUVELLE SIMULATION ===\n");
        init_buffer(&b);
    } else {
        printf("Reprise de la simulation depuis sauvegarde.\n");
        fprintf(log_file, "\n=== REPRISE DE SIMULATION ===\n");
        afficher_buffer(&b);
    }

    printf("=== SIMULATION CAPTEUR AGRICOLE ===\n\n");

    for (int i = 1; i <= 20 && b.batterie_pct > 0; i++) {
        int temps_s = i * 10;
        
        printf("\n========================================\n");
        printf(" --- CYCLE %d (Temps: %ds) ---\n", i, temps_s);
        printf("========================================\n");
        fprintf(log_file, "Temps: %ds | Batterie: %.1f%% | Paquets: %d\n", temps_s, b.batterie_pct, b.usage);
        
        printf("Batterie AVANT: %.1f%%\n", b.batterie_pct);
        Sleep(500);

        Paquet* p = creer_paquet(rand() % 10000 + 1,
                                 15.0 + (float)(rand() % 401) / 10.0,
                                 temps_s);
        ajouter_paquet(&b, p);
        afficher_buffer(&b);
        
        Sleep(500);

        printf("Batterie APRES: %.1f%%\n", b.batterie_pct);
        b.batterie_pct -= 5.0;
        if (b.batterie_pct < 0) b.batterie_pct = 0;

        // Sauvegarde automatique à chaque étape
        sauvegarder_etat(&b, "save.bin");

        // Pause pour séquencer l'affichage
        Sleep(1000);
    }

    printf("\n========================================\n");
    printf(" === FIN DE SIMULATION ===\n");
    printf("========================================\n");
    printf("Batterie finale: %.1f%% | Paquets en memoire: %d\n\n", b.batterie_pct, b.usage);

    fprintf(log_file, "=== FIN === Batterie: %.1f%% | Paquets: %d\n", b.batterie_pct, b.usage);

    liberer_buffer(&b);
    fclose(log_file);
    
    printf("Log sauvegardé dans log.txt\n");
    return 0;
}
