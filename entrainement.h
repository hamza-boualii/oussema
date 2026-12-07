#ifndef ENTRAINEMENT_H
#define ENTRAINEMENT_H

#include "equipe.h"

#define MAX_ENTRAINEMENTS 200

typedef struct {
    int id;
    int idEquipe;
    char date[TAILLE_DATE];
    char heure[TAILLE_HEURE];
    int duree; /* en minutes */
    char type[TAILLE_NOM];
    char lieu[TAILLE_TEXTE];
} Entrainement;

/* Recherche, identifiants et comptage */
int prochainIdEntrainement(const Entrainement entrainements[],
                           int nbEntrainements);
int indiceEntrainementParId(const Entrainement entrainements[],
                            int nbEntrainements, int id);
int compterEntrainementsEquipe(const Entrainement entrainements[],
                               int nbEntrainements, int idEquipe);

/* Operations du module */
void planifierEntrainement(Entrainement entrainements[], int *nbEntrainements,
                           const Equipe equipes[], int nbEquipes);
void modifierEntrainement(Entrainement entrainements[], int nbEntrainements,
                          const Equipe equipes[], int nbEquipes);
int annulerEntrainement(Entrainement entrainements[], int *nbEntrainements,
                        int id);

/* Suppression en masse utilisee lors de la suppression d'une equipe */
void supprimerEntrainementsEquipe(Entrainement entrainements[],
                                  int *nbEntrainements, int idEquipe);

/* Affichage */
void afficherEntrainement(const Entrainement *entrainement,
                          const Equipe equipes[], int nbEquipes);
void afficherTousEntrainements(const Entrainement entrainements[],
                               int nbEntrainements,
                               const Equipe equipes[], int nbEquipes);
void afficherCalendrierEquipe(const Entrainement entrainements[],
                              int nbEntrainements,
                              const Equipe equipes[], int nbEquipes,
                              int idEquipe);
void afficherEntrainementsParType(const Entrainement entrainements[],
                                  int nbEntrainements,
                                  const Equipe equipes[], int nbEquipes);

#endif
