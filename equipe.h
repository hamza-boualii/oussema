#ifndef EQUIPE_H
#define EQUIPE_H

#include "club.h"

#define MAX_EQUIPES 30
#define MAX_JOUEURS_PAR_EQUIPE 25

typedef struct {
    int id;
    char nom[TAILLE_NOM];
    char categorie[TAILLE_NOM];
    char division[TAILLE_NOM];
    char saison[TAILLE_NOM];
    int idClub;
    int idEntraineur; /* 0 signifie qu'aucun entraineur n'est affecte */
} Equipe;

/* Recherche et identifiants */
int prochainIdEquipe(const Equipe equipes[], int nbEquipes);
int indiceEquipeParId(const Equipe equipes[], int nbEquipes, int id);
int compterEquipesDuClub(const Equipe equipes[], int nbEquipes, int idClub);

/* Operations du module */
void ajouterEquipe(Equipe equipes[], int *nbEquipes,
                   const Club clubs[], int nbClubs);
void modifierEquipe(Equipe equipes[], int nbEquipes,
                    const Club clubs[], int nbClubs);
int supprimerEquipe(Equipe equipes[], int *nbEquipes, int id);

/* Affichage */
void afficherEquipe(const Equipe *equipe);
void afficherToutesEquipes(const Equipe equipes[], int nbEquipes,
                           const Club clubs[], int nbClubs);
void afficherEquipesDuClub(const Equipe equipes[], int nbEquipes,
                           const Club clubs[], int nbClubs, int idClub);

#endif
