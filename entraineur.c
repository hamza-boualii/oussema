#include <stdio.h>

#include "entraineur.h"

/* Retourne le plus grand identifiant existant + 1. */
int prochainIdEntraineur(const Entraineur entraineurs[], int nbEntraineurs)
{
    int i;
    int maximum = 0;

    for (i = 0; i < nbEntraineurs; i++) {
        if (entraineurs[i].id > maximum) {
            maximum = entraineurs[i].id;
        }
    }

    return maximum + 1;
}

/* Retourne l'indice de l'entraineur ou -1 s'il n'existe pas. */
int indiceEntraineurParId(const Entraineur entraineurs[], int nbEntraineurs,
                          int id)
{
    int i;

    for (i = 0; i < nbEntraineurs; i++) {
        if (entraineurs[i].id == id) {
            return i;
        }
    }

    return -1;
}

/* Retourne l'indice de l'equipe dirigee par un entraineur, ou -1. */
static int equipeDirigeePar(const Equipe equipes[], int nbEquipes,
                            int idEntraineur)
{
    int i;

    for (i = 0; i < nbEquipes; i++) {
        if (equipes[i].idEntraineur == idEntraineur) {
            return i;
        }
    }

    return -1;
}

/* Ajoute un entraineur (sans affectation immediate a une equipe). */
void ajouterEntraineur(Entraineur entraineurs[], int *nbEntraineurs)
{
    Entraineur nouveau;

    if (*nbEntraineurs >= MAX_ENTRAINEURS) {
        printf("Impossible d'ajouter un entraineur : capacite maximale (%d) atteinte.\n",
               MAX_ENTRAINEURS);
        return;
    }

    printf("\n--- Ajout d'un entraineur ---\n");

    nouveau.id = prochainIdEntraineur(entraineurs, *nbEntraineurs);
    lireChaine("Nom : ", nouveau.nom, TAILLE_NOM);
    lireChaine("Prenom : ", nouveau.prenom, TAILLE_NOM);
    nouveau.age = lireEntier("Age (entre 18 et 90) : ", 18, 90);
    nouveau.anneesExperience = lireEntier(
        "Annees d'experience (entre 0 et 60) : ", 0, 60);
    lireChaine("Specialite : ", nouveau.specialite, TAILLE_NOM);

    entraineurs[*nbEntraineurs] = nouveau;
    (*nbEntraineurs)++;

    printf("Entraineur ajoute avec succes (ID %d).\n", nouveau.id);
}

/* Modifie les informations d'un entraineur existant. */
void modifierEntraineur(Entraineur entraineurs[], int nbEntraineurs)
{
    int id;
    int indice;

    if (nbEntraineurs == 0) {
        printf("Aucun entraineur enregistre.\n");
        return;
    }

    id = lireEntier("ID de l'entraineur a modifier : ", 1, 999999);
    indice = indiceEntraineurParId(entraineurs, nbEntraineurs, id);

    if (indice == -1) {
        printf("Entraineur introuvable (ID %d).\n", id);
        return;
    }

    printf("\n--- Modification de l'entraineur %s %s ---\n",
           entraineurs[indice].prenom, entraineurs[indice].nom);

    lireChaine("Nouveau nom : ", entraineurs[indice].nom, TAILLE_NOM);
    lireChaine("Nouveau prenom : ", entraineurs[indice].prenom, TAILLE_NOM);
    entraineurs[indice].age = lireEntier(
        "Nouvel age (entre 18 et 90) : ", 18, 90);
    entraineurs[indice].anneesExperience = lireEntier(
        "Nouvelles annees d'experience (entre 0 et 60) : ", 0, 60);
    lireChaine("Nouvelle specialite : ",
               entraineurs[indice].specialite, TAILLE_NOM);

    printf("Entraineur modifie avec succes.\n");
}

/*
 * Supprime un entraineur.
 * S'il dirigeait une equipe, l'equipe est d'abord liberee pour eviter
 * une reference invalide.
 */
int supprimerEntraineur(Entraineur entraineurs[], int *nbEntraineurs,
                        Equipe equipes[], int nbEquipes, int id)
{
    int indice;
    int i;
    int j;

    indice = indiceEntraineurParId(entraineurs, *nbEntraineurs, id);

    if (indice == -1) {
        return 0;
    }

    for (i = 0; i < nbEquipes; i++) {
        if (equipes[i].idEntraineur == id) {
            equipes[i].idEntraineur = 0;
            printf("L'equipe %s a ete liberee de cet entraineur.\n",
                   equipes[i].nom);
        }
    }

    for (j = indice; j < *nbEntraineurs - 1; j++) {
        entraineurs[j] = entraineurs[j + 1];
    }

    (*nbEntraineurs)--;
    return 1;
}

