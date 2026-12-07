#ifndef MATCH_H
#define MATCH_H

#include "equipe.h"

#define MAX_MATCHS 200

#define MATCH_PROGRAMME 0
#define MATCH_TERMINE 1
#define MATCH_ANNULE 2

typedef struct {
    int id;
    int idEquipe;                    /* equipe interne du club */
    char adversaire[TAILLE_TEXTE];   /* nom du club adverse */
    char date[TAILLE_DATE];
    char lieu[TAILLE_TEXTE];
    int butsEquipe;
    int butsAdversaire;
    int statut;                      /* MATCH_PROGRAMME, TERMINE ou ANNULE */
} Match;

/* Recherche, identifiants et comptage */
int prochainIdMatch(const Match matchs[], int nbMatchs);
int indiceMatchParId(const Match matchs[], int nbMatchs, int id);
int compterMatchsEquipe(const Match matchs[], int nbMatchs, int idEquipe);

/* Operations du module */
void programmerMatch(Match matchs[], int *nbMatchs,
                     const Equipe equipes[], int nbEquipes);
void modifierMatch(Match matchs[], int nbMatchs,
                   const Equipe equipes[], int nbEquipes);
int annulerMatch(Match matchs[], int nbMatchs, int id);
void enregistrerResultat(Match matchs[], int nbMatchs,
                         const Equipe equipes[], int nbEquipes);

/* Suppression en masse utilisee lors de la suppression d'une equipe */
void supprimerMatchsEquipe(Match matchs[], int *nbMatchs, int idEquipe);

/* Affichage */
void afficherMatch(const Match *match, const Equipe equipes[], int nbEquipes);
void afficherMatchsParStatut(const Match matchs[], int nbMatchs,
                             const Equipe equipes[], int nbEquipes,
                             int statut);
void afficherHistoriqueEquipe(const Match matchs[], int nbMatchs,
                              const Equipe equipes[], int nbEquipes,
                              int idEquipe);

#endif
