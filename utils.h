#ifndef UTILS_H
#define UTILS_H
#include <stdbool.h>

int temps_en_minutes(const char* heure);
bool chevauchement(const char* date1, const char* debut1, const char* fin1, const char* date2, const char* debut2, const char* fin2);

#endif