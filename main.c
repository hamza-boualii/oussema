#include <stdio.h>
#include <string.h>

#include "club.h"
#include "equipe.h"
#include "joueur.h"
#include "entraineur.h"
#include "entrainement.h"
#include "match.h"
#include "titre.h"

/*
 * Application regroupe tous les tableaux et leurs compteurs.
 * Cela evite d'utiliser des variables globales.
 */
typedef struct {
    Club clubs[MAX_CLUBS];
    int nbClubs;

    Equipe equipes[MAX_EQUIPES];
    int nbEquipes;

    Joueur joueurs[MAX_JOUEURS];
    int nbJoueurs;

    Entraineur entraineurs[MAX_ENTRAINEURS];
    int nbEntraineurs;

    Entrainement entrainements[MAX_ENTRAINEMENTS];
    int nbEntrainements;

    Match matchs[MAX_MATCHS];
    int nbMatchs;

    Titre titres[MAX_TITRES];
    int nbTitres;
} Application;

/* Menus */
static void afficherMenuPrincipal(void);
static void menuClub(Application *app);
static void menuEquipe(Application *app);
static void menuJoueur(Application *app);
static void menuEntraineur(Application *app);
static void menuEntrainement(Application *app);
static void menuMatch(Application *app);
static void menuTitre(Application *app);
static void menuConsultation(Application *app);

/* Actions qui combinent plusieurs modules */
static void supprimerEquipeAvecDependances(Application *app);
static void afficherDetailsEquipe(Application *app);
static void afficherFicheCompleteEquipe(Application *app);
static void afficherFicheDetailleeJoueur(Application *app);
static void afficherEffectifClub(Application *app);
static void afficherJoueursEquipeMenu(Application *app);
static void afficherEntraineurEquipeMenu(Application *app);
static void afficherCalendrierEquipeMenu(Application *app);
static void afficherHistoriqueEquipeMenu(Application *app);
static void afficherTitresEquipeMenu(Application *app);
static void afficherPalmaresClubMenu(Application *app);

/* Suppressions avec confirmation */
static void supprimerJoueurMenu(Application *app);
static void supprimerEntraineurMenu(Application *app);
static void annulerEntrainementMenu(Application *app);
static void annulerMatchMenu(Application *app);
static void supprimerTitreMenu(Application *app);

static void initialiserDonnees(Application *app);

int main(void)
{
    Application app;
    int choix;

    initialiserDonnees(&app);

    printf("\nDonnees de demonstration chargees : %d club(s), %d equipe(s), "
           "%d joueur(s), %d entraineur(s), %d entrainement(s), "
           "%d match(s), %d titre(s).\n",
           app.nbClubs, app.nbEquipes, app.nbJoueurs, app.nbEntraineurs,
           app.nbEntrainements, app.nbMatchs, app.nbTitres);

    do {
        afficherMenuPrincipal();
        choix = lireEntier("Votre choix : ", 0, 8);

        switch (choix) {
            case 1:
                menuClub(&app);
                break;
            case 2:
                menuEquipe(&app);
                break;
            case 3:
                menuJoueur(&app);
                break;
            case 4:
                menuEntraineur(&app);
                break;
            case 5:
                menuEntrainement(&app);
                break;
            case 6:
                menuMatch(&app);
                break;
            case 7:
                menuTitre(&app);
                break;
            case 8:
                menuConsultation(&app);
                break;
            case 0:
                printf("\nFermeture du programme. Au revoir.\n");
                break;
            default:
                printf("Choix invalide.\n");
                break;
        }
    } while (choix != 0);

    return 0;
}

static void afficherMenuPrincipal(void)
{
    printf("\n");
    afficherLigne(64);
    printf("            GESTION D'UN CLUB DE FOOTBALL\n");
    afficherLigne(64);
    printf("1. Gestion du club\n");
    printf("2. Gestion des equipes\n");
    printf("3. Gestion des joueurs\n");
    printf("4. Gestion des entraineurs\n");
    printf("5. Gestion des entrainements\n");
    printf("6. Gestion des matchs\n");
    printf("7. Gestion des titres et trophees\n");
    printf("8. Consultation generale\n");
    printf("0. Quitter\n");
    afficherLigne(64);
}

/* ===================== MODULE 1 : CLUB ===================== */

static void menuClub(Application *app)
{
    int choix;

    do {
        afficherSousTitre("GESTION DU CLUB");
        printf("1. Ajouter un club\n");
        printf("2. Modifier les informations d'un club\n");
        printf("3. Afficher les informations d'un club\n");
        printf("4. Afficher les equipes d'un club\n");
        printf("5. Afficher tous les clubs\n");
        printf("0. Retour au menu principal\n");

        choix = lireEntier("Votre choix : ", 0, 5);

        switch (choix) {
            case 1:
                ajouterClub(app->clubs, &app->nbClubs);
                break;
            case 2:
                modifierClub(app->clubs, app->nbClubs);
                break;
            case 3:
                afficherInfosClub(app->clubs, app->nbClubs);
                break;
            case 4: {
                int id;
                if (app->nbClubs == 0) {
                    printf("Aucun club enregistre.\n");
                    break;
                }
                id = lireEntier("ID du club : ", 1, 999999);
                afficherEquipesDuClub(app->equipes, app->nbEquipes,
                                      app->clubs, app->nbClubs, id);
                break;
            }
            case 5:
                afficherTousClubs(app->clubs, app->nbClubs);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
                break;
        }
    } while (choix != 0);
}

/* ==================== MODULE 2 : EQUIPE ==================== */

static void menuEquipe(Application *app)
{
    int choix;

    do {
        afficherSousTitre("GESTION DES EQUIPES");
        printf("1. Ajouter une equipe\n");
        printf("2. Modifier une equipe\n");
        printf("3. Supprimer une equipe\n");
        printf("4. Afficher toutes les equipes\n");
        printf("5. Consulter les details d'une equipe\n");
        printf("6. Afficher les joueurs d'une equipe\n");
        printf("7. Afficher l'entraineur d'une equipe\n");
        printf("0. Retour au menu principal\n");

        choix = lireEntier("Votre choix : ", 0, 7);

        switch (choix) {
            case 1:
                ajouterEquipe(app->equipes, &app->nbEquipes,
                              app->clubs, app->nbClubs);
                break;
            case 2:
                modifierEquipe(app->equipes, app->nbEquipes,
                               app->clubs, app->nbClubs);
                break;
            case 3:
                supprimerEquipeAvecDependances(app);
                break;
            case 4:
                afficherToutesEquipes(app->equipes, app->nbEquipes,
                                      app->clubs, app->nbClubs);
                break;
            case 5:
                afficherDetailsEquipe(app);
                break;
            case 6:
                afficherJoueursEquipeMenu(app);
                break;
            case 7:
                afficherEntraineurEquipeMenu(app);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
                break;
        }
    } while (choix != 0);
}

