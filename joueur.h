#ifndef JOUEUR_H
#define JOUEUR_H

#include "equipe.h"

#define MAX_JOUEURS 200

typedef struct {
    int id;
    char nom[TAILLE_NOM];
    char prenom[TAILLE_NOM];
    char dateNaissance[TAILLE_DATE];
    char nationalite[TAILLE_NOM];
    int numeroMaillot;
    char poste[TAILLE_NOM];
    int idEquipe;
} Joueur;

/* Recherche et comptage */
int prochainIdJoueur(const Joueur joueurs[], int nbJoueurs);
int indiceJoueurParId(const Joueur joueurs[], int nbJoueurs, int id);
int compterJoueursEquipe(const Joueur joueurs[], int nbJoueurs, int idEquipe);

/* Operations du module */
void ajouterJoueur(Joueur joueurs[], int *nbJoueurs,
                   const Equipe equipes[], int nbEquipes);
void modifierJoueur(Joueur joueurs[], int nbJoueurs,
                    const Equipe equipes[], int nbEquipes);
int supprimerJoueur(Joueur joueurs[], int *nbJoueurs, int id);
void transfererJoueur(Joueur joueurs[], int nbJoueurs,
                      const Equipe equipes[], int nbEquipes);

/* Suppression en masse utilisee lors de la suppression d'une equipe */
void supprimerJoueursEquipe(Joueur joueurs[], int *nbJoueurs, int idEquipe);

/* Affichage */
void afficherJoueur(const Joueur *joueur,
                    const Equipe equipes[], int nbEquipes);
void afficherTousJoueurs(const Joueur joueurs[], int nbJoueurs,
                         const Equipe equipes[], int nbEquipes);
void afficherJoueursEquipe(const Joueur joueurs[], int nbJoueurs,
                           const Equipe equipes[], int nbEquipes,
                           int idEquipe);
void afficherJoueursParPoste(const Joueur joueurs[], int nbJoueurs,
                             const Equipe equipes[], int nbEquipes);

#endif
