#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "utils.h"

int temps_en_minutes(const char* heure) {
    int h, m;
    if (sscanf(heure, "%d:%d", &h, &m) != 2) return 0;
    return h * 60 + m;
}

bool chevauchement(const char* date1, const char* debut1, const char* fin1, const char* date2, const char* debut2, const char* fin2) {
    if (strcmp(date1, date2) != 0) return false; 
    int d1 = temps_en_minutes(debut1);
    int f1 = temps_en_minutes(fin1);
    int d2 = temps_en_minutes(debut2);
    int f2 = temps_en_minutes(fin2);
    return (d1 < f2 && d2 < f1);
}