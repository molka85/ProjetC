#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include "raylib.h"

// On définit RAYGUI_IMPLEMENTATION UNE SEULE FOIS dans tout le projet
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

// On inclut nos modules logiques
#include "structures.h"
#include "salles.h"
#include "reservations.h"
#include "fichiers.h"

// Énumération pour savoir sur quel écran on se trouve
typedef enum {
    ECRAN_ACCUEIL,
    ECRAN_AJOUTER_SALLE,
    ECRAN_RESERVER,
    ECRAN_LISTE_RESERVATIONS
} EcranActuel;

int main() {
    // Initialisation de la fenêtre
    InitWindow(1100, 740, "Gestion des reservations");
    SetTargetFPS(60);

    // --- CHARGEMENT DE LA POLICE PERSONNALISÉE ---
    // Remplace "Montserrat-Bold.ttf" par le nom exact de ton fichier
    Font maPolice = LoadFont("Montserrat-Bold.ttf"); 
    GuiSetFont(maPolice); // Applique la police aux boutons et champs de texte

    // Styles de couleurs
    GuiSetStyle(DEFAULT, TEXT_SIZE, 16);
    GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, (int)0x314158FFu);
    GuiSetStyle(BUTTON, BORDER_COLOR_NORMAL, (int)0x314158FFu);
    GuiSetStyle(BUTTON, TEXT_COLOR_NORMAL, (int)0xF5F7FAFFu);
    GuiSetStyle(BUTTON, BASE_COLOR_FOCUSED, (int)0x45698DFFu);
    GuiSetStyle(BUTTON, BASE_COLOR_PRESSED, (int)0x24496FFFu);
    GuiSetStyle(TEXTBOX, BASE_COLOR_NORMAL, (int)0xFFFFFFFFu);
    GuiSetStyle(TEXTBOX, BORDER_COLOR_NORMAL, (int)0xCBD5E1FFu);
    GuiSetStyle(TEXTBOX, TEXT_COLOR_NORMAL, (int)0x25364DFFu);
    
    // Charger les données au démarrage
    charger_donnees();

    EcranActuel ecran = ECRAN_ACCUEIL;
    
    // --- Variables pour les champs de texte (Salles) ---
    char inputNomSalle[50] = "\0";
    char inputCapacite[10] = "\0";
    char inputTarif[10] = "\0";
    char inputEquip[50] = "\0";
    
    // --- Variables pour les champs de texte (Réservations) ---
    char inputClient[50] = "\0";
    char inputSalleRes[50] = "\0";
    char inputDate[15] = "\0";
    char inputDebut[10] = "\0";
    char inputFin[10] = "\0";
    char inputPersonnes[10] = "\0";
    
    // --- Variable pour la recherche ---
    char inputRecherche[50] = "\0";
    
    // Gestion du focus des champs de texte (1 = actif, 0 = inactif)
    int focusInput = 0; 
    
    // Message d'erreur/succès à afficher
    char messageStatus[100] = "Bienvenue dans l'application !";

    while (!WindowShouldClose()) {
        // --- AFFICHAGE ---
        BeginDrawing();
        ClearBackground((Color){ 245, 247, 250, 255 });

        // Barre laterale et en-tete (Utilisation de DrawTextEx pour la police)
        DrawRectangle(0, 0, 250, 740, (Color){ 28, 39, 56, 255 });
        DrawTextEx(maPolice, "RESERVATION", (Vector2){24, 24}, 27, 1.0f, RAYWHITE);
        DrawTextEx(maPolice, "GESTION DES SALLES", (Vector2){25, 56}, 12, 1.0f, (Color){ 160, 178, 198, 255 });
        DrawLine(20, 88, 230, 88, (Color){ 65, 78, 96, 255 });
        DrawTextEx(maPolice, "NAVIGATION", (Vector2){24, 110}, 12, 1.0f, (Color){ 160, 178, 198, 255 });

        DrawRectangle(250, 0, 850, 76, RAYWHITE);
        DrawLine(250, 75, 1100, 75, (Color){ 225, 230, 236, 255 });
        DrawTextEx(maPolice, "Espace de gestion", (Vector2){282, 22}, 23, 1.0f, (Color){ 34, 48, 67, 255 });
        DrawTextEx(maPolice, "Organisez vos salles et reservations", (Vector2){282, 49}, 13, 1.0f, (Color){ 112, 124, 140, 255 });

        const char *nomsMenu[] = { "Tableau de bord", "Ajouter une salle", "Faire une reservation", "Voir les reservations" };
        EcranActuel ecransMenu[] = { ECRAN_ACCUEIL, ECRAN_AJOUTER_SALLE, ECRAN_RESERVER, ECRAN_LISTE_RESERVATIONS };
        for (int m = 0; m < 4; m++) {
            Rectangle bouton = { 14, 137 + m*54, 222, 44 };
            bool actif = (ecran == ecransMenu[m]);
            int couleurBouton = GuiGetStyle(BUTTON, BASE_COLOR_NORMAL);
            if (actif) GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, (int)0x397BB3FFu);
            if (GuiButton(bouton, nomsMenu[m])) {
                ecran = ecransMenu[m];
                inputRecherche[0] = '\0'; 
                focusInput = 0;
            }
            GuiSetStyle(BUTTON, BASE_COLOR_NORMAL, couleurBouton);
        }

        // DESSIN DE LA ZONE DROITE SELON L'ECRAN
        DrawRectangleRounded((Rectangle){ 280, 675, 790, 42 }, 0.15f, 8, RAYWHITE);
        DrawTextEx(maPolice, messageStatus, (Vector2){298, 688}, 15, 1.0f,
                 (strstr(messageStatus, "Erreur") != NULL) ? (Color){ 190, 65, 65, 255 } : (Color){ 57, 126, 96, 255 });

        switch (ecran) {
            case ECRAN_ACCUEIL:
                DrawTextEx(maPolice, "Tableau de bord", (Vector2){282, 105}, 28, 1.0f, (Color){ 34, 48, 67, 255 });
                DrawTextEx(maPolice, "Vue d'ensemble de votre activite", (Vector2){282, 140}, 15, 1.0f, (Color){ 112, 124, 140, 255 });
                
                DrawRectangleRounded((Rectangle){ 282, 185, 365, 145 }, 0.12f, 10, RAYWHITE);
                DrawRectangle(282, 185, 5, 145, (Color){ 49, 108, 167, 255 });
                DrawTextEx(maPolice, "SALLES ENREGISTREES", (Vector2){305, 207}, 14, 1.0f, (Color){ 112, 124, 140, 255 });
                DrawTextEx(maPolice, TextFormat("%02d", nb_salles), (Vector2){305, 238}, 42, 1.0f, (Color){ 34, 48, 67, 255 });
                DrawTextEx(maPolice, TextFormat("sur %d salles maximum", MAX_SALLES), (Vector2){305, 293}, 14, 1.0f, (Color){ 112, 124, 140, 255 });
                
                DrawRectangleRounded((Rectangle){ 670, 185, 365, 145 }, 0.12f, 10, RAYWHITE);
                DrawRectangle(670, 185, 5, 145, (Color){ 62, 156, 126, 255 });
                DrawTextEx(maPolice, "RESERVATIONS", (Vector2){693, 207}, 14, 1.0f, (Color){ 112, 124, 140, 255 });
                DrawTextEx(maPolice, TextFormat("%02d", nb_reservations), (Vector2){693, 238}, 42, 1.0f, (Color){ 34, 48, 67, 255 });
                DrawTextEx(maPolice, TextFormat("%d confirmees", nb_reservations), (Vector2){693, 293}, 14, 1.0f, (Color){ 112, 124, 140, 255 });
                
                DrawRectangleRounded((Rectangle){ 282, 355, 753, 200 }, 0.12f, 10, RAYWHITE);
                DrawTextEx(maPolice, "Demarrage rapide", (Vector2){305, 375}, 18, 1.0f, (Color){ 34, 48, 67, 255 });
                DrawTextEx(maPolice, "Ajoutez une salle, puis creez une reservation depuis le menu.", (Vector2){305, 412}, 15, 1.0f, (Color){ 112, 124, 140, 255 });

                // CORRECTION : Largeur du bouton passée de 220 à 280 pour que le texte rentre
                if (GuiButton((Rectangle){ 305, 460, 280, 42 }, "Exporter les donnees (CSV)")) {
                    exporter_csv();
                    strcpy(messageStatus, "Fichier 'statistiques.csv' cree ! Ouvrez-le sur Excel.");
                }
                break;

            case ECRAN_AJOUTER_SALLE:
                DrawTextEx(maPolice, "Ajouter une salle", (Vector2){282, 105}, 28, 1.0f, (Color){ 34, 48, 67, 255 });
                DrawTextEx(maPolice, "Renseignez les caracteristiques de la salle", (Vector2){282, 140}, 15, 1.0f, (Color){ 112, 124, 140, 255 });
                DrawRectangleRounded((Rectangle){ 282, 180, 753, 410 }, 0.12f, 10, RAYWHITE);
                
                GuiLabel((Rectangle){ 320, 225, 150, 32 }, "Nom de la salle");
                if (GuiTextBox((Rectangle){ 490, 225, 300, 36 }, inputNomSalle, 50, focusInput == 1)) focusInput = (focusInput == 1) ? 0 : 1;
                
                GuiLabel((Rectangle){ 320, 285, 150, 32 }, "Capacite (places)");
                if (GuiTextBox((Rectangle){ 490, 285, 300, 36 }, inputCapacite, 10, focusInput == 2)) focusInput = (focusInput == 2) ? 0 : 2;
                
                GuiLabel((Rectangle){ 320, 345, 150, 32 }, "Tarif horaire");
                if (GuiTextBox((Rectangle){ 490, 345, 300, 36 }, inputTarif, 10, focusInput == 3)) focusInput = (focusInput == 3) ? 0 : 3;

                GuiLabel((Rectangle){ 320, 405, 150, 32 }, "Equipements");
                if (GuiTextBox((Rectangle){ 490, 405, 300, 36 }, inputEquip, 50, focusInput == 4)) focusInput = (focusInput == 4) ? 0 : 4;

                if (GuiButton((Rectangle){ 490, 475, 150, 42 }, "Ajouter la salle")) {
                    int cap = atoi(inputCapacite);
                    float tar = atof(inputTarif);
                    if (strlen(inputNomSalle) > 0 && cap > 0 && tar > 0) {
                        if (ajouter_salle_logique(inputNomSalle, cap, tar, inputEquip)) {
                            strcpy(messageStatus, "Salle ajoutee avec succes !");
                            sauvegarder_donnees();
                            inputNomSalle[0] = '\0'; inputCapacite[0] = '\0'; inputTarif[0] = '\0'; inputEquip[0] = '\0';
                            focusInput = 0;
                        } else {
                            strcpy(messageStatus, "Erreur : Impossible d'ajouter (max atteint).");
                        }
                    } else {
                        strcpy(messageStatus, "Erreur : Veuillez remplir correctement les champs.");
                    }
                }
                break;

            case ECRAN_RESERVER:
                DrawTextEx(maPolice, "Nouvelle reservation", (Vector2){282, 105}, 28, 1.0f, (Color){ 34, 48, 67, 255 });
                DrawTextEx(maPolice, "Planifiez un creneau pour votre client", (Vector2){282, 140}, 15, 1.0f, (Color){ 112, 124, 140, 255 });
                DrawRectangleRounded((Rectangle){ 282, 180, 753, 440 }, 0.12f, 10, RAYWHITE);
                
                DrawTextEx(maPolice, "Salles disponibles", (Vector2){720, 225}, 16, 1.0f, (Color){ 34, 48, 67, 255 });
                DrawLine(720, 248, 1005, 248, (Color){ 225, 230, 236, 255 });
                if (nb_salles == 0) {
                    DrawTextEx(maPolice, "Aucune salle ajoutee", (Vector2){720, 262}, 14, 1.0f, (Color){ 112, 124, 140, 255 });
                } else {
                    int sallesVisibles = (nb_salles < 10) ? nb_salles : 10;
                    for (int i = 0; i < sallesVisibles; i++) {
                        int y = 258 + i*30;
                        DrawRectangleRounded((Rectangle){ 712, y - 4, 300, 27 }, 0.25f, 6, (Color){ 245, 247, 250, 255 });
                        DrawCircle(726, y + 9, 3, (Color){ 57, 123, 179, 255 });
                        DrawTextEx(maPolice, TextFormat("%.34s", salles[i].nom), (Vector2){738, y}, 14, 1.0f, (Color){ 78, 92, 110, 255 });
                    }
                }
                GuiLabel((Rectangle){ 310, 225, 125, 32 }, "Client");
                if (GuiTextBox((Rectangle){ 440, 225, 240, 36 }, inputClient, 50, focusInput == 1)) focusInput = (focusInput == 1) ? 0 : 1;
                
                GuiLabel((Rectangle){ 310, 280, 125, 32 }, "Salle");
                if (GuiTextBox((Rectangle){ 440, 280, 240, 36 }, inputSalleRes, 50, focusInput == 2)) focusInput = (focusInput == 2) ? 0 : 2;
                
                GuiLabel((Rectangle){ 310, 335, 125, 32 }, "Date (AAAA-MM-JJ)");
                if (GuiTextBox((Rectangle){ 440, 335, 240, 36 }, inputDate, 15, focusInput == 3)) focusInput = (focusInput == 3) ? 0 : 3;

                GuiLabel((Rectangle){ 310, 390, 125, 32 }, "Heure de debut");
                if (GuiTextBox((Rectangle){ 440, 390, 240, 36 }, inputDebut, 10, focusInput == 4)) focusInput = (focusInput == 4) ? 0 : 4;

                GuiLabel((Rectangle){ 310, 445, 125, 32 }, "Heure de fin");
                if (GuiTextBox((Rectangle){ 440, 445, 240, 36 }, inputFin, 10, focusInput == 5)) focusInput = (focusInput == 5) ? 0 : 5;

                GuiLabel((Rectangle){ 310, 500, 125, 32 }, "Personnes");
                if (GuiTextBox((Rectangle){ 440, 500, 240, 36 }, inputPersonnes, 10, focusInput == 6)) focusInput = (focusInput == 6) ? 0 : 6;

                if (GuiButton((Rectangle){ 440, 555, 160, 42 }, "Confirmer")) {
                    int pers = atoi(inputPersonnes);
                    int id = creer_reservation_logique(inputClient, inputSalleRes, inputDate, inputDebut, inputFin, pers, messageStatus);
                    if (id != -1) {
                        sauvegarder_donnees();
                        inputClient[0] = '\0'; inputSalleRes[0] = '\0'; inputDate[0] = '\0';
                        inputDebut[0] = '\0'; inputFin[0] = '\0'; inputPersonnes[0] = '\0';
                        focusInput = 0;
                    }
                }
                break;

            case ECRAN_LISTE_RESERVATIONS:
                DrawTextEx(maPolice, "Reservations", (Vector2){282, 105}, 28, 1.0f, (Color){ 34, 48, 67, 255 });
                DrawTextEx(maPolice, "Historique des reservations et gestion des annulations", (Vector2){282, 140}, 15, 1.0f, (Color){ 112, 124, 140, 255 });
                DrawRectangleRounded((Rectangle){ 282, 180, 753, 420 }, 0.12f, 10, RAYWHITE);

                // Barre de recherche
                DrawTextEx(maPolice, "Rechercher :", (Vector2){300, 198}, 14, 1.0f, (Color){ 78, 92, 110, 255 });
                if (GuiTextBox((Rectangle){ 410, 190, 260, 32 }, inputRecherche, 50, focusInput == 7)) focusInput = (focusInput == 7) ? 0 : 7;
                if (GuiButton((Rectangle){ 685, 190, 90, 32 }, "Effacer")) {
                    inputRecherche[0] = '\0';
                    focusInput = 0;
                }

                // En-têtes du tableau
                DrawRectangle(300, 230, 717, 34, (Color){ 239, 243, 247, 255 });
                DrawTextEx(maPolice, "ID", (Vector2){310, 239}, 13, 1.0f, (Color){ 78, 92, 110, 255 });
                DrawTextEx(maPolice, "CLIENT", (Vector2){355, 239}, 13, 1.0f, (Color){ 78, 92, 110, 255 });
                DrawTextEx(maPolice, "SALLE", (Vector2){490, 239}, 13, 1.0f, (Color){ 78, 92, 110, 255 });
                DrawTextEx(maPolice, "DATE", (Vector2){615, 239}, 13, 1.0f, (Color){ 78, 92, 110, 255 });
                DrawTextEx(maPolice, "HORAIRE", (Vector2){735, 239}, 13, 1.0f, (Color){ 78, 92, 110, 255 });
                DrawTextEx(maPolice, "PRIX", (Vector2){845, 239}, 13, 1.0f, (Color){ 78, 92, 110, 255 });
                DrawTextEx(maPolice, "STATUT", (Vector2){930, 239}, 13, 1.0f, (Color){ 78, 92, 110, 255 });
                
                float yPos = 276;
                int elementsAffiches = 0;
                
                for (int i = 0; i < nb_reservations; i++) {
                    if (strlen(inputRecherche) == 0 || strstr(reservations[i].nom_client, inputRecherche) != NULL) {
                        Color textColor = (strcmp(reservations[i].statut, "Annulee") == 0) ? RED : BLACK;
                        
                        if (elementsAffiches % 2 == 1) DrawRectangle(300, (int)yPos - 4, 717, 26, (Color){ 248, 250, 252, 255 });
                        
                        DrawTextEx(maPolice, TextFormat("%d", reservations[i].id), (Vector2){310, yPos}, 13, 1.0f, textColor);
                        DrawTextEx(maPolice, TextFormat("%.16s", reservations[i].nom_client), (Vector2){355, yPos}, 13, 1.0f, textColor);
                        DrawTextEx(maPolice, TextFormat("%.15s", reservations[i].nom_salle), (Vector2){490, yPos}, 13, 1.0f, textColor);
                        DrawTextEx(maPolice, reservations[i].date, (Vector2){615, yPos}, 13, 1.0f, textColor);
                        DrawTextEx(maPolice, TextFormat("%s-%s", reservations[i].heure_debut, reservations[i].heure_fin), (Vector2){735, yPos}, 13, 1.0f, textColor);
                        DrawTextEx(maPolice, TextFormat("%.2f", reservations[i].montant_total), (Vector2){845, yPos}, 13, 1.0f, textColor);
                        DrawTextEx(maPolice, reservations[i].statut, (Vector2){930, yPos}, 13, 1.0f, textColor);
                        
                        yPos += 29;
                        elementsAffiches++;
                        
                        if (elementsAffiches >= 9) break; 
                    }
                }
                if (elementsAffiches == 0) DrawTextEx(maPolice, "Aucune reservation trouvee.", (Vector2){310, 285}, 15, 1.0f, GRAY);

                // Section annulation
                DrawTextEx(maPolice, "Annuler une reservation", (Vector2){282, 620}, 16, 1.0f, (Color){ 34, 48, 67, 255 });
                GuiLabel((Rectangle){ 490, 616, 90, 25 }, "ID :");
                if (GuiTextBox((Rectangle){ 530, 616, 100, 28 }, inputClient, 10, focusInput == 1)) focusInput = (focusInput == 1) ? 0 : 1;
                
                if (GuiButton((Rectangle){ 650, 616, 120, 30 }, "Annuler la reservation")) {
                    int idAnnuler = atoi(inputClient);
                    if (annuler_reservation_logique(idAnnuler)) {
                        strcpy(messageStatus, "Reservation annulee.");
                        sauvegarder_donnees();
                    } else {
                        strcpy(messageStatus, "Erreur : ID introuvable ou deja annule.");
                    }
                    inputClient[0] = '\0';
                    focusInput = 0;
                }
                break;
        }

        EndDrawing();
    }

    // Libération de la mémoire de la police
    UnloadFont(maPolice);

    // Fermeture propre
    sauvegarder_donnees();
    CloseWindow();
    return 0;
}
