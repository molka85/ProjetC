#include <stdio.h>
#include <string.h>
#include <stdlib.h> // Nécessaire pour atoi() et atof()
#include "structures.h"
#include "fichiers.h"

void sauvegarder_donnees() {
    FILE *f_salles = fopen("salles.txt", "w");
    if (f_salles) {
        for (int i = 0; i < nb_salles; i++) {
            fprintf(f_salles, "%s;%d;%.2f;%s\n", salles[i].nom, salles[i].capacite, salles[i].tarif_horaire, salles[i].equipements);
        }
        fclose(f_salles);
    }
    
    FILE *f_res = fopen("reservations.txt", "w");
    if (f_res) {
        for (int i = 0; i < nb_reservations; i++) {
            fprintf(f_res, "%d;%s;%s;%s;%s;%s;%d;%.2f;%s\n", 
                reservations[i].id, reservations[i].nom_client, reservations[i].nom_salle, 
                reservations[i].date, reservations[i].heure_debut, reservations[i].heure_fin, 
                reservations[i].nombre_personnes, reservations[i].montant_total, reservations[i].statut);
        }
        fclose(f_res);
    }
}

void charger_donnees() {
    char ligne[256]; // Buffer pour stocker une ligne entière

    // --- CHARGEMENT DES SALLES ---
    FILE *f_salles = fopen("salles.txt", "r");
    if (f_salles) {
        while (fgets(ligne, sizeof(ligne), f_salles)) {
            ligne[strcspn(ligne, "\r\n")] = 0; // Enlève le retour à la ligne
            
            char *token = strtok(ligne, ";");
            if (token) strcpy(salles[nb_salles].nom, token);
            
            token = strtok(NULL, ";");
            if (token) salles[nb_salles].capacite = atoi(token);
            
            token = strtok(NULL, ";");
            if (token) salles[nb_salles].tarif_horaire = atof(token);
            
            token = strtok(NULL, ";");
            if (token) strcpy(salles[nb_salles].equipements, token);
            
            nb_salles++;
        }
        fclose(f_salles);
    }

    // --- CHARGEMENT DES RESERVATIONS ---
    FILE *f_res = fopen("reservations.txt", "r");
    if (f_res) {
        while (fgets(ligne, sizeof(ligne), f_res)) {
            ligne[strcspn(ligne, "\r\n")] = 0; // Enlève le retour à la ligne
            
            char *token = strtok(ligne, ";");
            if (token) reservations[nb_reservations].id = atoi(token);
            
            token = strtok(NULL, ";");
            if (token) strcpy(reservations[nb_reservations].nom_client, token);
            
            token = strtok(NULL, ";");
            if (token) strcpy(reservations[nb_reservations].nom_salle, token);
            
            token = strtok(NULL, ";");
            if (token) strcpy(reservations[nb_reservations].date, token);
            
            token = strtok(NULL, ";");
            if (token) strcpy(reservations[nb_reservations].heure_debut, token);
            
            token = strtok(NULL, ";");
            if (token) strcpy(reservations[nb_reservations].heure_fin, token);
            
            token = strtok(NULL, ";");
            if (token) reservations[nb_reservations].nombre_personnes = atoi(token);
            
            token = strtok(NULL, ";");
            if (token) reservations[nb_reservations].montant_total = atof(token);
            
            token = strtok(NULL, ";");
            if (token) strcpy(reservations[nb_reservations].statut, token);

            // Met à jour le prochain ID
            if (reservations[nb_reservations].id >= prochain_id) {
                prochain_id = reservations[nb_reservations].id + 1;
            }
            nb_reservations++;
        }
        fclose(f_res);
    }
}

// --- FONCTION AJOUTÉE POUR LE BONUS ---
void exporter_csv() {
    FILE *f = fopen("statistiques.csv", "w");
    if (f) {
        // Écriture de l'en-tête (les titres des colonnes)
        fprintf(f, "ID;Client;Salle;Date;Debut;Fin;Personnes;Montant;Statut\n");
        
        // Écriture des données ligne par ligne
        for (int i = 0; i < nb_reservations; i++) {
            fprintf(f, "%d;%s;%s;%s;%s;%s;%d;%.2f;%s\n", 
                reservations[i].id, reservations[i].nom_client, reservations[i].nom_salle, 
                reservations[i].date, reservations[i].heure_debut, reservations[i].heure_fin, 
                reservations[i].nombre_personnes, reservations[i].montant_total, reservations[i].statut);
        }
        fclose(f);
    }
}