/* ==================== MODULE 3 : JOUEUR ==================== */

static void menuJoueur(Application *app)
{
    int choix;

    do {
        afficherSousTitre("GESTION DES JOUEURS");
        printf("1. Ajouter un joueur a une equipe\n");
        printf("2. Modifier les informations d'un joueur\n");
        printf("3. Supprimer un joueur\n");
        printf("4. Transferer un joueur vers une autre equipe\n");
        printf("5. Afficher tous les joueurs\n");
        printf("6. Consulter la fiche detaillee d'un joueur\n");
        printf("7. Afficher les joueurs selon leur poste\n");
        printf("0. Retour au menu principal\n");

        choix = lireEntier("Votre choix : ", 0, 7);

        switch (choix) {
            case 1:
                ajouterJoueur(app->joueurs, &app->nbJoueurs,
                              app->equipes, app->nbEquipes);
                break;
            case 2:
                modifierJoueur(app->joueurs, app->nbJoueurs,
                               app->equipes, app->nbEquipes);
                break;
            case 3:
                supprimerJoueurMenu(app);
                break;
            case 4:
                transfererJoueur(app->joueurs, app->nbJoueurs,
                                 app->equipes, app->nbEquipes);
                break;
            case 5:
                afficherTousJoueurs(app->joueurs, app->nbJoueurs,
                                    app->equipes, app->nbEquipes);
                break;
            case 6:
                afficherFicheDetailleeJoueur(app);
                break;
            case 7:
                afficherJoueursParPoste(app->joueurs, app->nbJoueurs,
                                        app->equipes, app->nbEquipes);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
                break;
        }
    } while (choix != 0);
}

/* ================== MODULE 4 : ENTRAINEUR ================== */

static void menuEntraineur(Application *app)
{
    int choix;

    do {
        afficherSousTitre("GESTION DES ENTRAINEURS");
        printf("1. Ajouter un entraineur\n");
        printf("2. Modifier les informations d'un entraineur\n");
        printf("3. Supprimer un entraineur\n");
        printf("4. Affecter un entraineur a une equipe\n");
        printf("5. Changer l'entraineur d'une equipe\n");
        printf("6. Afficher tous les entraineurs\n");
        printf("7. Consulter l'equipe dirigee par un entraineur\n");
        printf("0. Retour au menu principal\n");

        choix = lireEntier("Votre choix : ", 0, 7);

        switch (choix) {
            case 1:
                ajouterEntraineur(app->entraineurs, &app->nbEntraineurs);
                break;
            case 2:
                modifierEntraineur(app->entraineurs, app->nbEntraineurs);
                break;
            case 3:
                supprimerEntraineurMenu(app);
                break;
            case 4:
                affecterEntraineur(app->equipes, app->nbEquipes,
                                   app->entraineurs, app->nbEntraineurs);
                break;
            case 5:
                changerEntraineur(app->equipes, app->nbEquipes,
                                  app->entraineurs, app->nbEntraineurs);
                break;
            case 6:
                afficherTousEntraineurs(app->entraineurs, app->nbEntraineurs,
                                        app->equipes, app->nbEquipes);
                break;
            case 7:
                afficherEquipeDirigee(app->entraineurs, app->nbEntraineurs,
                                      app->equipes, app->nbEquipes);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
                break;
        }
    } while (choix != 0);
}

/* ================= MODULE 5 : ENTRAINEMENT ================= */

static void menuEntrainement(Application *app)
{
    int choix;

    do {
        afficherSousTitre("GESTION DES ENTRAINEMENTS");
        printf("1. Planifier un entrainement\n");
        printf("2. Modifier une seance\n");
        printf("3. Annuler une seance\n");
        printf("4. Afficher tous les entrainements\n");
        printf("5. Consulter le calendrier d'une equipe\n");
        printf("6. Afficher les entrainements par type\n");
        printf("0. Retour au menu principal\n");

        choix = lireEntier("Votre choix : ", 0, 6);

        switch (choix) {
            case 1:
                planifierEntrainement(app->entrainements,
                                      &app->nbEntrainements,
                                      app->equipes, app->nbEquipes);
                break;
            case 2:
                modifierEntrainement(app->entrainements,
                                     app->nbEntrainements,
                                     app->equipes, app->nbEquipes);
                break;
            case 3:
                annulerEntrainementMenu(app);
                break;
            case 4:
                afficherTousEntrainements(app->entrainements,
                                          app->nbEntrainements,
                                          app->equipes, app->nbEquipes);
                break;
            case 5:
                afficherCalendrierEquipeMenu(app);
                break;
            case 6:
                afficherEntrainementsParType(app->entrainements,
                                             app->nbEntrainements,
                                             app->equipes, app->nbEquipes);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
                break;
        }
    } while (choix != 0);
}

/* ==================== MODULE 6 : MATCH ==================== */

