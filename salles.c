#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "structures.h"
#include "salles.h"

Salle salles[MAX_SALLES];
int nb_salles = 0;

bool ajouter_salle_logique(const char* nom, int capacite, float tarif, const char* equipements) {
    if (nb_salles >= MAX_SALLES) return false; // Échec si plein
    
    strcpy(salles[nb_salles].nom, nom);
    salles[nb_salles].capacite = capacite;
    salles[nb_salles].tarif_horaire = tarif;
    strcpy(salles[nb_salles].equipements, equipements);
    
    nb_salles++;
    return true;
}