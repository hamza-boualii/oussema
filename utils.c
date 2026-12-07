#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "utils.h"

/* Vide les caracteres restants d'une ligne si elle etait trop longue. */
void viderBuffer(void)
{
    int caractere;

    while ((caractere = getchar()) != '\n' && caractere != EOF) {
        /* lecture volontairement vide */
    }
}

/* Enleve les espaces et tabulations au debut et a la fin d'un texte. */
static void supprimerEspacesExtremites(char *texte)
{
    char *debut = texte;
    size_t longueur;

    while (*debut == ' ' || *debut == '\t') {
        debut++;
    }

    if (debut != texte) {
        memmove(texte, debut, strlen(debut) + 1);
    }

    longueur = strlen(texte);
    while (longueur > 0 &&
           (texte[longueur - 1] == ' ' || texte[longueur - 1] == '\t')) {
        texte[longueur - 1] = '\0';
        longueur--;
    }
}

/*
 * Lit une chaine de caracteres avec fgets.
 * La saisie est refusee si elle est vide ou plus grande que le tableau.
 */
void lireChaine(const char *invite, char *destination, int taille)
{
    char buffer[256];

    while (1) {
        size_t longueur;
        int tropLongue;

        printf("%s", invite);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("\nFin de la saisie. Fermeture du programme.\n");
            exit(0);
        }

        longueur = strlen(buffer);
        tropLongue = (longueur == sizeof(buffer) - 1 &&
                      buffer[longueur - 1] != '\n');

        if (tropLongue) {
            viderBuffer();
            printf("Saisie trop longue. Maximum %d caracteres.\n", taille - 1);
            continue;
        }

        if (longueur > 0 && buffer[longueur - 1] == '\n') {
            buffer[longueur - 1] = '\0';
        }

        supprimerEspacesExtremites(buffer);
        longueur = strlen(buffer);

        if (longueur == 0) {
            printf("Ce champ ne peut pas etre vide.\n");
            continue;
        }

        if ((int)longueur >= taille) {
            printf("Saisie trop longue. Maximum %d caracteres.\n", taille - 1);
            continue;
        }

        strcpy(destination, buffer);
        return;
    }
}

/* Lit un entier et verifie qu'il est bien dans l'intervalle demande. */
int lireEntier(const char *invite, int minimum, int maximum)
{
    char texte[64];
    char *fin;
    long valeur;

    while (1) {
        lireChaine(invite, texte, sizeof(texte));

        valeur = strtol(texte, &fin, 10);

        if (fin == texte || *fin != '\0') {
            printf("Entree invalide : veuillez saisir un nombre entier.\n");
            continue;
        }

        if (valeur < minimum || valeur > maximum) {
            printf("Valeur hors limites. Entrez un nombre entre %d et %d.\n",
                   minimum, maximum);
            continue;
        }

        return (int)valeur;
    }
}

/* Retourne 1 pour oui et 0 pour non. */
int lireOuiNon(const char *invite)
{
    char reponse[16];

    while (1) {
        lireChaine(invite, reponse, sizeof(reponse));

        if (chainesEgalesIgnoreCasse(reponse, "o") ||
            chainesEgalesIgnoreCasse(reponse, "oui")) {
            return 1;
        }

        if (chainesEgalesIgnoreCasse(reponse, "n") ||
            chainesEgalesIgnoreCasse(reponse, "non")) {
            return 0;
        }

        printf("Repondez par O (oui) ou N (non).\n");
    }
}

/* Verifie le format JJ/MM/AAAA et la validite de la date. */
int dateValide(const char *date)
{
    static const int joursParMois[12] = {
        31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
    };
    int jour;
    int mois;
    int annee;
    int maximumJour;
    char caractereEnPlus;

    if (strlen(date) != 10) {
        return 0;
    }

    if (sscanf(date, "%d/%d/%d%c", &jour, &mois, &annee,
               &caractereEnPlus) != 3) {
        return 0;
    }

    if (annee < 1900 || annee > 2100) {
        return 0;
    }

    if (mois < 1 || mois > 12) {
        return 0;
    }

    maximumJour = joursParMois[mois - 1];

    if (mois == 2 &&
        ((annee % 4 == 0 && annee % 100 != 0) || annee % 400 == 0)) {
        maximumJour = 29;
    }

    return jour >= 1 && jour <= maximumJour;
}

/* Verifie le format HH:MM et la validite de l'heure. */
int heureValide(const char *heure)
{
    int heures;
    int minutes;
    char caractereEnPlus;

    if (strlen(heure) != 5) {
        return 0;
    }

    if (sscanf(heure, "%d:%d%c", &heures, &minutes, &caractereEnPlus) != 2) {
        return 0;
    }

    return heures >= 0 && heures <= 23 && minutes >= 0 && minutes <= 59;
}

/* Demande une date jusqu'a ce que le format soit correct. */
void lireDateValide(const char *invite, char *destination)
{
    while (1) {
        lireChaine(invite, destination, TAILLE_DATE);
        if (dateValide(destination)) {
            return;
        }
        printf("Date invalide. Utilisez le format JJ/MM/AAAA.\n");
    }
}

/* Demande une heure jusqu'a ce que le format soit correct. */
void lireHeureValide(const char *invite, char *destination)
{
    while (1) {
        lireChaine(invite, destination, TAILLE_HEURE);
        if (heureValide(destination)) {
            return;
        }
        printf("Heure invalide. Utilisez le format HH:MM (exemple 18:30).\n");
    }
}

/* Transforme JJ/MM/AAAA en AAAAMMJJ pour faciliter les tris. */
long dateEnNombre(const char *date)
{
    int jour;
    int mois;
    int annee;

    if (sscanf(date, "%d/%d/%d", &jour, &mois, &annee) != 3) {
        return 0;
    }

    return (long)annee * 10000L + (long)mois * 100L + (long)jour;
}

/* Transforme HH:MM en HHMM pour faciliter les tris. */
int heureEnNombre(const char *heure)
{
    int heures;
    int minutes;

    if (sscanf(heure, "%d:%d", &heures, &minutes) != 2) {
        return 0;
    }

    return heures * 100 + minutes;
}

/* Compare deux textes sans tenir compte des majuscules/minuscules. */
int chainesEgalesIgnoreCasse(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

/* Affiche une ligne de separation. */
void afficherLigne(int longueur)
{
    int i;

    for (i = 0; i < longueur; i++) {
        putchar('=');
    }
    putchar('\n');
}

/* Affiche un titre entoure de lignes. */
void afficherSousTitre(const char *titre)
{
    printf("\n");
    afficherLigne(70);
    printf("%s\n", titre);
    afficherLigne(70);
}
