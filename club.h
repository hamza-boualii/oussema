#ifndef CLUB_H
#define CLUB_H

#include "utils.h"

#define MAX_CLUBS 10

typedef struct {
    int id;
    char nom[TAILLE_NOM];
    char adresse[TAILLE_TEXTE];
    int anneeCreation;
    char president[TAILLE_NOM];
} Club;

/* Recherche et identifiants */
int prochainIdClub(const Club clubs[], int nbClubs);
int indiceClubParId(const Club clubs[], int nbClubs, int id);

/* Operations du module */
void ajouterClub(Club clubs[], int *nbClubs);
void modifierClub(Club clubs[], int nbClubs);
void afficherInfosClub(const Club clubs[], int nbClubs);

/* Affichage */
void afficherClub(const Club *club);
void afficherTousClubs(const Club clubs[], int nbClubs);

#endif
