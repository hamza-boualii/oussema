#include <stdio.h>
#include <string.h>

#include "joueur.h"

/* Retourne le plus grand identifiant existant + 1. */
int prochainIdJoueur(const Joueur joueurs[], int nbJoueurs)
{
    int i;
    int maximum = 0;

    for (i = 0; i < nbJoueurs; i++) {
        if (joueurs[i].id > maximum) {
            maximum = joueurs[i].id;
        }
    }

    return maximum + 1;
}

/* Retourne l'indice du joueur ou -1 s'il n'existe pas. */
int indiceJoueurParId(const Joueur joueurs[], int nbJoueurs, int id)
{
    int i;

    for (i = 0; i < nbJoueurs; i++) {
        if (joueurs[i].id == id) {
            return i;
        }
    }

    return -1;
}

/* Compte les joueurs d'une equipe. */
int compterJoueursEquipe(const Joueur joueurs[], int nbJoueurs, int idEquipe)
{
    int i;
    int total = 0;

    for (i = 0; i < nbJoueurs; i++) {
        if (joueurs[i].idEquipe == idEquipe) {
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

/* Verifie si un numero de maillot est deja pris dans une equipe. */
static int numeroMaillotUtilise(const Joueur joueurs[], int nbJoueurs,
                                int idEquipe, int numero, int idJoueurIgnore)
{
    int i;

    for (i = 0; i < nbJoueurs; i++) {
        if (joueurs[i].idEquipe == idEquipe &&
            joueurs[i].numeroMaillot == numero &&
            joueurs[i].id != idJoueurIgnore) {
            return 1;
        }
    }

    return 0;
}

/* Demande un numero de maillot libre dans l'equipe. */
static int lireNumeroMaillot(const Joueur joueurs[], int nbJoueurs,
                             int idEquipe, int idJoueurIgnore)
{
    int numero;

    while (1) {
        numero = lireEntier("Numero de maillot (1-99) : ", 1, 99);
        if (!numeroMaillotUtilise(joueurs, nbJoueurs, idEquipe, numero,
                                  idJoueurIgnore)) {
            return numero;
        }
        printf("Ce numero est deja utilise dans cette equipe.\n");
    }
}

/* Fait choisir un poste parmi les quatre postes proposes. */
static void saisirPoste(char *destination)
{
    static const char *postes[4] = {
        "Gardien", "Defenseur", "Milieu", "Attaquant"
    };
    int choix;

    printf("Poste :\n");
    printf("  1. Gardien\n");
    printf("  2. Defenseur\n");
    printf("  3. Milieu\n");
    printf("  4. Attaquant\n");

    choix = lireEntier("Votre choix : ", 1, 4);
    strcpy(destination, postes[choix - 1]);
}

/* Demande un ID d'equipe jusqu'a ce qu'il corresponde a une equipe existante. */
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

/* Ajoute un joueur a une equipe existante. */
void ajouterJoueur(Joueur joueurs[], int *nbJoueurs,
                   const Equipe equipes[], int nbEquipes)
{
    Joueur nouveau;
    int idEquipe;

    if (*nbJoueurs >= MAX_JOUEURS) {
        printf("Impossible d'ajouter un joueur : capacite maximale (%d) atteinte.\n",
               MAX_JOUEURS);
        return;
    }

    if (nbEquipes == 0) {
        printf("Aucune equipe enregistree. Ajoutez d'abord une equipe.\n");
        return;
    }

    printf("\n--- Ajout d'un joueur ---\n");

    idEquipe = lireIdEquipeExistante(equipes, nbEquipes,
                                     "ID de l'equipe du joueur : ");

    if (compterJoueursEquipe(joueurs, *nbJoueurs, idEquipe) >=
        MAX_JOUEURS_PAR_EQUIPE) {
        printf("Impossible : cette equipe a atteint sa capacite maximale (%d joueurs).\n",
               MAX_JOUEURS_PAR_EQUIPE);
        return;
    }

    nouveau.id = prochainIdJoueur(joueurs, *nbJoueurs);
    nouveau.idEquipe = idEquipe;

    lireChaine("Nom : ", nouveau.nom, TAILLE_NOM);
    lireChaine("Prenom : ", nouveau.prenom, TAILLE_NOM);
    lireDateValide("Date de naissance (JJ/MM/AAAA) : ",
                   nouveau.dateNaissance);
    lireChaine("Nationalite : ", nouveau.nationalite, TAILLE_NOM);
    saisirPoste(nouveau.poste);
    nouveau.numeroMaillot = lireNumeroMaillot(joueurs, *nbJoueurs,
                                               idEquipe, 0);

    joueurs[*nbJoueurs] = nouveau;
    (*nbJoueurs)++;

    printf("Joueur ajoute avec succes (ID %d) a l'equipe %s.\n",
           nouveau.id, nomEquipeParId(equipes, nbEquipes, idEquipe));
}

/*
 * Modifie les informations d'un joueur.
 * L'equipe n'est pas modifiee ici : il faut utiliser le transfert.
 */
void modifierJoueur(Joueur joueurs[], int nbJoueurs,
                    const Equipe equipes[], int nbEquipes)
{
    int id;
    int indice;

    if (nbJoueurs == 0) {
        printf("Aucun joueur enregistre.\n");
        return;
    }

    id = lireEntier("ID du joueur a modifier : ", 1, 999999);
    indice = indiceJoueurParId(joueurs, nbJoueurs, id);

    if (indice == -1) {
        printf("Joueur introuvable (ID %d).\n", id);
        return;
    }

    printf("\n--- Modification du joueur %s %s ---\n",
           joueurs[indice].prenom, joueurs[indice].nom);
    printf("Equipe actuelle : %s\n",
           nomEquipeParId(equipes, nbEquipes, joueurs[indice].idEquipe));
    printf("Pour changer d'equipe, utilisez la fonction de transfert.\n");

    lireChaine("Nouveau nom : ", joueurs[indice].nom, TAILLE_NOM);
    lireChaine("Nouveau prenom : ", joueurs[indice].prenom, TAILLE_NOM);
    lireDateValide("Nouvelle date de naissance (JJ/MM/AAAA) : ",
                   joueurs[indice].dateNaissance);
    lireChaine("Nouvelle nationalite : ",
               joueurs[indice].nationalite, TAILLE_NOM);
    saisirPoste(joueurs[indice].poste);
    joueurs[indice].numeroMaillot =
        lireNumeroMaillot(joueurs, nbJoueurs, joueurs[indice].idEquipe,
                          joueurs[indice].id);

    printf("Joueur modifie avec succes.\n");
}

/* Supprime un joueur du tableau. */
int supprimerJoueur(Joueur joueurs[], int *nbJoueurs, int id)
{
    int indice;
    int i;

    indice = indiceJoueurParId(joueurs, *nbJoueurs, id);

    if (indice == -1) {
        return 0;
    }

    for (i = indice; i < *nbJoueurs - 1; i++) {
        joueurs[i] = joueurs[i + 1];
    }

    (*nbJoueurs)--;
    return 1;
}

/*
 * Transfere un joueur vers une autre equipe du meme club.
 * La capacite de l'equipe d'accueil et l'unicite du maillot sont verifiees.
 */
void transfererJoueur(Joueur joueurs[], int nbJoueurs,
                      const Equipe equipes[], int nbEquipes)
{
    int idJoueur;
    int indiceJoueur;
    int idOrigine;
    int idDestination;
    int indiceOrigine;
    int indiceDestination;
    int nouveauNumero;

    if (nbJoueurs == 0) {
        printf("Aucun joueur enregistre.\n");
        return;
    }

    if (nbEquipes < 2) {
        printf("Il faut au moins deux equipes pour effectuer un transfert.\n");
        return;
    }

    idJoueur = lireEntier("ID du joueur a transferer : ", 1, 999999);
    indiceJoueur = indiceJoueurParId(joueurs, nbJoueurs, idJoueur);

    if (indiceJoueur == -1) {
        printf("Joueur introuvable (ID %d).\n", idJoueur);
        return;
    }

    idOrigine = joueurs[indiceJoueur].idEquipe;
    indiceOrigine = indiceEquipeParId(equipes, nbEquipes, idOrigine);

    if (indiceOrigine == -1) {
        printf("L'equipe d'origine est introuvable. Transfert impossible.\n");
        return;
    }

    printf("Joueur : %s %s\n",
           joueurs[indiceJoueur].prenom, joueurs[indiceJoueur].nom);
    printf("Equipe actuelle : %s (club ID %d)\n",
           equipes[indiceOrigine].nom, equipes[indiceOrigine].idClub);

    idDestination = lireIdEquipeExistante(equipes, nbEquipes,
                                          "ID de l'equipe de destination : ");
    indiceDestination = indiceEquipeParId(equipes, nbEquipes, idDestination);

    if (idDestination == idOrigine) {
        printf("Le joueur appartient deja a cette equipe.\n");
        return;
    }

    if (equipes[indiceDestination].idClub != equipes[indiceOrigine].idClub) {
        printf("Transfert refuse : les deux equipes doivent appartenir au meme club.\n");
        return;
    }

    if (compterJoueursEquipe(joueurs, nbJoueurs, idDestination) >=
        MAX_JOUEURS_PAR_EQUIPE) {
        printf("Transfert refuse : l'equipe de destination est pleine (%d joueurs).\n",
               MAX_JOUEURS_PAR_EQUIPE);
        return;
    }

    nouveauNumero = joueurs[indiceJoueur].numeroMaillot;

    if (numeroMaillotUtilise(joueurs, nbJoueurs, idDestination,
                             nouveauNumero, joueurs[indiceJoueur].id)) {
        printf("Le numero %d est deja porte dans l'equipe de destination.\n",
               nouveauNumero);
        nouveauNumero = lireNumeroMaillot(joueurs, nbJoueurs, idDestination,
                                          joueurs[indiceJoueur].id);
    }

    joueurs[indiceJoueur].idEquipe = idDestination;
    joueurs[indiceJoueur].numeroMaillot = nouveauNumero;

    printf("Transfert effectue avec succes vers l'equipe %s (numero %d).\n",
           equipes[indiceDestination].nom, nouveauNumero);
}

/* Supprime tous les joueurs d'une equipe (utilise lors de sa suppression). */
void supprimerJoueursEquipe(Joueur joueurs[], int *nbJoueurs, int idEquipe)
{
    int i = 0;

    while (i < *nbJoueurs) {
        if (joueurs[i].idEquipe == idEquipe) {
            int j;
            for (j = i; j < *nbJoueurs - 1; j++) {
                joueurs[j] = joueurs[j + 1];
            }
            (*nbJoueurs)--;
        } else {
            i++;
        }
    }
}

/* Affichage detaille d'un joueur. */
void afficherJoueur(const Joueur *joueur,
                    const Equipe equipes[], int nbEquipes)
{
    printf("\n--- Fiche du joueur ---\n");
    printf("ID               : %d\n", joueur->id);
    printf("Nom              : %s\n", joueur->nom);
    printf("Prenom           : %s\n", joueur->prenom);
    printf("Date naissance   : %s\n", joueur->dateNaissance);
    printf("Nationalite      : %s\n", joueur->nationalite);
    printf("Poste            : %s\n", joueur->poste);
    printf("Numero maillot   : %d\n", joueur->numeroMaillot);
    printf("Equipe           : %s (ID %d)\n",
           nomEquipeParId(equipes, nbEquipes, joueur->idEquipe),
           joueur->idEquipe);
}

/* Affiche tous les joueurs dans un tableau recapitulatif. */
void afficherTousJoueurs(const Joueur joueurs[], int nbJoueurs,
                         const Equipe equipes[], int nbEquipes)
{
    int i;

    afficherSousTitre("LISTE DES JOUEURS");

    if (nbJoueurs == 0) {
        printf("Aucun joueur enregistre.\n");
        return;
    }

    printf("%-5s %-16s %-16s %-12s %-4s %-18s\n",
           "ID", "Nom", "Prenom", "Poste", "No", "Equipe");
    afficherLigne(80);

    for (i = 0; i < nbJoueurs; i++) {
        printf("%-5d %-16s %-16s %-12s %-4d %-18s\n",
               joueurs[i].id,
               joueurs[i].nom,
               joueurs[i].prenom,
               joueurs[i].poste,
               joueurs[i].numeroMaillot,
               nomEquipeParId(equipes, nbEquipes, joueurs[i].idEquipe));
    }
}

/* Affiche les joueurs d'une equipe donnee. */
void afficherJoueursEquipe(const Joueur joueurs[], int nbJoueurs,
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

    printf("\n--- Joueurs de l'equipe %s ---\n", equipes[indiceEquipe].nom);
    printf("%-5s %-16s %-16s %-12s %-4s\n",
           "ID", "Nom", "Prenom", "Poste", "No");
    afficherLigne(65);

    for (i = 0; i < nbJoueurs; i++) {
        if (joueurs[i].idEquipe == idEquipe) {
            printf("%-5d %-16s %-16s %-12s %-4d\n",
                   joueurs[i].id,
                   joueurs[i].nom,
                   joueurs[i].prenom,
                   joueurs[i].poste,
                   joueurs[i].numeroMaillot);
            total++;
        }
    }

    if (total == 0) {
        printf("Aucun joueur dans cette equipe.\n");
    } else {
        printf("Total : %d joueur(s) sur %d places.\n",
               total, MAX_JOUEURS_PAR_EQUIPE);
    }
}

/* Affiche les joueurs qui occupent un poste choisi par l'utilisateur. */
void afficherJoueursParPoste(const Joueur joueurs[], int nbJoueurs,
                             const Equipe equipes[], int nbEquipes)
{
    char poste[TAILLE_NOM];
    int i;
    int total = 0;

    if (nbJoueurs == 0) {
        printf("Aucun joueur enregistre.\n");
        return;
    }

    saisirPoste(poste);

    printf("\n--- Joueurs au poste de %s ---\n", poste);
    printf("%-5s %-16s %-16s %-18s %-4s\n",
           "ID", "Nom", "Prenom", "Equipe", "No");
    afficherLigne(70);

    for (i = 0; i < nbJoueurs; i++) {
        if (strcmp(joueurs[i].poste, poste) == 0) {
            printf("%-5d %-16s %-16s %-18s %-4d\n",
                   joueurs[i].id,
                   joueurs[i].nom,
                   joueurs[i].prenom,
                   nomEquipeParId(equipes, nbEquipes, joueurs[i].idEquipe),
                   joueurs[i].numeroMaillot);
            total++;
        }
    }

    if (total == 0) {
        printf("Aucun joueur a ce poste.\n");
    } else {
        printf("Total : %d joueur(s).\n", total);
    }
}