static void menuMatch(Application *app)
{
    int choix;

    do {
        afficherSousTitre("GESTION DES MATCHS");
        printf("1. Programmer un match\n");
        printf("2. Modifier les informations d'un match\n");
        printf("3. Annuler un match\n");
        printf("4. Enregistrer le resultat d'un match\n");
        printf("5. Afficher les matchs programmes\n");
        printf("6. Consulter les matchs termines\n");
        printf("7. Afficher l'historique des matchs d'une equipe\n");
        printf("0. Retour au menu principal\n");

        choix = lireEntier("Votre choix : ", 0, 7);

        switch (choix) {
            case 1:
                programmerMatch(app->matchs, &app->nbMatchs,
                                app->equipes, app->nbEquipes);
                break;
            case 2:
                modifierMatch(app->matchs, app->nbMatchs,
                              app->equipes, app->nbEquipes);
                break;
            case 3:
                annulerMatchMenu(app);
                break;
            case 4:
                enregistrerResultat(app->matchs, app->nbMatchs,
                                    app->equipes, app->nbEquipes);
                break;
            case 5:
                afficherMatchsParStatut(app->matchs, app->nbMatchs,
                                        app->equipes, app->nbEquipes,
                                        MATCH_PROGRAMME);
                break;
            case 6:
                afficherMatchsParStatut(app->matchs, app->nbMatchs,
                                        app->equipes, app->nbEquipes,
                                        MATCH_TERMINE);
                break;
            case 7:
                afficherHistoriqueEquipeMenu(app);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
                break;
        }
    } while (choix != 0);
}

/* ==================== MODULE 7 : TITRE ==================== */

static void menuTitre(Application *app)
{
    int choix;

    do {
        afficherSousTitre("GESTION DES TITRES ET TROPHEES");
        printf("1. Ajouter un titre remporte\n");
        printf("2. Modifier les informations d'un titre\n");
        printf("3. Supprimer un titre\n");
        printf("4. Afficher tous les titres\n");
        printf("5. Consulter les titres remportes par une equipe\n");
        printf("6. Afficher le palmares d'un club\n");
        printf("0. Retour au menu principal\n");

        choix = lireEntier("Votre choix : ", 0, 6);

        switch (choix) {
            case 1:
                ajouterTitre(app->titres, &app->nbTitres,
                             app->equipes, app->nbEquipes);
                break;
            case 2:
                modifierTitre(app->titres, app->nbTitres,
                              app->equipes, app->nbEquipes);
                break;
            case 3:
                supprimerTitreMenu(app);
                break;
            case 4:
                afficherTousTitres(app->titres, app->nbTitres,
                                   app->equipes, app->nbEquipes);
                break;
            case 5:
                afficherTitresEquipeMenu(app);
                break;
            case 6:
                afficherPalmaresClubMenu(app);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
                break;
        }
    } while (choix != 0);
}

/* ================ CONSULTATION GENERALE ================ */

static void menuConsultation(Application *app)
{
    int choix;

    do {
        afficherSousTitre("CONSULTATION GENERALE");
        printf("1. Fiche complete d'une equipe\n");
        printf("2. Calendrier d'une equipe\n");
        printf("3. Palmares d'une equipe\n");
        printf("4. Fiche detaillee d'un joueur\n");
        printf("5. Palmares d'un club\n");
        printf("6. Effectif complet d'un club\n");
        printf("0. Retour au menu principal\n");

        choix = lireEntier("Votre choix : ", 0, 6);

        switch (choix) {
            case 1:
                afficherFicheCompleteEquipe(app);
                break;
            case 2:
                afficherCalendrierEquipeMenu(app);
                break;
            case 3:
                afficherTitresEquipeMenu(app);
                break;
            case 4:
                afficherFicheDetailleeJoueur(app);
                break;
            case 5:
                afficherPalmaresClubMenu(app);
                break;
            case 6:
                afficherEffectifClub(app);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
                break;
        }
    } while (choix != 0);
}

/* ============ ACTIONS COMBINANT PLUSIEURS MODULES ============ */

/* Supprime une equipe et toutes les donnees qui dependent d'elle. */
static void supprimerEquipeAvecDependances(Application *app)
{
    int id;
    int indice;
    int nbJoueurs;
    int nbEntrainements;
    int nbMatchs;
    int nbTitres;

    if (app->nbEquipes == 0) {
        printf("Aucune equipe enregistree.\n");
        return;
    }

    id = lireEntier("ID de l'equipe a supprimer : ", 1, 999999);
    indice = indiceEquipeParId(app->equipes, app->nbEquipes, id);

    if (indice == -1) {
        printf("Equipe introuvable (ID %d).\n", id);
        return;
    }

    nbJoueurs = compterJoueursEquipe(app->joueurs, app->nbJoueurs, id);
    nbEntrainements = compterEntrainementsEquipe(app->entrainements,
                                                app->nbEntrainements, id);
    nbMatchs = compterMatchsEquipe(app->matchs, app->nbMatchs, id);
    nbTitres = compterTitresEquipe(app->titres, app->nbTitres, id);

    afficherEquipe(&app->equipes[indice]);

    printf("\nDonnees liees a cette equipe :\n");
    printf("  - joueurs       : %d\n", nbJoueurs);
    printf("  - entrainements : %d\n", nbEntrainements);
    printf("  - matchs        : %d\n", nbMatchs);
    printf("  - titres        : %d\n", nbTitres);

    if (nbJoueurs + nbEntrainements + nbMatchs + nbTitres > 0) {
        printf("Attention : toutes ces donnees seront egalement supprimees.\n");
    }

    if (!lireOuiNon("Confirmer la suppression de l'equipe (O/N) ? ")) {
        printf("Suppression annulee.\n");
        return;
    }

    supprimerJoueursEquipe(app->joueurs, &app->nbJoueurs, id);
    supprimerEntrainementsEquipe(app->entrainements,
                                 &app->nbEntrainements, id);
    supprimerMatchsEquipe(app->matchs, &app->nbMatchs, id);
    supprimerTitresEquipe(app->titres, &app->nbTitres, id);

    if (supprimerEquipe(app->equipes, &app->nbEquipes, id)) {
        printf("Equipe supprimee avec succes.\n");
    } else {
        printf("Erreur : l'equipe n'a pas pu etre supprimee.\n");
    }
}

