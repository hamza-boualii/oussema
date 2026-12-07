#include <stdio.h>
#include <string.h>

#include "entrainement.h"

/* Retourne le plus grand identifiant existant + 1. */
int prochainIdEntrainement(const Entrainement entrainements[],
                           int nbEntrainements)
{
    int i;
    int maximum = 0;

    for (i = 0; i < nbEntrainements; i++) {
        if (entrainements[i].id > maximum) {
            maximum = entrainements[i].id;
        }
    }

    return maximum + 1;
}

/* Retourne l'indice de l'entrainement ou -1 s'il n'existe pas. */
int indiceEntrainementParId(const Entrainement entrainements[],
                            int nbEntrainements, int id)
{
    int i;

    for (i = 0; i < nbEntrainements; i++) {
        if (entrainements[i].id == id) {
            return i;
        }
    }

    return -1;
}

/* Compte les entrainements d'une equipe. */
int compterEntrainementsEquipe(const Entrainement entrainements[],
                               int nbEntrainements, int idEquipe)
{
    int i;
    int total = 0;

    for (i = 0; i < nbEntrainements; i++) {
        if (entrainements[i].idEquipe == idEquipe) {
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

/* Fait choisir un type d'entrainement parmi les trois types prevus. */
static void saisirType(char *destination)
{
    static const char *types[3] = {
        "Physique", "Tactique", "Technique"
    };
    int choix;

    printf("Type d'entrainement :\n");
    printf("  1. Physique\n");
    printf("  2. Tactique\n");
    printf("  3. Technique\n");

    choix = lireEntier("Votre choix : ", 1, 3);
    strcpy(destination, types[choix - 1]);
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

/* Cree une cle de tri AAAAMMJJHHMM a partir de la date et de l'heure. */
static long cleTemporelle(const Entrainement *entrainement)
{
    return dateEnNombre(entrainement->date) * 10000L +
           heureEnNombre(entrainement->heure);
}

/* Planifie un entrainement pour une equipe existante. */
void planifierEntrainement(Entrainement entrainements[], int *nbEntrainements,
                           const Equipe equipes[], int nbEquipes)
{
    Entrainement nouveau;

    if (*nbEntrainements >= MAX_ENTRAINEMENTS) {
        printf("Impossible de planifier : capacite maximale (%d) atteinte.\n",
               MAX_ENTRAINEMENTS);
        return;
    }

    if (nbEquipes == 0) {
        printf("Aucune equipe enregistree. Ajoutez d'abord une equipe.\n");
        return;
    }

    printf("\n--- Planification d'un entrainement ---\n");

    nouveau.id = prochainIdEntrainement(entrainements, *nbEntrainements);
    nouveau.idEquipe = lireIdEquipeExistante(equipes, nbEquipes,
                                             "ID de l'equipe : ");
    lireDateValide("Date (JJ/MM/AAAA) : ", nouveau.date);
    lireHeureValide("Heure (HH:MM) : ", nouveau.heure);
    nouveau.duree = lireEntier("Duree en minutes (entre 15 et 240) : ",
                               15, 240);
    saisirType(nouveau.type);
    lireChaine("Lieu : ", nouveau.lieu, TAILLE_TEXTE);

    entrainements[*nbEntrainements] = nouveau;
    (*nbEntrainements)++;

    printf("Entrainement planifie avec succes (ID %d) pour l'equipe %s.\n",
           nouveau.id, nomEquipeParId(equipes, nbEquipes, nouveau.idEquipe));
}

/* Modifie une seance existante. */
void modifierEntrainement(Entrainement entrainements[], int nbEntrainements,
                          const Equipe equipes[], int nbEquipes)
{
    int id;
    int indice;

    if (nbEntrainements == 0) {
        printf("Aucun entrainement enregistre.\n");
        return;
    }

    id = lireEntier("ID de l'entrainement a modifier : ", 1, 999999);
    indice = indiceEntrainementParId(entrainements, nbEntrainements, id);

    if (indice == -1) {
        printf("Entrainement introuvable (ID %d).\n", id);
        return;
    }

    printf("\n--- Modification de l'entrainement ID %d ---\n", id);
    afficherEntrainement(&entrainements[indice], equipes, nbEquipes);

    entrainements[indice].idEquipe =
        lireIdEquipeExistante(equipes, nbEquipes,
                              "Nouvel ID de l'equipe : ");
    lireDateValide("Nouvelle date (JJ/MM/AAAA) : ",
                   entrainements[indice].date);
    lireHeureValide("Nouvelle heure (HH:MM) : ",
                    entrainements[indice].heure);
    entrainements[indice].duree = lireEntier(
        "Nouvelle duree en minutes (entre 15 et 240) : ", 15, 240);
    saisirType(entrainements[indice].type);
    lireChaine("Nouveau lieu : ", entrainements[indice].lieu, TAILLE_TEXTE);

    printf("Entrainement modifie avec succes.\n");
}

/* Annule (supprime) une seance. */
int annulerEntrainement(Entrainement entrainements[], int *nbEntrainements,
                        int id)
{
    int indice;
    int i;

    indice = indiceEntrainementParId(entrainements, *nbEntrainements, id);

    if (indice == -1) {
        return 0;
    }

    for (i = indice; i < *nbEntrainements - 1; i++) {
        entrainements[i] = entrainements[i + 1];
    }

    (*nbEntrainements)--;
    return 1;
}

/* Supprime tous les entrainements d'une equipe. */
void supprimerEntrainementsEquipe(Entrainement entrainements[],
                                  int *nbEntrainements, int idEquipe)
{
    int i = 0;

    while (i < *nbEntrainements) {
        if (entrainements[i].idEquipe == idEquipe) {
            int j;
            for (j = i; j < *nbEntrainements - 1; j++) {
                entrainements[j] = entrainements[j + 1];
            }
            (*nbEntrainements)--;
        } else {
            i++;
        }
    }
}

/* Affichage detaille d'un entrainement. */
void afficherEntrainement(const Entrainement *entrainement,
                          const Equipe equipes[], int nbEquipes)
{
    printf("\n--- Informations de l'entrainement ---\n");
    printf("ID               : %d\n", entrainement->id);
    printf("Equipe           : %s (ID %d)\n",
           nomEquipeParId(equipes, nbEquipes, entrainement->idEquipe),
           entrainement->idEquipe);
    printf("Date             : %s\n", entrainement->date);
    printf("Heure            : %s\n", entrainement->heure);
    printf("Duree            : %d minutes\n", entrainement->duree);
    printf("Type             : %s\n", entrainement->type);
    printf("Lieu             : %s\n", entrainement->lieu);
}

/* Affiche tous les entrainements dans un tableau. */
void afficherTousEntrainements(const Entrainement entrainements[],
                               int nbEntrainements,
                               const Equipe equipes[], int nbEquipes)
{
    int i;

    afficherSousTitre("LISTE DES ENTRAINEMENTS");

    if (nbEntrainements == 0) {
        printf("Aucun entrainement enregistre.\n");
        return;
    }

    printf("%-5s %-18s %-12s %-7s %-10s %-12s %-20s\n",
           "ID", "Equipe", "Date", "Heure", "Duree", "Type", "Lieu");
    afficherLigne(90);

    for (i = 0; i < nbEntrainements; i++) {
        printf("%-5d %-18s %-12s %-7s %-10d %-12s %-20s\n",
               entrainements[i].id,
               nomEquipeParId(equipes, nbEquipes,
                              entrainements[i].idEquipe),
               entrainements[i].date,
               entrainements[i].heure,
               entrainements[i].duree,
               entrainements[i].type,
               entrainements[i].lieu);
    }
}

/* Affiche le calendrier trie d'une equipe. */
void afficherCalendrierEquipe(const Entrainement entrainements[],
                              int nbEntrainements,
                              const Equipe equipes[], int nbEquipes,
                              int idEquipe)
{
    int indices[MAX_ENTRAINEMENTS];
    int nombre = 0;
    int indiceEquipe = indiceEquipeParId(equipes, nbEquipes, idEquipe);
    int i;
    int j;

    if (indiceEquipe == -1) {
        printf("Equipe introuvable (ID %d).\n", idEquipe);
        return;
    }

    printf("\n--- Calendrier de l'equipe %s ---\n",
           equipes[indiceEquipe].nom);

    for (i = 0; i < nbEntrainements; i++) {
        if (entrainements[i].idEquipe == idEquipe) {
            indices[nombre] = i;
            nombre++;
        }
    }

    if (nombre == 0) {
        printf("Aucun entrainement planifie pour cette equipe.\n");
        return;
    }

    /* Tri par date puis par heure (tri a bulles sur les indices). */
    for (i = 0; i < nombre - 1; i++) {
        for (j = 0; j < nombre - 1 - i; j++) {
            if (cleTemporelle(&entrainements[indices[j]]) >
                cleTemporelle(&entrainements[indices[j + 1]])) {
                int temporaire = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = temporaire;
            }
        }
    }

    printf("%-5s %-12s %-7s %-10s %-12s %-20s\n",
           "ID", "Date", "Heure", "Duree", "Type", "Lieu");
    afficherLigne(75);

    for (i = 0; i < nombre; i++) {
        const Entrainement *e = &entrainements[indices[i]];
        printf("%-5d %-12s %-7s %-10d %-12s %-20s\n",
               e->id, e->date, e->heure, e->duree, e->type, e->lieu);
    }

    printf("Total : %d entrainement(s).\n", nombre);
}

/* Affiche les entrainements d'un type choisi. */
void afficherEntrainementsParType(const Entrainement entrainements[],
                                  int nbEntrainements,
                                  const Equipe equipes[], int nbEquipes)
{
    char type[TAILLE_NOM];
    int i;
    int total = 0;

    if (nbEntrainements == 0) {
        printf("Aucun entrainement enregistre.\n");
        return;
    }

    saisirType(type);

    printf("\n--- Entrainements de type %s ---\n", type);
    printf("%-5s %-18s %-12s %-7s %-10s %-20s\n",
           "ID", "Equipe", "Date", "Heure", "Duree", "Lieu");
    afficherLigne(80);

    for (i = 0; i < nbEntrainements; i++) {
        if (strcmp(entrainements[i].type, type) == 0) {
            printf("%-5d %-18s %-12s %-7s %-10d %-20s\n",
                   entrainements[i].id,
                   nomEquipeParId(equipes, nbEquipes,
                                  entrainements[i].idEquipe),
                   entrainements[i].date,
                   entrainements[i].heure,
                   entrainements[i].duree,
                   entrainements[i].lieu);
            total++;
        }
    }

    if (total == 0) {
        printf("Aucun entrainement de ce type.\n");
    } else {
        printf("Total : %d entrainement(s).\n", total);
    }
}