/* Affecte un entraineur libre a une equipe qui n'a pas encore d'entraineur. */
void affecterEntraineur(Equipe equipes[], int nbEquipes,
                        const Entraineur entraineurs[], int nbEntraineurs)
{
    int idEquipe;
    int indiceEquipe;
    int idEntraineur;
    int indiceEntraineur;
    int equipeOccupee;

    if (nbEquipes == 0 || nbEntraineurs == 0) {
        printf("Il faut au moins une equipe et un entraineur.\n");
        return;
    }

    while (1) {
        idEquipe = lireEntier("ID de l'equipe : ", 1, 999999);
        indiceEquipe = indiceEquipeParId(equipes, nbEquipes, idEquipe);
        if (indiceEquipe != -1) {
            break;
        }
        printf("Equipe introuvable. Veuillez reessayer.\n");
    }

    if (equipes[indiceEquipe].idEntraineur != 0) {
        printf("Cette equipe possede deja un entraineur (ID %d).\n",
               equipes[indiceEquipe].idEntraineur);
        printf("Utilisez 'Changer l'entraineur d'une equipe'.\n");
        return;
    }

    while (1) {
        idEntraineur = lireEntier("ID de l'entraineur a affecter : ", 1, 999999);
        indiceEntraineur = indiceEntraineurParId(entraineurs, nbEntraineurs,
                                                 idEntraineur);
        if (indiceEntraineur != -1) {
            break;
        }
        printf("Entraineur introuvable. Veuillez reessayer.\n");
    }

    equipeOccupee = equipeDirigeePar(equipes, nbEquipes, idEntraineur);

    if (equipeOccupee != -1) {
        printf("Affectation refusee : cet entraineur dirige deja l'equipe %s.\n",
               equipes[equipeOccupee].nom);
        return;
    }

    equipes[indiceEquipe].idEntraineur = idEntraineur;
    printf("Entraineur %s %s affecte a l'equipe %s.\n",
           entraineurs[indiceEntraineur].prenom,
           entraineurs[indiceEntraineur].nom,
           equipes[indiceEquipe].nom);
}

/* Remplace l'entraineur d'une equipe deja dirigee. */
void changerEntraineur(Equipe equipes[], int nbEquipes,
                       const Entraineur entraineurs[], int nbEntraineurs)
{
    int idEquipe;
    int indiceEquipe;
    int idActuel;
    int indiceActuel;
    int idNouveau;
    int indiceNouveau;
    int equipeOccupee;

    if (nbEquipes == 0 || nbEntraineurs == 0) {
        printf("Il faut au moins une equipe et un entraineur.\n");
        return;
    }

    while (1) {
        idEquipe = lireEntier("ID de l'equipe : ", 1, 999999);
        indiceEquipe = indiceEquipeParId(equipes, nbEquipes, idEquipe);
        if (indiceEquipe != -1) {
            break;
        }
        printf("Equipe introuvable. Veuillez reessayer.\n");
    }

    idActuel = equipes[indiceEquipe].idEntraineur;

    if (idActuel == 0) {
        printf("Cette equipe n'a pas encore d'entraineur.\n");
        printf("Utilisez 'Affecter un entraineur a une equipe'.\n");
        return;
    }

    indiceActuel = indiceEntraineurParId(entraineurs, nbEntraineurs, idActuel);

    if (indiceActuel != -1) {
        printf("Entraineur actuel : %s %s (ID %d).\n",
               entraineurs[indiceActuel].prenom,
               entraineurs[indiceActuel].nom,
               idActuel);
    } else {
        printf("Entraineur actuel introuvable (ID %d).\n", idActuel);
    }

    while (1) {
        idNouveau = lireEntier("ID du nouvel entraineur : ", 1, 999999);
        indiceNouveau = indiceEntraineurParId(entraineurs, nbEntraineurs,
                                              idNouveau);
        if (indiceNouveau != -1) {
            break;
        }
        printf("Entraineur introuvable. Veuillez reessayer.\n");
    }

    if (idNouveau == idActuel) {
        printf("Cet entraineur dirige deja l'equipe. Aucun changement.\n");
        return;
    }

    equipeOccupee = equipeDirigeePar(equipes, nbEquipes, idNouveau);

    if (equipeOccupee != -1) {
        printf("Changement refuse : cet entraineur dirige deja l'equipe %s.\n",
               equipes[equipeOccupee].nom);
        return;
    }

    equipes[indiceEquipe].idEntraineur = idNouveau;
    printf("L'equipe %s est maintenant dirigee par %s %s.\n",
           equipes[indiceEquipe].nom,
           entraineurs[indiceNouveau].prenom,
           entraineurs[indiceNouveau].nom);
}