/* Fiche synthetique d'une equipe avec son club, son coach et ses volumes. */
static void afficherDetailsEquipe(Application *app)
{
    int id;
    int indice;
    int indiceClub;

    if (app->nbEquipes == 0) {
        printf("Aucune equipe enregistree.\n");
        return;
    }

    id = lireEntier("ID de l'equipe : ", 1, 999999);
    indice = indiceEquipeParId(app->equipes, app->nbEquipes, id);

    if (indice == -1) {
        printf("Equipe introuvable (ID %d).\n", id);
        return;
    }

    printf("\n");
    afficherLigne(70);
    printf("DETAILS DE L'EQUIPE %s\n", app->equipes[indice].nom);
    afficherLigne(70);

    afficherEquipe(&app->equipes[indice]);

    indiceClub = indiceClubParId(app->clubs, app->nbClubs,
                                 app->equipes[indice].idClub);

    if (indiceClub == -1) {
        printf("\nClub : introuvable (ID %d).\n",
               app->equipes[indice].idClub);
    } else {
        afficherClub(&app->clubs[indiceClub]);
    }

    afficherEntraineurEquipe(app->entraineurs, app->nbEntraineurs,
                             app->equipes, app->nbEquipes, id);

    printf("\n--- Synthese de l'equipe ---\n");
    printf("Joueurs          : %d / %d\n",
           compterJoueursEquipe(app->joueurs, app->nbJoueurs, id),
           MAX_JOUEURS_PAR_EQUIPE);
    printf("Entrainements    : %d\n",
           compterEntrainementsEquipe(app->entrainements,
                                      app->nbEntrainements, id));
    printf("Matchs           : %d\n",
           compterMatchsEquipe(app->matchs, app->nbMatchs, id));
    printf("Titres           : %d\n",
           compterTitresEquipe(app->titres, app->nbTitres, id));
}

/* Fiche complete utilisee dans la consultation generale. */
static void afficherFicheCompleteEquipe(Application *app)
{
    int id;
    int indice;
    int indiceClub;

    if (app->nbEquipes == 0) {
        printf("Aucune equipe enregistree.\n");
        return;
    }

    id = lireEntier("ID de l'equipe : ", 1, 999999);
    indice = indiceEquipeParId(app->equipes, app->nbEquipes, id);

    if (indice == -1) {
        printf("Equipe introuvable (ID %d).\n", id);
        return;
    }

    afficherSousTitre("FICHE COMPLETE DE L'EQUIPE");
    afficherEquipe(&app->equipes[indice]);

    indiceClub = indiceClubParId(app->clubs, app->nbClubs,
                                 app->equipes[indice].idClub);
    if (indiceClub != -1) {
        afficherClub(&app->clubs[indiceClub]);
    }

    afficherEntraineurEquipe(app->entraineurs, app->nbEntraineurs,
                             app->equipes, app->nbEquipes, id);
    afficherJoueursEquipe(app->joueurs, app->nbJoueurs,
                          app->equipes, app->nbEquipes, id);
    afficherCalendrierEquipe(app->entrainements, app->nbEntrainements,
                             app->equipes, app->nbEquipes, id);
    afficherHistoriqueEquipe(app->matchs, app->nbMatchs,
                             app->equipes, app->nbEquipes, id);
    afficherTitresEquipe(app->titres, app->nbTitres,
                         app->equipes, app->nbEquipes, id);
}

/* Fiche d'un joueur avec son equipe, son club, son coach et son palmares. */
static void afficherFicheDetailleeJoueur(Application *app)
{
    int id;
    int indice;
    int indiceEquipe;
    int indiceClub;
    int idEquipe;

    if (app->nbJoueurs == 0) {
        printf("Aucun joueur enregistre.\n");
        return;
    }

    id = lireEntier("ID du joueur : ", 1, 999999);
    indice = indiceJoueurParId(app->joueurs, app->nbJoueurs, id);

    if (indice == -1) {
        printf("Joueur introuvable (ID %d).\n", id);
        return;
    }

    afficherSousTitre("FICHE DETAILLEE DU JOUEUR");
    afficherJoueur(&app->joueurs[indice], app->equipes, app->nbEquipes);

    idEquipe = app->joueurs[indice].idEquipe;
    indiceEquipe = indiceEquipeParId(app->equipes, app->nbEquipes, idEquipe);

    if (indiceEquipe == -1) {
        printf("\nEquipe introuvable (ID %d).\n", idEquipe);
        return;
    }

    afficherEquipe(&app->equipes[indiceEquipe]);

    indiceClub = indiceClubParId(app->clubs, app->nbClubs,
                                 app->equipes[indiceEquipe].idClub);
    if (indiceClub != -1) {
        afficherClub(&app->clubs[indiceClub]);
    }

    afficherEntraineurEquipe(app->entraineurs, app->nbEntraineurs,
                             app->equipes, app->nbEquipes, idEquipe);
    afficherTitresEquipe(app->titres, app->nbTitres,
                         app->equipes, app->nbEquipes, idEquipe);

    printf("\nNombre de coequipiers : %d\n",
           compterJoueursEquipe(app->joueurs, app->nbJoueurs, idEquipe) - 1);
}

/* Affiche l'effectif de toutes les equipes d'un club. */
static void afficherEffectifClub(Application *app)
{
    int id;
    int indice;
    int i;
    int total = 0;

    if (app->nbClubs == 0) {
        printf("Aucun club enregistre.\n");
        return;
    }

    id = lireEntier("ID du club : ", 1, 999999);
    indice = indiceClubParId(app->clubs, app->nbClubs, id);

    if (indice == -1) {
        printf("Club introuvable (ID %d).\n", id);
        return;
    }

    afficherSousTitre("EFFECTIF COMPLET DU CLUB");
    afficherClub(&app->clubs[indice]);

    if (compterEquipesDuClub(app->equipes, app->nbEquipes, id) == 0) {
        printf("Ce club ne possede aucune equipe.\n");
        return;
    }

    for (i = 0; i < app->nbEquipes; i++) {
        if (app->equipes[i].idClub == id) {
            afficherJoueursEquipe(app->joueurs, app->nbJoueurs,
                                  app->equipes, app->nbEquipes,
                                  app->equipes[i].id);
            total += compterJoueursEquipe(app->joueurs, app->nbJoueurs,
                                          app->equipes[i].id);
        }
    }

    printf("\nTotal general : %d joueur(s) dans le club.\n", total);
}

static void afficherJoueursEquipeMenu(Application *app)
{
    int id;

    if (app->nbEquipes == 0) {
        printf("Aucune equipe enregistree.\n");
        return;
    }

    id = lireEntier("ID de l'equipe : ", 1, 999999);
    afficherJoueursEquipe(app->joueurs, app->nbJoueurs,
                          app->equipes, app->nbEquipes, id);
}

