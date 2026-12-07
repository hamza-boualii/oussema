#ifndef TITRE_H
#define TITRE_H

#include "equipe.h"

#define MAX_TITRES 100

typedef struct {
    int id;
    char nom[TAILLE_TEXTE];
    char competition[TAILLE_TEXTE];
    char saison[TAILLE_NOM];
    int annee;
    int idEquipe;
} Titre;

/* Recherche, identifiants et comptage */
int prochainIdTitre(const Titre titres[], int nbTitres);
int indiceTitreParId(const Titre titres[], int nbTitres, int id);
int compterTitresEquipe(const Titre titres[], int nbTitres, int idEquipe);

/* Operations du module */
void ajouterTitre(Titre titres[], int *nbTitres,
                  const Equipe equipes[], int nbEquipes);
void modifierTitre(Titre titres[], int nbTitres,
                   const Equipe equipes[], int nbEquipes);
int supprimerTitre(Titre titres[], int *nbTitres, int id);

/* Suppression en masse utilisee lors de la suppression d'une equipe */
void supprimerTitresEquipe(Titre titres[], int *nbTitres, int idEquipe);

/* Affichage */
void afficherTitre(const Titre *titre,
                   const Equipe equipes[], int nbEquipes);
void afficherTousTitres(const Titre titres[], int nbTitres,
                        const Equipe equipes[], int nbEquipes);
void afficherTitresEquipe(const Titre titres[], int nbTitres,
                          const Equipe equipes[], int nbEquipes,
                          int idEquipe);
void afficherPalmaresClub(const Titre titres[], int nbTitres,
                          const Equipe equipes[], int nbEquipes,
                          const Club clubs[], int nbClubs, int idClub);

#endif
