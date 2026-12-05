#ifndef STRUCTURES_H
#define STRUCTURES_H

#define MAX_SALLES 10
#define MAX_RESERVATIONS 100
#define TAILLE_CHAINE 50

typedef struct {
    char nom[TAILLE_CHAINE];
    int capacite;
    float tarif_horaire;
    char equipements[100];
} Salle;

typedef struct {
    int id;
    char nom_client[TAILLE_CHAINE];
    char nom_salle[TAILLE_CHAINE];
    char date[11];       
    char heure_debut[6]; 
    char heure_fin[6];   
    int nombre_personnes;
    float montant_total;
    char statut[20];     
} Reservation;

// Déclaration des variables globales (extern) pour qu'elles soient visibles partout
extern Salle salles[MAX_SALLES];
extern int nb_salles;
extern Reservation reservations[MAX_RESERVATIONS];
extern int nb_reservations;
extern int prochain_id;

#endif