static void afficherEntraineurEquipeMenu(Application *app)
{
    int id;

    if (app->nbEquipes == 0) {
        printf("Aucune equipe enregistree.\n");
        return;
    }

    id = lireEntier("ID de l'equipe : ", 1, 999999);
    afficherEntraineurEquipe(app->entraineurs, app->nbEntraineurs,
                             app->equipes, app->nbEquipes, id);
}

static void afficherCalendrierEquipeMenu(Application *app)
{
    int id;

    if (app->nbEquipes == 0) {
        printf("Aucune equipe enregistree.\n");
        return;
    }

    id = lireEntier("ID de l'equipe : ", 1, 999999);
    afficherCalendrierEquipe(app->entrainements, app->nbEntrainements,
                             app->equipes, app->nbEquipes, id);
}

static void afficherHistoriqueEquipeMenu(Application *app)
{
    int id;

    if (app->nbEquipes == 0) {
        printf("Aucune equipe enregistree.\n");
        return;
    }

    id = lireEntier("ID de l'equipe : ", 1, 999999);
    afficherHistoriqueEquipe(app->matchs, app->nbMatchs,
                             app->equipes, app->nbEquipes, id);
}

static void afficherTitresEquipeMenu(Application *app)
{
    int id;

    if (app->nbEquipes == 0) {
        printf("Aucune equipe enregistree.\n");
        return;
    }

    id = lireEntier("ID de l'equipe : ", 1, 999999);
    afficherTitresEquipe(app->titres, app->nbTitres,
                         app->equipes, app->nbEquipes, id);
}

static void afficherPalmaresClubMenu(Application *app)
{
    int id;

    if (app->nbClubs == 0) {
        printf("Aucun club enregistre.\n");
        return;
    }

    id = lireEntier("ID du club : ", 1, 999999);
    afficherPalmaresClub(app->titres, app->nbTitres,
                         app->equipes, app->nbEquipes,
                         app->clubs, app->nbClubs, id);
}

/* =================== SUPPRESSIONS AVEC CONFIRMATION =================== */

static void supprimerJoueurMenu(Application *app)
{
    int id;
    int indice;

    if (app->nbJoueurs == 0) {
        printf("Aucun joueur enregistre.\n");
        return;
    }

    id = lireEntier("ID du joueur a supprimer : ", 1, 999999);
    indice = indiceJoueurParId(app->joueurs, app->nbJoueurs, id);

    if (indice == -1) {
        printf("Joueur introuvable (ID %d).\n", id);
        return;
    }

    afficherJoueur(&app->joueurs[indice], app->equipes, app->nbEquipes);

    if (!lireOuiNon("Confirmer la suppression (O/N) ? ")) {
        printf("Suppression annulee.\n");
        return;
    }

    if (supprimerJoueur(app->joueurs, &app->nbJoueurs, id)) {
        printf("Joueur supprime avec succes.\n");
    }
}

static void supprimerEntraineurMenu(Application *app)
{
    int id;
    int indice;
    int i;

    if (app->nbEntraineurs == 0) {
        printf("Aucun entraineur enregistre.\n");
        return;
    }

    id = lireEntier("ID de l'entraineur a supprimer : ", 1, 999999);
    indice = indiceEntraineurParId(app->entraineurs, app->nbEntraineurs, id);

    if (indice == -1) {
        printf("Entraineur introuvable (ID %d).\n", id);
        return;
    }

    afficherEntraineur(&app->entraineurs[indice]);

    for (i = 0; i < app->nbEquipes; i++) {
        if (app->equipes[i].idEntraineur == id) {
            printf("Attention : cet entraineur dirige l'equipe %s.\n",
                   app->equipes[i].nom);
        }
    }

    if (!lireOuiNon("Confirmer la suppression (O/N) ? ")) {
        printf("Suppression annulee.\n");
        return;
    }

    if (supprimerEntraineur(app->entraineurs, &app->nbEntraineurs,
                            app->equipes, app->nbEquipes, id)) {
        printf("Entraineur supprime avec succes.\n");
    }
}

static void annulerEntrainementMenu(Application *app)
{
    int id;
    int indice;

    if (app->nbEntrainements == 0) {
        printf("Aucun entrainement enregistre.\n");
        return;
    }

    id = lireEntier("ID de l'entrainement a annuler : ", 1, 999999);
    indice = indiceEntrainementParId(app->entrainements,
                                     app->nbEntrainements, id);

    if (indice == -1) {
        printf("Entrainement introuvable (ID %d).\n", id);
        return;
    }

    afficherEntrainement(&app->entrainements[indice],
                         app->equipes, app->nbEquipes);

    if (!lireOuiNon("Confirmer l'annulation de cette seance (O/N) ? ")) {
        printf("Annulation abandonnee.\n");
        return;
    }

    if (annulerEntrainement(app->entrainements,
                            &app->nbEntrainements, id)) {
        printf("Seance annulee avec succes.\n");
    }
}

static void annulerMatchMenu(Application *app)
{
    int id;
    int indice;

    if (app->nbMatchs == 0) {
        printf("Aucun match enregistre.\n");
        return;
    }

    id = lireEntier("ID du match a annuler : ", 1, 999999);
    indice = indiceMatchParId(app->matchs, app->nbMatchs, id);

    if (indice == -1) {
        printf("Match introuvable (ID %d).\n", id);
        return;
    }

    afficherMatch(&app->matchs[indice], app->equipes, app->nbEquipes);

    if (app->matchs[indice].statut != MATCH_PROGRAMME) {
        printf("Seul un match programme peut etre annule.\n");
        return;
    }

    if (!lireOuiNon("Confirmer l'annulation de ce match (O/N) ? ")) {
        printf("Annulation abandonnee.\n");
        return;
    }

    if (annulerMatch(app->matchs, app->nbMatchs, id)) {
        printf("Match annule avec succes.\n");
    }
}

static void supprimerTitreMenu(Application *app)
{
    int id;
    int indice;

    if (app->nbTitres == 0) {
        printf("Aucun titre enregistre.\n");
        return;
    }

    id = lireEntier("ID du titre a supprimer : ", 1, 999999);
    indice = indiceTitreParId(app->titres, app->nbTitres, id);

    if (indice == -1) {
        printf("Titre introuvable (ID %d).\n", id);
        return;
    }

    afficherTitre(&app->titres[indice], app->equipes, app->nbEquipes);

    if (!lireOuiNon("Confirmer la suppression (O/N) ? ")) {
        printf("Suppression annulee.\n");
        return;
    }

    if (supprimerTitre(app->titres, &app->nbTitres, id)) {
        printf("Titre supprime avec succes.\n");
    }
}

