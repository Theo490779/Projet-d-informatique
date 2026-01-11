Projet : Simulation de capteur agricole autonome (IoT)

Description
- Simulation d'un capteur qui génère des paquets (mesures), stocke dans un buffer lié (max 5 paquets), transmet vers une station et consomme de la batterie.
- Gestion dynamique de la mémoire (malloc/free) — suppression du paquet le plus ancien quand le buffer est plein.
- Persistance binaire (`save.bin`) et fichier de log `log.txt`.

Fichiers importants
- `main.c`, `buffer.c`, `buffer.h`, `paquet.c`, `paquet.h`
- `save.bin` (état sauvegardé, ignoré par Git)
- `log.txt` (log d'exécution, ignoré par Git)

Compiler et exécuter (Windows PowerShell)
```powershell
cd "c:\Users\Mr MONGADJI\OneDrive\Desktop\Projet d'informatique"
gcc -std=c99 -Wall -o main.exe main.c buffer.c paquet.c -lm
.\main.exe
```

Utilisation GitHub
1. Créer un repo sur GitHub (nom : `capteur-iot-simulation`).
2. Connecter le dépôt local :
```powershell
git remote add origin https://github.com/<votre-username>/capteur-iot-simulation.git
git branch -M main
git push -u origin main
```

Remarques
- Le programme sauvegarde automatiquement l'état dans `save.bin`. Pour reprendre la simulation, relancer l'exécutable.
- `log.txt` contient l'évolution de la batterie par cycle.

Auteur: (mettez votre nom)