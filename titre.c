#include <stdio.h>
#include <string.h>

#include "titre.h"

/* Retourne le plus grand identifiant existant + 1. */
int prochainIdTitre(const Titre titres[], int nbTitres)
{
    int i;
    int maximum = 0;

    for (i = 0; i < nbTitres; i++) {
        if (titres[i].id > maximum) {
            maximum = titres[i].id;
        }
    }

    return maximum + 1;
}

/* Retourne l'indice du titre ou -1 s'il n'existe pas. */
int indiceTitreParId(const Titre titres[], int nbTitres, int id)
{
    int i;

    for (i = 0; i < nbTitres; i++) {
        if (titres[i].id == id) {
            return i;
        }
    }

    return -1;
}

/* Compte les titres remportes par une equipe. */
int compterTitresEquipe(const Titre titres[], int nbTitres, int idEquipe)
{
    int i;
    int total = 0;

    for (i = 0; i < nbTitres; i++) {
        if (titres[i].idEquipe == idEquipe) {
            total++;
        }
    }

    return total;
}

/* Retourne le nom de l'equipe ou un texte par defaut. */
static const char *nomEquipeParId(const Equipe equipes[], int nbEquipes,
                                  int idEquipe)
{
    int indice = indiceEquipeParId(equipes, nbEquipes, idEquipe);

    if (indice == -1) {
        return "(equipe inconnue)";
    }

    return equipes[indice].nom;
}

/* Demande un ID d'equipe existant. */
static int lireIdEquipeExistante(const Equipe equipes[], int nbEquipes,
                                 const char *invite)
{
    int id;

    while (1) {
        id = lireEntier(invite, 1, 999999);
        if (indiceEquipeParId(equipes, nbEquipes, id) != -1) {
            return id;
        }
        printf("Equipe introuvable. Veuillez saisir un ID existant.\n");
    }
}

/* Ajoute un titre remporte par une equipe existante. */
void ajouterTitre(Titre titres[], int *nbTitres,
                  const Equipe equipes[], int nbEquipes)
{
    Titre nouveau;

    if (*nbTitres >= MAX_TITRES) {
        printf("Impossible d'ajouter un titre : capacite maximale (%d) atteinte.\n",
               MAX_TITRES);
        return;
    }

    if (nbEquipes == 0) {
        printf("Aucune equipe enregistree. Ajoutez d'abord une equipe.\n");
        return;
    }

    printf("\n--- Ajout d'un titre ---\n");

    nouveau.id = prochainIdTitre(titres, *nbTitres);
    nouveau.idEquipe = lireIdEquipeExistante(equipes, nbEquipes,
                                             "ID de l'equipe gagnante : ");
    lireChaine("Nom du titre : ", nouveau.nom, TAILLE_TEXTE);
    lireChaine("Competition : ", nouveau.competition, TAILLE_TEXTE);
    lireChaine("Saison (exemple 2024-2025) : ", nouveau.saison, TAILLE_NOM);
    nouveau.annee = lireEntier("Annee d'obtention (entre 1900 et 2100) : ",
                               1900, 2100);

    titres[*nbTitres] = nouveau;
    (*nbTitres)++;

    printf("Titre ajoute avec succes (ID %d) a l'equipe %s.\n",
           nouveau.id, nomEquipeParId(equipes, nbEquipes, nouveau.idEquipe));
}

/* Modifie les informations d'un titre. */
void modifierTitre(Titre titres[], int nbTitres,
                   const Equipe equipes[], int nbEquipes)
{
    int id;
    int indice;

    if (nbTitres == 0) {
        printf("Aucun titre enregistre.\n");
        return;
    }

    id = lireEntier("ID du titre a modifier : ", 1, 999999);
    indice = indiceTitreParId(titres, nbTitres, id);

    if (indice == -1) {
        printf("Titre introuvable (ID %d).\n", id);
        return;
    }

    printf("\n--- Modification du titre %s ---\n", titres[indice].nom);

    titres[indice].idEquipe = lireIdEquipeExistante(
        equipes, nbEquipes, "Nouvel ID de l'equipe gagnante : ");
    lireChaine("Nouveau nom du titre : ", titres[indice].nom, TAILLE_TEXTE);
    lireChaine("Nouvelle competition : ",
               titres[indice].competition, TAILLE_TEXTE);
    lireChaine("Nouvelle saison : ", titres[indice].saison, TAILLE_NOM);
    titres[indice].annee = lireEntier(
        "Nouvelle annee d'obtention (entre 1900 et 2100) : ", 1900, 2100);

    printf("Titre modifie avec succes.\n");
}

/* Supprime un titre du tableau. */
int supprimerTitre(Titre titres[], int *nbTitres, int id)
{
    int indice;
    int i;

    indice = indiceTitreParId(titres, *nbTitres, id);

    if (indice == -1) {
        return 0;
    }

    for (i = indice; i < *nbTitres - 1; i++) {
        titres[i] = titres[i + 1];
    }

    (*nbTitres)--;
    return 1;
}

/* Supprime tous les titres d'une equipe. */
void supprimerTitresEquipe(Titre titres[], int *nbTitres, int idEquipe)
{
    int i = 0;

    while (i < *nbTitres) {
        if (titres[i].idEquipe == idEquipe) {
            int j;
            for (j = i; j < *nbTitres - 1; j++) {
                titres[j] = titres[j + 1];
            }
            (*nbTitres)--;
        } else {
            i++;
        }
    }
}

/* Affichage detaille d'un titre. */
void afficherTitre(const Titre *titre,
                   const Equipe equipes[], int nbEquipes)
{
    printf("\n--- Informations du titre ---\n");
    printf("ID               : %d\n", titre->id);
    printf("Nom              : %s\n", titre->nom);
    printf("Competition      : %s\n", titre->competition);
    printf("Saison           : %s\n", titre->saison);
    printf("Annee            : %d\n", titre->annee);
    printf("Equipe           : %s (ID %d)\n",
           nomEquipeParId(equipes, nbEquipes, titre->idEquipe),
           titre->idEquipe);
}

/* Affiche tous les titres enregistres. */
void afficherTousTitres(const Titre titres[], int nbTitres,
                        const Equipe equipes[], int nbEquipes)
{
    int i;

    afficherSousTitre("LISTE DES TITRES ET TROPHEES");

    if (nbTitres == 0) {
        printf("Aucun titre enregistre.\n");
        return;
    }

    printf("%-5s %-26s %-24s %-12s %-6s %-18s\n",
           "ID", "Titre", "Competition", "Saison", "Annee", "Equipe");
    afficherLigne(100);

    for (i = 0; i < nbTitres; i++) {
        printf("%-5d %-26s %-24s %-12s %-6d %-18s\n",
               titres[i].id,
               titres[i].nom,
               titres[i].competition,
               titres[i].saison,
               titres[i].annee,
               nomEquipeParId(equipes, nbEquipes, titres[i].idEquipe));
    }
}

/* Affiche les titres remportes par une equipe donnee. */
void afficherTitresEquipe(const Titre titres[], int nbTitres,
                          const Equipe equipes[], int nbEquipes,
                          int idEquipe)
{
    int indiceEquipe = indiceEquipeParId(equipes, nbEquipes, idEquipe);
    int i;
    int total = 0;

    if (indiceEquipe == -1) {
        printf("Equipe introuvable (ID %d).\n", idEquipe);
        return;
    }

    printf("\n--- Palmares de l'equipe %s ---\n",
           equipes[indiceEquipe].nom);
    printf("%-5s %-26s %-24s %-12s %-6s\n",
           "ID", "Titre", "Competition", "Saison", "Annee");
    afficherLigne(85);

    for (i = 0; i < nbTitres; i++) {
        if (titres[i].idEquipe == idEquipe) {
            printf("%-5d %-26s %-24s %-12s %-6d\n",
                   titres[i].id,
                   titres[i].nom,
                   titres[i].competition,
                   titres[i].saison,
                   titres[i].annee);
            total++;
        }
    }

    if (total == 0) {
        printf("Cette equipe n'a remporte aucun titre.\n");
    } else {
        printf("Total : %d titre(s).\n", total);
    }
}

/* Affiche le palmares complet d'un club via ses equipes. */
void afficherPalmaresClub(const Titre titres[], int nbTitres,
                          const Equipe equipes[], int nbEquipes,
                          const Club clubs[], int nbClubs, int idClub)
{
    int indiceClub = indiceClubParId(clubs, nbClubs, idClub);
    int i;
    int j;
    int total = 0;

    if (indiceClub == -1) {
        printf("Club introuvable (ID %d).\n", idClub);
        return;
    }

    printf("\n--- Palmares du club %s ---\n", clubs[indiceClub].nom);
    printf("%-18s %-26s %-24s %-12s %-6s\n",
           "Equipe", "Titre", "Competition", "Saison", "Annee");
    afficherLigne(92);

    for (i = 0; i < nbEquipes; i++) {
        if (equipes[i].idClub != idClub) {
            continue;
        }

        for (j = 0; j < nbTitres; j++) {
            if (titres[j].idEquipe == equipes[i].id) {
                printf("%-18s %-26s %-24s %-12s %-6d\n",
                       equipes[i].nom,
                       titres[j].nom,
                       titres[j].competition,
                       titres[j].saison,
                       titres[j].annee);
                total++;
            }
        }
    }

    if (total == 0) {
        printf("Ce club ne possede aucun titre.\n");
    } else {
        printf("Total : %d titre(s) pour le club.\n", total);
    }
}
