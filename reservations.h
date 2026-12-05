#ifndef RESERVATIONS_H
#define RESERVATIONS_H
#include <stdbool.h>

int creer_reservation_logique(const char* client, const char* salle, const char* date, const char* debut, const char* fin, int personnes, char* message_erreur);
bool annuler_reservation_logique(int id);

#endif