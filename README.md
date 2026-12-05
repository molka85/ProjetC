#  Système de Gestion de Réservations - UNIVERSITE SESAME

Projet réalisé dans le cadre de la matière de **Programmation en C** (1ère année Cycle Ingénieur à l'ENSIA).

##  Description
Ce programme est une application complète de gestion de réservations de salles pour de petites entreprises ou des espaces de coworking. 
L'application a d'abord été développée en mode console, puis migrée vers une **interface graphique (GUI)** moderne et interactive en utilisant les bibliothèques **Raylib** et **Raygui**.

##  Fonctionnalités (Tâches réalisées)
- **Tâche 1** : Modèle de données complet (Structures).
- **Tâche 2** : Système de réservation (vérification des conflits et de la capacité).
- **Tâche 3** : Gestion des tarifs (calcul automatique du coût).
- **Tâche 4** : Génération de factures (fichiers .txt).
- **Tâche 5** : Module de statistiques.
- **Tâche 6** : Persistance des données (sauvegarde .txt).

##  Fonctionnalités Bonus
- Interface Graphique Moderne avec Raylib.
- Annulation de réservation (changement de statut).
- Recherche dynamique par nom de client.
- Exportation CSV pour Excel.
- Police personnalisée (Montserrat).

##  Prérequis
1. Un compilateur C (GCC / MinGW).
2. La bibliothèque **Raylib** (téléchargeable sur raylib.com).

##  Auteur
[MOLKA KOUKI]
Étudiante en 1ère année Cycle Ingénieur - UNIVERSITE SESAME

##  Comment compiler et exécuter
```bash
gcc main.c salles.c reservations.c fichiers.c utils.c -o gestion_reservations.exe -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
.\gestion_reservations.exe

