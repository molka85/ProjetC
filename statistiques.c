#include <stdio.h>
#include <string.h>
#include "structures.h"
#include "statistiques.h"

void afficher_statistiques() {
    printf("\n--- STATISTIQUES D'UTILISATION ---\n");
    float ca_total = 0;
    int total_res = 0;
    
    for (int i = 0; i < nb_reservations; i++) {
        if (strcmp(reservations[i].statut, "Confirmee") == 0) {
            ca_total += reservations[i].montant_total;
            total_res++;
        }
    }
    printf("Nombre total de reservations confirmees : %d\n", total_res);
    printf("Chiffre d'affaires total : %.2f DZD\n\n", ca_total);
    
    printf("Chiffre d'affaires par salle :\n");
    for (int i = 0; i < nb_salles; i++) {
        float ca_salle = 0;
        int res_salle = 0;
        for (int j = 0; j < nb_reservations; j++) {
            if (strcmp(reservations[j].nom_salle, salles[i].nom) == 0 && strcmp(reservations[j].statut, "Confirmee") == 0) {
                ca_salle += reservations[j].montant_total;
                res_salle++;
            }
        }
        printf("- %s : %.2f DZD (%d reservations)\n", salles[i].nom, ca_salle, res_salle);
    }
}