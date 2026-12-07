#ifndef UTILS_H
#define UTILS_H

/*
 * Tailles communes utilisees dans les differentes structures.
 * Elles permettent de garder des chaines de caracteres de taille fixe.
 */
#define TAILLE_NOM 50
#define TAILLE_TEXTE 100
#define TAILLE_DATE 11
#define TAILLE_HEURE 6

/* Saisie et validation */
void viderBuffer(void);
void lireChaine(const char *invite, char *destination, int taille);
int lireEntier(const char *invite, int minimum, int maximum);
int lireOuiNon(const char *invite);
void lireDateValide(const char *invite, char *destination);
void lireHeureValide(const char *invite, char *destination);

/* Verification de format */
int dateValide(const char *date);
int heureValide(const char *heure);

/* Conversion pour le tri et l'affichage */
long dateEnNombre(const char *date);
int heureEnNombre(const char *heure);

/* Comparaison sans tenir compte des majuscules/minuscules */
int chainesEgalesIgnoreCasse(const char *a, const char *b);

/* Presentation */
void afficherLigne(int longueur);
void afficherSousTitre(const char *titre);

#endif
