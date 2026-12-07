#include <stdio.h>
#include <string.h>

#include "match.h"

/* Retourne le plus grand identifiant existant + 1. */
int prochainIdMatch(const Match matchs[], int nbMatchs)
{
    int i;
    int maximum = 0;

    for (i = 0; i < nbMatchs; i++) {
        if (matchs[i].id > maximum) {
            maximum = matchs[i].id;
        }
    }

    return maximum + 1;
}

/* Retourne l'indice du match ou -1 s'il n'existe pas. */
int indiceMatchParId(const Match matchs[], int nbMatchs, int id)
{
    int i;

    for (i = 0; i < nbMatchs; i++) {
        if (matchs[i].id == id) {
            return i;
        }
    }

    return -1;
}

/* Compte les matchs d'une equipe. */
int compterMatchsEquipe(const Match matchs[], int nbMatchs, int idEquipe)
{
    int i;
    int total = 0;

    for (i = 0; i < nbMatchs; i++) {
        if (matchs[i].idEquipe == idEquipe) {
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

/* Retourne le texte correspondant au statut d'un match. */
static const char *texteStatutMatch(int statut)
{
    if (statut == MATCH_TERMINE) {
        return "Termine";
    }
    if (statut == MATCH_ANNULE) {
        return "Annule";
    }
    return "Programme";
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

/* Demande un adversaire different de l'equipe interne. */
static void saisirAdversaire(char *destination,
                             const char *nomEquipeInterne)
{
    while (1) {
        lireChaine("Nom de l'adversaire : ", destination, TAILLE_TEXTE);

        if (!chainesEgalesIgnoreCasse(destination, nomEquipeInterne)) {
            return;
        }

        printf("Une equipe ne peut pas jouer contre elle-meme.\n");
    }
}

/* Ecrit le score dans un texte, ou "-" si le match n'est pas termine. */
static void formaterScore(const Match *match, char *destination, int taille)
{
    if (match->statut == MATCH_TERMINE) {
        snprintf(destination, taille, "%d - %d",
                 match->butsEquipe, match->butsAdversaire);
    } else {
        strcpy(destination, "-");
    }
}

/* Cree une cle de tri a partir de la date et de l'identifiant. */
static long cleMatch(const Match *match)
{
    return dateEnNombre(match->date) * 1000L + match->id;
}

/* Programme un nouveau match pour une equipe du club. */
void programmerMatch(Match matchs[], int *nbMatchs,
                     const Equipe equipes[], int nbEquipes)
{
    Match nouveau;
    int indiceEquipe;

    if (*nbMatchs >= MAX_MATCHS) {
        printf("Impossible de programmer un match : capacite maximale (%d) atteinte.\n",
               MAX_MATCHS);
        return;
    }

    if (nbEquipes == 0) {
        printf("Aucune equipe enregistree. Ajoutez d'abord une equipe.\n");
        return;
    }

    printf("\n--- Programmation d'un match ---\n");

    nouveau.id = prochainIdMatch(matchs, *nbMatchs);
    nouveau.idEquipe = lireIdEquipeExistante(equipes, nbEquipes,
                                             "ID de l'equipe du club : ");
    indiceEquipe = indiceEquipeParId(equipes, nbEquipes, nouveau.idEquipe);

    saisirAdversaire(nouveau.adversaire, equipes[indiceEquipe].nom);
    lireDateValide("Date du match (JJ/MM/AAAA) : ", nouveau.date);
    lireChaine("Lieu : ", nouveau.lieu, TAILLE_TEXTE);

    nouveau.butsEquipe = 0;
    nouveau.butsAdversaire = 0;
    nouveau.statut = MATCH_PROGRAMME;

    matchs[*nbMatchs] = nouveau;
    (*nbMatchs)++;

    printf("Match programme avec succes (ID %d) : %s contre %s.\n",
           nouveau.id, equipes[indiceEquipe].nom, nouveau.adversaire);
}

/* Modifie un match encore programme. */
void modifierMatch(Match matchs[], int nbMatchs,
                   const Equipe equipes[], int nbEquipes)
{
    int id;
    int indice;
    int indiceEquipe;

    if (nbMatchs == 0) {
        printf("Aucun match enregistre.\n");
        return;
    }

    id = lireEntier("ID du match a modifier : ", 1, 999999);
    indice = indiceMatchParId(matchs, nbMatchs, id);

    if (indice == -1) {
        printf("Match introuvable (ID %d).\n", id);
        return;
    }

    if (matchs[indice].statut != MATCH_PROGRAMME) {
        printf("Seul un match programme peut etre modifie (statut actuel : %s).\n",
               texteStatutMatch(matchs[indice].statut));
        return;
    }

    printf("\n--- Modification du match ID %d ---\n", id);
    afficherMatch(&matchs[indice], equipes, nbEquipes);

    matchs[indice].idEquipe =
        lireIdEquipeExistante(equipes, nbEquipes,
                              "Nouvel ID de l'equipe du club : ");
    indiceEquipe = indiceEquipeParId(equipes, nbEquipes,
                                     matchs[indice].idEquipe);

    saisirAdversaire(matchs[indice].adversaire, equipes[indiceEquipe].nom);
    lireDateValide("Nouvelle date (JJ/MM/AAAA) : ", matchs[indice].date);
    lireChaine("Nouveau lieu : ", matchs[indice].lieu, TAILLE_TEXTE);

    printf("Match modifie avec succes.\n");
}

/* Annule un match programme en changeant son statut. */
int annulerMatch(Match matchs[], int nbMatchs, int id)
{
    int indice = indiceMatchParId(matchs, nbMatchs, id);

    if (indice == -1) {
        return 0;
    }

    if (matchs[indice].statut == MATCH_TERMINE) {
        printf("Impossible d'annuler un match deja termine.\n");
        return 0;
    }

    if (matchs[indice].statut == MATCH_ANNULE) {
        printf("Ce match est deja annule.\n");
        return 0;
    }

    matchs[indice].statut = MATCH_ANNULE;
    printf("Match ID %d annule.\n", id);
    return 1;
}

/* Enregistre le resultat d'un match programme et le marque comme termine. */
void enregistrerResultat(Match matchs[], int nbMatchs,
                         const Equipe equipes[], int nbEquipes)
{
    int id;
    int indice;
    int butsEquipe;
    int butsAdversaire;

    if (nbMatchs == 0) {
        printf("Aucun match enregistre.\n");
        return;
    }

    id = lireEntier("ID du match termine : ", 1, 999999);
    indice = indiceMatchParId(matchs, nbMatchs, id);

    if (indice == -1) {
        printf("Match introuvable (ID %d).\n", id);
        return;
    }

    if (matchs[indice].statut != MATCH_PROGRAMME) {
        printf("Aucun resultat ne peut etre saisi : ce match est %s.\n",
               texteStatutMatch(matchs[indice].statut));
        return;
    }

    printf("\nMatch : %s contre %s\n",
           nomEquipeParId(equipes, nbEquipes, matchs[indice].idEquipe),
           matchs[indice].adversaire);

    butsEquipe = lireEntier("Buts de l'equipe du club (0-99) : ", 0, 99);
    butsAdversaire = lireEntier("Buts de l'adversaire (0-99) : ", 0, 99);

    matchs[indice].butsEquipe = butsEquipe;
    matchs[indice].butsAdversaire = butsAdversaire;
    matchs[indice].statut = MATCH_TERMINE;

    printf("Resultat enregistre : %s %d - %d %s.\n",
           nomEquipeParId(equipes, nbEquipes, matchs[indice].idEquipe),
           butsEquipe, butsAdversaire, matchs[indice].adversaire);
}

/* Supprime tous les matchs d'une equipe. */
void supprimerMatchsEquipe(Match matchs[], int *nbMatchs, int idEquipe)
{
    int i = 0;

    while (i < *nbMatchs) {
        if (matchs[i].idEquipe == idEquipe) {
            int j;
            for (j = i; j < *nbMatchs - 1; j++) {
                matchs[j] = matchs[j + 1];
            }
            (*nbMatchs)--;
        } else {
            i++;
        }
    }
}

/* Affichage detaille d'un match. */
void afficherMatch(const Match *match, const Equipe equipes[], int nbEquipes)
{
    char score[20];

    formaterScore(match, score, sizeof(score));

    printf("\n--- Informations du match ---\n");
    printf("ID               : %d\n", match->id);
    printf("Equipe du club   : %s (ID %d)\n",
           nomEquipeParId(equipes, nbEquipes, match->idEquipe),
           match->idEquipe);
    printf("Adversaire       : %s\n", match->adversaire);
    printf("Date             : %s\n", match->date);
    printf("Lieu             : %s\n", match->lieu);
    printf("Statut           : %s\n", texteStatutMatch(match->statut));
    printf("Score            : %s\n", score);
}

/* Affiche les matchs ayant un statut donne. */
void afficherMatchsParStatut(const Match matchs[], int nbMatchs,
                             const Equipe equipes[], int nbEquipes,
                             int statut)
{
    int i;
    int total = 0;
    const char *titre;

    if (statut == MATCH_TERMINE) {
        titre = "MATCHS TERMINES";
    } else if (statut == MATCH_ANNULE) {
        titre = "MATCHS ANNULES";
    } else {
        titre = "MATCHS PROGRAMMES";
    }

    afficherSousTitre(titre);

    printf("%-5s %-18s %-20s %-12s %-22s %-8s %-10s\n",
           "ID", "Equipe", "Adversaire", "Date", "Lieu", "Score", "Statut");
    afficherLigne(102);

    for (i = 0; i < nbMatchs; i++) {
        if (matchs[i].statut == statut) {
            char score[20];
            formaterScore(&matchs[i], score, sizeof(score));
            printf("%-5d %-18s %-20s %-12s %-22s %-8s %-10s\n",
                   matchs[i].id,
                   nomEquipeParId(equipes, nbEquipes, matchs[i].idEquipe),
                   matchs[i].adversaire,
                   matchs[i].date,
                   matchs[i].lieu,
                   score,
                   texteStatutMatch(matchs[i].statut));
            total++;
        }
    }

    if (total == 0) {
        printf("Aucun match avec ce statut.\n");
    } else {
        printf("Total : %d match(s).\n", total);
    }
}

/* Affiche l'historique trie de tous les matchs d'une equipe. */
void afficherHistoriqueEquipe(const Match matchs[], int nbMatchs,
                              const Equipe equipes[], int nbEquipes,
                              int idEquipe)
{
    int indices[MAX_MATCHS];
    int nombre = 0;
    int indiceEquipe = indiceEquipeParId(equipes, nbEquipes, idEquipe);
    int i;
    int j;

    if (indiceEquipe == -1) {
        printf("Equipe introuvable (ID %d).\n", idEquipe);
        return;
    }

    printf("\n--- Historique des matchs de l'equipe %s ---\n",
           equipes[indiceEquipe].nom);

    for (i = 0; i < nbMatchs; i++) {
        if (matchs[i].idEquipe == idEquipe) {
            indices[nombre] = i;
            nombre++;
        }
    }

    if (nombre == 0) {
        printf("Aucun match enregistre pour cette equipe.\n");
        return;
    }

    /* Tri par date puis par identifiant. */
    for (i = 0; i < nombre - 1; i++) {
        for (j = 0; j < nombre - 1 - i; j++) {
            if (cleMatch(&matchs[indices[j]]) >
                cleMatch(&matchs[indices[j + 1]])) {
                int temporaire = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = temporaire;
            }
        }
    }

    printf("%-5s %-12s %-20s %-22s %-8s %-10s\n",
           "ID", "Date", "Adversaire", "Lieu", "Score", "Statut");
    afficherLigne(87);

    for (i = 0; i < nombre; i++) {
        char score[20];
        formaterScore(&matchs[indices[i]], score, sizeof(score));
        printf("%-5d %-12s %-20s %-22s %-8s %-10s\n",
               matchs[indices[i]].id,
               matchs[indices[i]].date,
               matchs[indices[i]].adversaire,
               matchs[indices[i]].lieu,
               score,
               texteStatutMatch(matchs[indices[i]].statut));
    }

    printf("Total : %d match(s).\n", nombre);
}
