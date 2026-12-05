#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "structures.h"
#include "utils.h"
#include "salles.h"
#include "reservations.h"

Reservation reservations[MAX_RESERVATIONS];
int nb_reservations = 0;
int prochain_id = 1;

int creer_reservation_logique(const char* client, const char* salle, const char* date, const char* debut, const char* fin, int personnes, char* message_erreur) {
    if (nb_reservations >= MAX_RESERVATIONS) {
        strcpy(message_erreur, "Limite de reservations atteinte.");
        return -1;
    }

    // Vérifier si la salle existe
    int index_salle = -1;
    for (int i = 0; i < nb_salles; i++) {
        if (strcmp(salles[i].nom, salle) == 0) { index_salle = i; break; }
    }
    if (index_salle == -1) {
        strcpy(message_erreur, "Erreur : Salle introuvable.");
        return -1;
    }

    // Vérifier capacité
    if (personnes > salles[index_salle].capacite) {
        strcpy(message_erreur, "Erreur : Capacite insuffisante pour cette salle.");
        return -1;
    }

    // Vérifier conflits
    for (int i = 0; i < nb_reservations; i++) {
        if (strcmp(reservations[i].nom_salle, salle) == 0 && strcmp(reservations[i].statut, "Confirmee") == 0) {
            if (chevauchement(date, debut, fin, reservations[i].date, reservations[i].heure_debut, reservations[i].heure_fin)) {
                strcpy(message_erreur, "Erreur : Conflit d'horaire.");
                return -1;
            }
        }
    }

    // Calcul du prix
    float duree = (temps_en_minutes(fin) - temps_en_minutes(debut)) / 60.0;
    if (duree <= 0) {
        strcpy(message_erreur, "Erreur : Heure de fin invalide.");
        return -1;
    }

    // Création
    Reservation r;
    r.id = prochain_id++;
    strcpy(r.nom_client, client);
    strcpy(r.nom_salle, salle);
    strcpy(r.date, date);
    strcpy(r.heure_debut, debut);
    strcpy(r.heure_fin, fin);
    r.nombre_personnes = personnes;
    r.montant_total = duree * salles[index_salle].tarif_horaire;
    strcpy(r.statut, "Confirmee");

    reservations[nb_reservations++] = r;
    strcpy(message_erreur, "Reservation reussie !");
    return r.id;
}

bool annuler_reservation_logique(int id) {
    for (int i = 0; i < nb_reservations; i++) {
        if (reservations[i].id == id && strcmp(reservations[i].statut, "Confirmee") == 0) {
            strcpy(reservations[i].statut, "Annulee");
            return true;
        }
    }
    return false;
}