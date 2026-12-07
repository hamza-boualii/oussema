#include <stdio.h>

#include "club.h"

/* Retourne le plus grand identifiant existant + 1. */
int prochainIdClub(const Club clubs[], int nbClubs)
{
    int i;
    int maximum = 0;

    for (i = 0; i < nbClubs; i++) {
        if (clubs[i].id > maximum) {
            maximum = clubs[i].id;
        }
    }

    return maximum + 1;
}

/* Retourne l'indice du club ou -1 s'il n'existe pas. */
int indiceClubParId(const Club clubs[], int nbClubs, int id)
{
    int i;

    for (i = 0; i < nbClubs; i++) {
        if (clubs[i].id == id) {
            return i;
        }
    }

    return -1;
}

/* Ajoute un club apres avoir verifie la capacite du tableau. */
void ajouterClub(Club clubs[], int *nbClubs)
{
    Club nouveau;

    if (*nbClubs >= MAX_CLUBS) {
        printf("Impossible d'ajouter un club : capacite maximale (%d) atteinte.\n",
               MAX_CLUBS);
        return;
    }

    printf("\n--- Ajout d'un club ---\n");

    nouveau.id = prochainIdClub(clubs, *nbClubs);
    lireChaine("Nom du club : ", nouveau.nom, TAILLE_NOM);
    lireChaine("Adresse : ", nouveau.adresse, TAILLE_TEXTE);
    nouveau.anneeCreation = lireEntier(
        "Annee de creation (entre 1800 et 2100) : ", 1800, 2100);
    lireChaine("President : ", nouveau.president, TAILLE_NOM);

    clubs[*nbClubs] = nouveau;
    (*nbClubs)++;

    printf("Club ajoute avec succes (ID %d).\n", nouveau.id);
}

/* Modifie les informations d'un club existant. L'identifiant reste inchange. */
void modifierClub(Club clubs[], int nbClubs)
{
    int id;
    int indice;

    if (nbClubs == 0) {
        printf("Aucun club enregistre.\n");
        return;
    }

    id = lireEntier("ID du club a modifier : ", 1, 999999);
    indice = indiceClubParId(clubs, nbClubs, id);

    if (indice == -1) {
        printf("Club introuvable (ID %d).\n", id);
        return;
    }

    printf("\n--- Modification du club %s ---\n", clubs[indice].nom);

    lireChaine("Nouveau nom : ", clubs[indice].nom, TAILLE_NOM);
    lireChaine("Nouvelle adresse : ", clubs[indice].adresse, TAILLE_TEXTE);
    clubs[indice].anneeCreation = lireEntier(
        "Nouvelle annee de creation (entre 1800 et 2100) : ", 1800, 2100);
    lireChaine("Nouveau president : ", clubs[indice].president, TAILLE_NOM);

    printf("Club modifie avec succes.\n");
}

/* Affiche les informations d'un club choisi par son identifiant. */
void afficherInfosClub(const Club clubs[], int nbClubs)
{
    int id;
    int indice;

    if (nbClubs == 0) {
        printf("Aucun club enregistre.\n");
        return;
    }

    id = lireEntier("ID du club a afficher : ", 1, 999999);
    indice = indiceClubParId(clubs, nbClubs, id);

    if (indice == -1) {
        printf("Club introuvable (ID %d).\n", id);
        return;
    }

    afficherClub(&clubs[indice]);
}

/* Affichage detaille d'un club. */
void afficherClub(const Club *club)
{
    printf("\n--- Informations du club ---\n");
    printf("ID               : %d\n", club->id);
    printf("Nom              : %s\n", club->nom);
    printf("Adresse          : %s\n", club->adresse);
    printf("Annee creation   : %d\n", club->anneeCreation);
    printf("President        : %s\n", club->president);
}

/* Affiche tous les clubs enregistres. */
void afficherTousClubs(const Club clubs[], int nbClubs)
{
    int i;

    afficherSousTitre("LISTE DES CLUBS");

    if (nbClubs == 0) {
        printf("Aucun club enregistre.\n");
        return;
    }

    for (i = 0; i < nbClubs; i++) {
        afficherClub(&clubs[i]);
        if (i < nbClubs - 1) {
            afficherLigne(70);
        }
    }
}