/* ===================== DONNEES DE DEMONSTRATION ===================== */

static void initialiserDonnees(Application *app)
{
    memset(app, 0, sizeof(Application));

    /* --- Clubs --- */
    app->clubs[0].id = 1;
    strcpy(app->clubs[0].nom, "FC Carthage");
    strcpy(app->clubs[0].adresse, "Avenue Habib Bourguiba, Tunis");
    app->clubs[0].anneeCreation = 1990;
    strcpy(app->clubs[0].president, "Mohamed Trabelsi");

    app->clubs[1].id = 2;
    strcpy(app->clubs[1].nom, "AS Mediterranee");
    strcpy(app->clubs[1].adresse, "Rue du Port, Sousse");
    app->clubs[1].anneeCreation = 2005;
    strcpy(app->clubs[1].president, "Sami Ben Ali");
    app->nbClubs = 2;

    /* --- Entraineurs --- */
    app->entraineurs[0].id = 1;
    strcpy(app->entraineurs[0].nom, "Ben Salah");
    strcpy(app->entraineurs[0].prenom, "Karim");
    app->entraineurs[0].age = 48;
    app->entraineurs[0].anneesExperience = 20;
    strcpy(app->entraineurs[0].specialite, "Tactique");

    app->entraineurs[1].id = 2;
    strcpy(app->entraineurs[1].nom, "Gharbi");
    strcpy(app->entraineurs[1].prenom, "Nabil");
    app->entraineurs[1].age = 42;
    app->entraineurs[1].anneesExperience = 15;
    strcpy(app->entraineurs[1].specialite, "Physique");

    app->entraineurs[2].id = 3;
    strcpy(app->entraineurs[2].nom, "Jaziri");
    strcpy(app->entraineurs[2].prenom, "Hatem");
    app->entraineurs[2].age = 38;
    app->entraineurs[2].anneesExperience = 10;
    strcpy(app->entraineurs[2].specialite, "Technique");

    app->entraineurs[3].id = 4;
    strcpy(app->entraineurs[3].nom, "Mansour");
    strcpy(app->entraineurs[3].prenom, "Fethi");
    app->entraineurs[3].age = 51;
    app->entraineurs[3].anneesExperience = 22;
    strcpy(app->entraineurs[3].specialite, "Tactique");

    app->entraineurs[4].id = 5;
    strcpy(app->entraineurs[4].nom, "Khelifi");
    strcpy(app->entraineurs[4].prenom, "Anis");
    app->entraineurs[4].age = 35;
    app->entraineurs[4].anneesExperience = 8;
    strcpy(app->entraineurs[4].specialite, "Technique");
    app->nbEntraineurs = 5;

    /* --- Equipes --- */
    app->equipes[0].id = 1;
    strcpy(app->equipes[0].nom, "Seniors");
    strcpy(app->equipes[0].categorie, "Seniors");
    strcpy(app->equipes[0].division, "Ligue 1");
    strcpy(app->equipes[0].saison, "2025-2026");
    app->equipes[0].idClub = 1;
    app->equipes[0].idEntraineur = 1;

    app->equipes[1].id = 2;
    strcpy(app->equipes[1].nom, "U19");
    strcpy(app->equipes[1].categorie, "U19");
    strcpy(app->equipes[1].division, "National U19");
    strcpy(app->equipes[1].saison, "2025-2026");
    app->equipes[1].idClub = 1;
    app->equipes[1].idEntraineur = 2;

    app->equipes[2].id = 3;
    strcpy(app->equipes[2].nom, "U17");
    strcpy(app->equipes[2].categorie, "U17");
    strcpy(app->equipes[2].division, "National U17");
    strcpy(app->equipes[2].saison, "2025-2026");
    app->equipes[2].idClub = 1;
    app->equipes[2].idEntraineur = 3;

    app->equipes[3].id = 4;
    strcpy(app->equipes[3].nom, "Seniors");
    strcpy(app->equipes[3].categorie, "Seniors");
    strcpy(app->equipes[3].division, "Ligue 2");
    strcpy(app->equipes[3].saison, "2025-2026");
    app->equipes[3].idClub = 2;
    app->equipes[3].idEntraineur = 4;
    app->nbEquipes = 4;

    /* --- Joueurs --- */
    app->joueurs[0].id = 1;
    strcpy(app->joueurs[0].nom, "Ben Romdhane");
    strcpy(app->joueurs[0].prenom, "Youssef");
    strcpy(app->joueurs[0].dateNaissance, "12/03/1995");
    strcpy(app->joueurs[0].nationalite, "Tunisienne");
    app->joueurs[0].numeroMaillot = 1;
    strcpy(app->joueurs[0].poste, "Gardien");
    app->joueurs[0].idEquipe = 1;

    app->joueurs[1].id = 2;
    strcpy(app->joueurs[1].nom, "Trabelsi");
    strcpy(app->joueurs[1].prenom, "Ahmed");
    strcpy(app->joueurs[1].dateNaissance, "05/07/1998");
    strcpy(app->joueurs[1].nationalite, "Tunisienne");
    app->joueurs[1].numeroMaillot = 4;
    strcpy(app->joueurs[1].poste, "Defenseur");
    app->joueurs[1].idEquipe = 1;

    app->joueurs[2].id = 3;
    strcpy(app->joueurs[2].nom, "Bouazizi");
    strcpy(app->joueurs[2].prenom, "Mehdi");
    strcpy(app->joueurs[2].dateNaissance, "21/11/1997");
    strcpy(app->joueurs[2].nationalite, "Tunisienne");
    app->joueurs[2].numeroMaillot = 6;
    strcpy(app->joueurs[2].poste, "Milieu");
    app->joueurs[2].idEquipe = 1;

    app->joueurs[3].id = 4;
    strcpy(app->joueurs[3].nom, "Cherif");
    strcpy(app->joueurs[3].prenom, "Sami");
    strcpy(app->joueurs[3].dateNaissance, "14/09/1999");
    strcpy(app->joueurs[3].nationalite, "Tunisienne");
    app->joueurs[3].numeroMaillot = 9;
    strcpy(app->joueurs[3].poste, "Attaquant");
    app->joueurs[3].idEquipe = 1;

    app->joueurs[4].id = 5;
    strcpy(app->joueurs[4].nom, "Mansouri");
    strcpy(app->joueurs[4].prenom, "Ali");
    strcpy(app->joueurs[4].dateNaissance, "02/01/2000");
    strcpy(app->joueurs[4].nationalite, "Tunisienne");
    app->joueurs[4].numeroMaillot = 10;
    strcpy(app->joueurs[4].poste, "Milieu");
    app->joueurs[4].idEquipe = 1;

    app->joueurs[5].id = 6;
    strcpy(app->joueurs[5].nom, "Ayari");
    strcpy(app->joueurs[5].prenom, "Khalil");
    strcpy(app->joueurs[5].dateNaissance, "18/06/2006");
    strcpy(app->joueurs[5].nationalite, "Tunisienne");
    app->joueurs[5].numeroMaillot = 3;
    strcpy(app->joueurs[5].poste, "Defenseur");
    app->joueurs[5].idEquipe = 2;

    app->joueurs[6].id = 7;
    strcpy(app->joueurs[6].nom, "Ben Amor");
    strcpy(app->joueurs[6].prenom, "Omar");
    strcpy(app->joueurs[6].dateNaissance, "09/10/2007");
    strcpy(app->joueurs[6].nationalite, "Tunisienne");
    app->joueurs[6].numeroMaillot = 7;
    strcpy(app->joueurs[6].poste, "Attaquant");
    app->joueurs[6].idEquipe = 2;

    app->joueurs[7].id = 8;
    strcpy(app->joueurs[7].nom, "Jelassi");
    strcpy(app->joueurs[7].prenom, "Rami");
    strcpy(app->joueurs[7].dateNaissance, "30/04/2006");
    strcpy(app->joueurs[7].nationalite, "Tunisienne");
    app->joueurs[7].numeroMaillot = 1;
    strcpy(app->joueurs[7].poste, "Gardien");
    app->joueurs[7].idEquipe = 2;

    app->joueurs[8].id = 9;
    strcpy(app->joueurs[8].nom, "Sassi");
    strcpy(app->joueurs[8].prenom, "Adam");
    strcpy(app->joueurs[8].dateNaissance, "12/12/2008");
    strcpy(app->joueurs[8].nationalite, "Tunisienne");
    app->joueurs[8].numeroMaillot = 5;
    strcpy(app->joueurs[8].poste, "Milieu");
    app->joueurs[8].idEquipe = 3;

    app->joueurs[9].id = 10;
    strcpy(app->joueurs[9].nom, "Kacem");
    strcpy(app->joueurs[9].prenom, "Ayoub");
    strcpy(app->joueurs[9].dateNaissance, "25/02/2009");
    strcpy(app->joueurs[9].nationalite, "Tunisienne");
    app->joueurs[9].numeroMaillot = 11;
    strcpy(app->joueurs[9].poste, "Attaquant");
    app->joueurs[9].idEquipe = 3;

    app->joueurs[10].id = 11;
    strcpy(app->joueurs[10].nom, "Ferchichi");
    strcpy(app->joueurs[10].prenom, "Wassim");
    strcpy(app->joueurs[10].dateNaissance, "17/08/1996");
    strcpy(app->joueurs[10].nationalite, "Tunisienne");
    app->joueurs[10].numeroMaillot = 8;
    strcpy(app->joueurs[10].poste, "Milieu");
    app->joueurs[10].idEquipe = 4;

    app->joueurs[11].id = 12;
    strcpy(app->joueurs[11].nom, "Mzoughi");
    strcpy(app->joueurs[11].prenom, "Hedi");
    strcpy(app->joueurs[11].dateNaissance, "03/03/1994");
    strcpy(app->joueurs[11].nationalite, "Tunisienne");
    app->joueurs[11].numeroMaillot = 1;
    strcpy(app->joueurs[11].poste, "Gardien");
    app->joueurs[11].idEquipe = 4;
    app->nbJoueurs = 12;

    /* --- Entrainements --- */
    app->entrainements[0].id = 1;
    app->entrainements[0].idEquipe = 1;
    strcpy(app->entrainements[0].date, "01/12/2026");
    strcpy(app->entrainements[0].heure, "17:30");
    app->entrainements[0].duree = 90;
    strcpy(app->entrainements[0].type, "Physique");
    strcpy(app->entrainements[0].lieu, "Stade principal");

    app->entrainements[1].id = 2;
    app->entrainements[1].idEquipe = 1;
    strcpy(app->entrainements[1].date, "08/12/2026");
    strcpy(app->entrainements[1].heure, "18:00");
    app->entrainements[1].duree = 90;
    strcpy(app->entrainements[1].type, "Tactique");
    strcpy(app->entrainements[1].lieu, "Stade principal");

    app->entrainements[2].id = 3;
    app->entrainements[2].idEquipe = 2;
    strcpy(app->entrainements[2].date, "03/12/2026");
    strcpy(app->entrainements[2].heure, "16:00");
    app->entrainements[2].duree = 75;
    strcpy(app->entrainements[2].type, "Technique");
    strcpy(app->entrainements[2].lieu, "Terrain annexe");

    app->entrainements[3].id = 4;
    app->entrainements[3].idEquipe = 2;
    strcpy(app->entrainements[3].date, "10/12/2026");
    strcpy(app->entrainements[3].heure, "16:00");
    app->entrainements[3].duree = 75;
    strcpy(app->entrainements[3].type, "Physique");
    strcpy(app->entrainements[3].lieu, "Terrain annexe");

    app->entrainements[4].id = 5;
    app->entrainements[4].idEquipe = 3;
    strcpy(app->entrainements[4].date, "04/12/2026");
    strcpy(app->entrainements[4].heure, "15:00");
    app->entrainements[4].duree = 60;
    strcpy(app->entrainements[4].type, "Technique");
    strcpy(app->entrainements[4].lieu, "Terrain synthetique");

    app->entrainements[5].id = 6;
    app->entrainements[5].idEquipe = 4;
    strcpy(app->entrainements[5].date, "09/12/2026");
    strcpy(app->entrainements[5].heure, "17:00");
    app->entrainements[5].duree = 90;
    strcpy(app->entrainements[5].type, "Tactique");
    strcpy(app->entrainements[5].lieu, "Stade municipal");
    app->nbEntrainements = 6;

    /* --- Matchs --- */
    app->matchs[0].id = 1;
    app->matchs[0].idEquipe = 1;
    strcpy(app->matchs[0].adversaire, "Etoile du Sahel");
    strcpy(app->matchs[0].date, "15/11/2026");
    strcpy(app->matchs[0].lieu, "Stade de Carthage");
    app->matchs[0].butsEquipe = 2;
    app->matchs[0].butsAdversaire = 1;
    app->matchs[0].statut = MATCH_TERMINE;

    app->matchs[1].id = 2;
    app->matchs[1].idEquipe = 1;
    strcpy(app->matchs[1].adversaire, "Club Africain");
    strcpy(app->matchs[1].date, "29/11/2026");
    strcpy(app->matchs[1].lieu, "Stade de Carthage");
    app->matchs[1].butsEquipe = 1;
    app->matchs[1].butsAdversaire = 1;
    app->matchs[1].statut = MATCH_TERMINE;

    app->matchs[2].id = 3;
    app->matchs[2].idEquipe = 1;
    strcpy(app->matchs[2].adversaire, "CS Sfaxien");
    strcpy(app->matchs[2].date, "13/12/2026");
    strcpy(app->matchs[2].lieu, "Stade de Carthage");
    app->matchs[2].butsEquipe = 0;
    app->matchs[2].butsAdversaire = 0;
    app->matchs[2].statut = MATCH_PROGRAMME;

    app->matchs[3].id = 4;
    app->matchs[3].idEquipe = 2;
    strcpy(app->matchs[3].adversaire, "US Monastir U19");
    strcpy(app->matchs[3].date, "22/11/2026");
    strcpy(app->matchs[3].lieu, "Terrain annexe");
    app->matchs[3].butsEquipe = 3;
    app->matchs[3].butsAdversaire = 0;
    app->matchs[3].statut = MATCH_TERMINE;

    app->matchs[4].id = 5;
    app->matchs[4].idEquipe = 2;
    strcpy(app->matchs[4].adversaire, "Etoile du Sahel U19");
    strcpy(app->matchs[4].date, "20/12/2026");
    strcpy(app->matchs[4].lieu, "Terrain annexe");
    app->matchs[4].butsEquipe = 0;
    app->matchs[4].butsAdversaire = 0;
    app->matchs[4].statut = MATCH_PROGRAMME;

    app->matchs[5].id = 6;
    app->matchs[5].idEquipe = 3;
    strcpy(app->matchs[5].adversaire, "AS Ariana U17");
    strcpy(app->matchs[5].date, "05/12/2026");
    strcpy(app->matchs[5].lieu, "Terrain synthetique");
    app->matchs[5].butsEquipe = 2;
    app->matchs[5].butsAdversaire = 2;
    app->matchs[5].statut = MATCH_TERMINE;

    app->matchs[6].id = 7;
    app->matchs[6].idEquipe = 4;
    strcpy(app->matchs[6].adversaire, "Olympique de Sousse");
    strcpy(app->matchs[6].date, "19/12/2026");
    strcpy(app->matchs[6].lieu, "Stade municipal");
    app->matchs[6].butsEquipe = 0;
    app->matchs[6].butsAdversaire = 0;
    app->matchs[6].statut = MATCH_PROGRAMME;

    app->matchs[7].id = 8;
    app->matchs[7].idEquipe = 1;
    strcpy(app->matchs[7].adversaire, "CA Bizertin");
    strcpy(app->matchs[7].date, "18/10/2026");
    strcpy(app->matchs[7].lieu, "Stade de Bizerte");
    app->matchs[7].butsEquipe = 0;
    app->matchs[7].butsAdversaire = 2;
    app->matchs[7].statut = MATCH_TERMINE;

    app->matchs[8].id = 9;
    app->matchs[8].idEquipe = 3;
    strcpy(app->matchs[8].adversaire, "CS Hammamet U17");
    strcpy(app->matchs[8].date, "28/11/2026");
    strcpy(app->matchs[8].lieu, "Terrain synthetique");
    app->matchs[8].butsEquipe = 0;
    app->matchs[8].butsAdversaire = 0;
    app->matchs[8].statut = MATCH_ANNULE;
    app->nbMatchs = 9;

    /* --- Titres --- */
    app->titres[0].id = 1;
    strcpy(app->titres[0].nom, "Championnat de Tunisie");
    strcpy(app->titres[0].competition, "Ligue 1 Professionnelle");
    strcpy(app->titres[0].saison, "2024-2025");
    app->titres[0].annee = 2025;
    app->titres[0].idEquipe = 1;

    app->titres[1].id = 2;
    strcpy(app->titres[1].nom, "Coupe de Tunisie");
    strcpy(app->titres[1].competition, "Coupe de Tunisie");
    strcpy(app->titres[1].saison, "2023-2024");
    app->titres[1].annee = 2024;
    app->titres[1].idEquipe = 1;

    app->titres[2].id = 3;
    strcpy(app->titres[2].nom, "Championnat National U19");
    strcpy(app->titres[2].competition, "National U19");
    strcpy(app->titres[2].saison, "2024-2025");
    app->titres[2].annee = 2025;
    app->titres[2].idEquipe = 2;

    app->titres[3].id = 4;
    strcpy(app->titres[3].nom, "Coupe de Tunisie U17");
    strcpy(app->titres[3].competition, "Coupe U17");
    strcpy(app->titres[3].saison, "2024-2025");
    app->titres[3].annee = 2025;
    app->titres[3].idEquipe = 3;

    app->titres[4].id = 5;
    strcpy(app->titres[4].nom, "Championnat de Ligue 2");
    strcpy(app->titres[4].competition, "Ligue 2 Professionnelle");
    strcpy(app->titres[4].saison, "2023-2024");
    app->titres[4].annee = 2024;
    app->titres[4].idEquipe = 4;
    app->nbTitres = 5;
}
