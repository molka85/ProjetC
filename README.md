# 🏢 Système de Gestion de Réservations

Projet réalisé dans le cadre de la matière de **Programmation en C** (1ère année Cycle Ingénieur à l'ENSIA).

## 📝 Description
Ce programme est une application complète de gestion de réservations de salles pour de petites entreprises ou des espaces de coworking. 
L'application a d'abord été développée en mode console, puis migrée vers une **interface graphique (GUI)** moderne et interactive en utilisant les bibliothèques **Raylib** et **Raygui**.

## ⚙️ Fonctionnalités (Tâches réalisées)

Toutes les tâches demandées dans le cahier des charges ont été implémentées :

- **Tâche 1 : Modèle de Données Complet** 
  - Création des structures `Salle` et `Reservation` avec tous les champs requis.
- **Tâche 2 : Système de Réservation**
  - Vérification de la disponibilité (empêche les chevauchements d'horaires).
  - Vérification de la capacité maximale de la salle.
  - Calcul automatique du tarif (durée × tarif horaire).
- **Tâche 3 : Gestion des Tarifs**
  - Application de différents tarifs selon la salle choisie.
- **Tâche 4 : Génération de Factures**
  - Création automatique d'un fichier `facture_ID.txt` à chaque réservation réussie.
- **Tâche 5 : Module de Statistiques**
  - Affichage du nombre de salles, du nombre de réservations et du chiffre d'affaires.
- **Tâche 6 : Persistance des Données**
  - Sauvegarde et chargement automatiques des données dans des fichiers `.txt` (`salles.txt` et `reservations.txt`).

## 🌟 Fonctionnalités Bonus (Améliorations)
Pour améliorer le traitement de l'application, plusieurs fonctionnalités supplémentaires ont été ajoutées :
- **Interface Graphique Moderne** : Utilisation de Raylib pour une expérience utilisateur fluide (boutons, champs de texte, tableau).
- **Annulation de Réservation** : Possibilité d'annuler une réservation (le statut passe à "Annulée" et s'affiche en rouge, sans supprimer l'historique).
- **Recherche Dynamique** : Barre de recherche par nom de client pour filtrer les réservations instantanément.
- **Exportation CSV** : Bouton d'exportation générant un fichier `statistiques.csv` lisible sur Excel pour l'analyse de données.
- **Police Personnalisée** : Utilisation de la police *Montserrat* pour un rendu visuel professionnel.

## 🛠️ Prérequis
Pour compiler et exécuter ce projet, vous avez besoin de :
1. Un compilateur C (GCC / MinGW).
2. La bibliothèque **Raylib** installée (téléchargeable sur [raylib.com](https://www.raylib.com/)).

## 🚀 Comment compiler et exécuter le projet ?

Ouvrez un terminal dans le dossier du projet et compilez tous les fichiers sources avec la commande suivante (adaptez le chemin `-I` et `-L` si votre Raylib est installé ailleurs) :

```bash
gcc main.c salles.c reservations.c fichiers.c utils.c -o gestion_reservations.exe -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm