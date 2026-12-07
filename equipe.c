#include <stdio.h>
#include <string.h>

#include "equipe.h"

/* Retourne le plus grand identifiant existant + 1. */
int prochainIdEquipe(const Equipe equipes[], int nbEquipes)
{
    int i;
    int maximum = 0;

    for (i = 0; i < nbEquipes; i++) {
        if (equipes[i].id > maximum) {
            maximum = equipes[i].id;
        }
    }

    return maximum + 1;
}

/* Retourne l'indice de l'equipe ou -1 si elle n'existe pas. */
int indiceEquipeParId(const Equipe equipes[], int nbEquipes, int id)
{
    int i;

    for (i = 0; i < nbEquipes; i++) {
        if (equipes[i].id == id) {
            return i;
        }
    }

    return -1;
}

/* Compte les equipes appartenant a un club. */
int compterEquipesDuClub(const Equipe equipes[], int nbEquipes, int idClub)
{
    int i;
    int total = 0;

    for (i = 0; i < nbEquipes; i++) {
        if (equipes[i].idClub == idClub) {
            total++;
        }
    }

    return total;
}

/* Retourne le nom du club, ou un texte par defaut s'il est introuvable. */
static const char *nomClubParId(const Club clubs[], int nbClubs, int idClub)
{
    int indice = indiceClubParId(clubs, nbClubs, idClub);

    if (indice == -1) {
        return "(club inconnu)";
    }

    return clubs[indice].nom;
}

/* Ajoute une equipe rattachee a un club existant. */
void ajouterEquipe(Equipe equipes[], int *nbEquipes,
                   const Club clubs[], int nbClubs)
{
    Equipe nouvelle;
    int idClub;
    int indiceClub;

    if (*nbEquipes >= MAX_EQUIPES) {
        printf("Impossible d'ajouter une equipe : capacite maximale (%d) atteinte.\n",
               MAX_EQUIPES);
        return;
    }

    if (nbClubs == 0) {
        printf("Aucun club enregistre. Ajoutez d'abord un club.\n");
        return;
    }

    printf("\n--- Ajout d'une equipe ---\n");

    while (1) {
        idClub = lireEntier("ID du club proprietaire : ", 1, 999999);
        indiceClub = indiceClubParId(clubs, nbClubs, idClub);
        if (indiceClub != -1) {
            break;
        }
        printf("Club introuvable. Veuillez saisir un ID de club existant.\n");
    }

    nouvelle.id = prochainIdEquipe(equipes, *nbEquipes);
    nouvelle.idClub = idClub;
    nouvelle.idEntraineur = 0;

    lireChaine("Nom de l'equipe : ", nouvelle.nom, TAILLE_NOM);
    lireChaine("Categorie (Seniors, U19, U17...) : ",
               nouvelle.categorie, TAILLE_NOM);
    lireChaine("Division : ", nouvelle.division, TAILLE_NOM);
    lireChaine("Saison (exemple 2025-2026) : ", nouvelle.saison, TAILLE_NOM);

    equipes[*nbEquipes] = nouvelle;
    (*nbEquipes)++;

    printf("Equipe ajoutee avec succes (ID %d) au club %s.\n",
           nouvelle.id, clubs[indiceClub].nom);
}

/* Modifie une equipe. Le club et l'entraineur restent inchanges. */
void modifierEquipe(Equipe equipes[], int nbEquipes,
                    const Club clubs[], int nbClubs)
{
    int id;
    int indice;

    if (nbEquipes == 0) {
        printf("Aucune equipe enregistree.\n");
        return;
    }

    id = lireEntier("ID de l'equipe a modifier : ", 1, 999999);
    indice = indiceEquipeParId(equipes, nbEquipes, id);

    if (indice == -1) {
        printf("Equipe introuvable (ID %d).\n", id);
        return;
    }

    printf("\n--- Modification de l'equipe %s ---\n", equipes[indice].nom);

    lireChaine("Nouveau nom : ", equipes[indice].nom, TAILLE_NOM);
    lireChaine("Nouvelle categorie : ", equipes[indice].categorie, TAILLE_NOM);
    lireChaine("Nouvelle division : ", equipes[indice].division, TAILLE_NOM);
    lireChaine("Nouvelle saison : ", equipes[indice].saison, TAILLE_NOM);

    printf("Equipe modifiee avec succes (club : %s).\n",
           nomClubParId(clubs, nbClubs, equipes[indice].idClub));
}

/*
 * Supprime une equipe du tableau.
 * La suppression des donnees liees (joueurs, seances, matchs, titres)
 * est orchestree par le menu principal avant cet appel.
 */
int supprimerEquipe(Equipe equipes[], int *nbEquipes, int id)
{
    int indice;
    int i;

    indice = indiceEquipeParId(equipes, *nbEquipes, id);

    if (indice == -1) {
        return 0;
    }

    for (i = indice; i < *nbEquipes - 1; i++) {
        equipes[i] = equipes[i + 1];
    }

    (*nbEquipes)--;
    return 1;
}

/* Affichage detaille d'une equipe. */
void afficherEquipe(const Equipe *equipe)
{
    printf("\n--- Informations de l'equipe ---\n");
    printf("ID               : %d\n", equipe->id);
    printf("Nom              : %s\n", equipe->nom);
    printf("Categorie        : %s\n", equipe->categorie);
    printf("Division         : %s\n", equipe->division);
    printf("Saison           : %s\n", equipe->saison);
    printf("ID club          : %d\n", equipe->idClub);

    if (equipe->idEntraineur == 0) {
        printf("Entraineur       : aucun\n");
    } else {
        printf("Entraineur (ID)  : %d\n", equipe->idEntraineur);
    }
}

/* Affiche un tableau recapitulatif de toutes les equipes. */
void afficherToutesEquipes(const Equipe equipes[], int nbEquipes,
                           const Club clubs[], int nbClubs)
{
    int i;

    afficherSousTitre("LISTE DES EQUIPES");

    if (nbEquipes == 0) {
        printf("Aucune equipe enregistree.\n");
        return;
    }

    printf("%-5s %-18s %-12s %-18s %-12s %-20s\n",
           "ID", "Nom", "Categorie", "Division", "Saison", "Club");
    afficherLigne(90);

    for (i = 0; i < nbEquipes; i++) {
        printf("%-5d %-18s %-12s %-18s %-12s %-20s\n",
               equipes[i].id,
               equipes[i].nom,
               equipes[i].categorie,
               equipes[i].division,
               equipes[i].saison,
               nomClubParId(clubs, nbClubs, equipes[i].idClub));
    }
}

/* Affiche les equipes appartenant a un club donne. */
void afficherEquipesDuClub(const Equipe equipes[], int nbEquipes,
                           const Club clubs[], int nbClubs, int idClub)
{
    int indiceClub = indiceClubParId(clubs, nbClubs, idClub);
    int i;
    int trouvee = 0;

    if (indiceClub == -1) {
        printf("Club introuvable (ID %d).\n", idClub);
        return;
    }

    printf("\n--- Equipes du club %s ---\n", clubs[indiceClub].nom);

    printf("%-5s %-18s %-12s %-18s %-12s\n",
           "ID", "Nom", "Categorie", "Division", "Saison");
    afficherLigne(75);

    for (i = 0; i < nbEquipes; i++) {
        if (equipes[i].idClub == idClub) {
            printf("%-5d %-18s %-12s %-18s %-12s\n",
                   equipes[i].id,
                   equipes[i].nom,
                   equipes[i].categorie,
                   equipes[i].division,
                   equipes[i].saison);
            trouvee = 1;
        }
    }

    if (!trouvee) {
        printf("Ce club ne possede aucune equipe.\n");
    }
}