/* Affichage detaille d'un entraineur. */
void afficherEntraineur(const Entraineur *entraineur)
{
    printf("\n--- Informations de l'entraineur ---\n");
    printf("ID               : %d\n", entraineur->id);
    printf("Nom              : %s\n", entraineur->nom);
    printf("Prenom           : %s\n", entraineur->prenom);
    printf("Age              : %d ans\n", entraineur->age);
    printf("Experience       : %d annee(s)\n", entraineur->anneesExperience);
    printf("Specialite       : %s\n", entraineur->specialite);
}

/* Affiche tous les entraineurs et l'equipe qu'ils dirigent. */
void afficherTousEntraineurs(const Entraineur entraineurs[], int nbEntraineurs,
                             const Equipe equipes[], int nbEquipes)
{
    int i;

    afficherSousTitre("LISTE DES ENTRAINEURS");

    if (nbEntraineurs == 0) {
        printf("Aucun entraineur enregistre.\n");
        return;
    }

    printf("%-5s %-16s %-16s %-5s %-6s %-15s %-18s\n",
           "ID", "Nom", "Prenom", "Age", "Exp.", "Specialite", "Equipe");
    afficherLigne(95);

    for (i = 0; i < nbEntraineurs; i++) {
        int indiceEquipe = equipeDirigeePar(equipes, nbEquipes,
                                            entraineurs[i].id);
        printf("%-5d %-16s %-16s %-5d %-6d %-15s %-18s\n",
               entraineurs[i].id,
               entraineurs[i].nom,
               entraineurs[i].prenom,
               entraineurs[i].age,
               entraineurs[i].anneesExperience,
               entraineurs[i].specialite,
               indiceEquipe == -1 ? "Aucune" : equipes[indiceEquipe].nom);
    }
}

/* Affiche l'equipe dirigee par un entraineur choisi. */
void afficherEquipeDirigee(const Entraineur entraineurs[], int nbEntraineurs,
                           const Equipe equipes[], int nbEquipes)
{
    int id;
    int indice;
    int indiceEquipe;

    if (nbEntraineurs == 0) {
        printf("Aucun entraineur enregistre.\n");
        return;
    }

    id = lireEntier("ID de l'entraineur : ", 1, 999999);
    indice = indiceEntraineurParId(entraineurs, nbEntraineurs, id);

    if (indice == -1) {
        printf("Entraineur introuvable (ID %d).\n", id);
        return;
    }

    indiceEquipe = equipeDirigeePar(equipes, nbEquipes, id);

    if (indiceEquipe == -1) {
        printf("L'entraineur %s %s ne dirige actuellement aucune equipe.\n",
               entraineurs[indice].prenom, entraineurs[indice].nom);
        return;
    }

    printf("\nEntraineur : %s %s\n",
           entraineurs[indice].prenom, entraineurs[indice].nom);
    afficherEquipe(&equipes[indiceEquipe]);
}

/* Affiche l'entraineur d'une equipe donnee. */
void afficherEntraineurEquipe(const Entraineur entraineurs[], int nbEntraineurs,
                              const Equipe equipes[], int nbEquipes,
                              int idEquipe)
{
    int indiceEquipe = indiceEquipeParId(equipes, nbEquipes, idEquipe);
    int indiceEntraineur;

    if (indiceEquipe == -1) {
        printf("Equipe introuvable (ID %d).\n", idEquipe);
        return;
    }

    printf("\n--- Entraineur de l'equipe %s ---\n",
           equipes[indiceEquipe].nom);

    if (equipes[indiceEquipe].idEntraineur == 0) {
        printf("Aucun entraineur n'est affecte a cette equipe.\n");
        return;
    }

    indiceEntraineur = indiceEntraineurParId(
        entraineurs, nbEntraineurs, equipes[indiceEquipe].idEntraineur);

    if (indiceEntraineur == -1) {
        printf("Entraineur introuvable (ID %d).\n",
               equipes[indiceEquipe].idEntraineur);
        return;
    }

    afficherEntraineur(&entraineurs[indiceEntraineur]);
}
