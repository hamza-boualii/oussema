#ifndef ENTRAINEUR_H
#define ENTRAINEUR_H

#include "equipe.h"

#define MAX_ENTRAINEURS 30

typedef struct {
    int id;
    char nom[TAILLE_NOM];
    char prenom[TAILLE_NOM];
    int age;
    int anneesExperience;
    char specialite[TAILLE_NOM];
} Entraineur;

/* Recherche et identifiants */
int prochainIdEntraineur(const Entraineur entraineurs[], int nbEntraineurs);
int indiceEntraineurParId(const Entraineur entraineurs[], int nbEntraineurs,
                          int id);

/* Operations du module */
void ajouterEntraineur(Entraineur entraineurs[], int *nbEntraineurs);
void modifierEntraineur(Entraineur entraineurs[], int nbEntraineurs);
int supprimerEntraineur(Entraineur entraineurs[], int *nbEntraineurs,
                        Equipe equipes[], int nbEquipes, int id);

/* Affectation aux equipes */
void affecterEntraineur(Equipe equipes[], int nbEquipes,
                        const Entraineur entraineurs[], int nbEntraineurs);
void changerEntraineur(Equipe equipes[], int nbEquipes,
                       const Entraineur entraineurs[], int nbEntraineurs);

/* Affichage */
void afficherEntraineur(const Entraineur *entraineur);
void afficherTousEntraineurs(const Entraineur entraineurs[], int nbEntraineurs,
                             const Equipe equipes[], int nbEquipes);
void afficherEquipeDirigee(const Entraineur entraineurs[], int nbEntraineurs,
                           const Equipe equipes[], int nbEquipes);
void afficherEntraineurEquipe(const Entraineur entraineurs[], int nbEntraineurs,
                              const Equipe equipes[], int nbEquipes,
                              int idEquipe);

#endif
