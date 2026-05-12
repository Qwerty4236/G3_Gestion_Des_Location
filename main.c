#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Typedefs
typedef struct Voiture {
    char marque[50];
    char matricule[20];
    float kilometrage;
    int disponible;
} Voiture;

typedef struct NodeVoiture {
    Voiture data;
    struct NodeVoiture *suiv;
    struct NodeVoiture *prec;
} NodeVoiture;

typedef struct Historique {
    char matricule[20];
    char action[50];
    struct Historique *suiv;
    struct Historique *prec;
} Historique;

typedef struct HistoriqueClient {
    int idClient;
    char action[100];
    struct HistoriqueClient *suiv;
    struct HistoriqueClient *prec;
} HistoriqueClient;

typedef struct Client {
    int id;
    char nom[50];
    char prenom[50];
    char telephone[20];
} Client;

typedef struct NodeClient {
    Client data;
    struct NodeClient *suiv;
    struct NodeClient *prec;
} NodeClient;

typedef struct Date {
    int jour, mois, annee;
} Date;

typedef struct Location {
    int id;
    char matriculeVoiture[20];
    int idClient;
    Date dateDebut;
    Date dateFin;
    float prix;
    int statut; // 0 = en cours, 1 = terminée
} Location;

typedef struct NodeLocation {
    Location data;
    struct NodeLocation *suiv;
    struct NodeLocation *prec;
} NodeLocation;

// Prototypes from voiture.c
NodeVoiture* creerNoeud(Voiture v);
void ajouterVoiture(NodeVoiture **tete, Voiture v);
NodeVoiture* chercherVoiture(NodeVoiture *tete, char matricule[]);
int modifierVoiture(NodeVoiture *tete, char matricule[], Voiture nvVoiture);
int supprimerVoiture(NodeVoiture **tete, char matricule[]);
void listeVoitures(NodeVoiture *tete);
void listeVoituresDisponibles(NodeVoiture *tete);

// Prototypes from client.c
Client CreerClient();
NodeClient *CreerNode();
NodeClient *AjouterClientDebut(NodeClient *tete);
NodeClient *AjouterClientMilieuAp(NodeClient *tete, int ident);
NodeClient *AjouterClientMilieuAv(NodeClient *tete, int ident);
NodeClient *AjouterClientFin(NodeClient *tete);
NodeClient *SupprimerClientD(NodeClient *tete);
NodeClient *SupprimerClientF(NodeClient *tete);
NodeClient *SupprimerClientM(NodeClient *tete, int ident);
void ModifierInfos(NodeClient *tete, int identifiant);
void afficher(NodeClient *tete);
void Recherche(NodeClient *tete, int id);
int Recherche_avec_return(NodeClient *tete, int id);

// Prototypes from location.c
NodeLocation* chercherReservation(NodeLocation *tete, int id);
void effectuerReservation(NodeLocation **tete, NodeVoiture *teteVoit, NodeClient **teteClient, Historique **histVoit, HistoriqueClient **histClient);
void modifierReservation(NodeLocation *tete);
void annulerReservation(NodeLocation **tete, NodeVoiture *teteVoit);
void listeReservations(NodeLocation *tete);
void afficherReservation(NodeLocation *tete);
void retourVoiture(NodeLocation *teteLoc, NodeVoiture *teteVoit, Historique **histVoit, HistoriqueClient **histClient);
void afficherToutesReservations(NodeLocation *tete);

// Prototypes from historique.c
void ajouterHistoriqueVoiture(Historique **tete, char matricule[], char action[]);
void afficherHistoriqueVoiture(Historique *tete, char matricule[]);
void ajouterHistoriqueClient(HistoriqueClient **tete, int idClient, char action[]);
void afficherHistoriqueClient(HistoriqueClient *tete, int idClient);

void menuVoitures(NodeVoiture **teteVoit, Historique *histVoitures) {
    int choix;
    do {
        printf("\n--- Menu Voitures ---\n");
        printf("1. Ajouter une voiture\n");
        printf("2. Modifier une voiture\n");
        printf("3. Chercher une voiture\n");
        printf("4. Supprimer une voiture\n");
        printf("5. Lister toutes les voitures\n");
        printf("6. Lister voitures disponibles\n");
        printf("7. Afficher historique voiture\n");
        printf("0. Retour\n");
        printf("Choix: ");
        scanf("%d", &choix);

        switch(choix) {
            case 1: {
                Voiture v;
                printf("Marque: ");
                scanf("%s", v.marque);
                printf("Matricule: ");
                scanf("%s", v.matricule);
                printf("Kilometrage: ");
                scanf("%f", &v.kilometrage);
                v.disponible = 1;
                ajouterVoiture(teteVoit, v);
                break;
            }
            case 2: {
                char mat[20];
                Voiture nv;
                printf("Matricule a modifier: ");
                scanf("%s", mat);
                printf("Nouvelle marque: ");
                scanf("%s", nv.marque);
                printf("Nouveau kilometrage: ");
                scanf("%f", &nv.kilometrage);
                nv.disponible = 1;
                strcpy(nv.matricule, mat);
                modifierVoiture(*teteVoit, mat, nv);
                break;
            }
            case 3: {
                char mat[20];
                printf("Matricule a chercher: ");
                scanf("%s", mat);
                NodeVoiture *v = chercherVoiture(*teteVoit, mat);
                if (v) {
                    printf("Marque: %s\n", v->data.marque);
                    printf("Matricule: %s\n", v->data.matricule);
                    printf("Kilometrage: %.2f\n", v->data.kilometrage);
                    printf("Disponibilite: %d\n", v->data.disponible);
                } else {
                    printf("Voiture introuvable\n");
                }
                break;
            }
            case 4: {
                char mat[20];
                printf("Matricule a supprimer: ");
                scanf("%s", mat);
                supprimerVoiture(teteVoit, mat);
                break;
            }
            case 5:
                listeVoitures(*teteVoit);
                break;
            case 6:
                listeVoituresDisponibles(*teteVoit);
                break;
            case 7: {
                char mat[20];
                do {
                    printf("Matricule de la voiture pour historique (0 pour retourner): ");
                    scanf("%s", mat);
                    if (strcmp(mat, "0") == 0) {
                        printf("Retour au menu voitures\n");
                        break;
                    }
                    if (strlen(mat) == 0) {
                        printf("Matricule invalide\n");
                    } 
                    else if (chercherVoiture(*teteVoit, mat) == NULL) {
                        printf("Matricule introuvable\n");
                    }
                    else {
                        break;
                    }
                } while(1);
                afficherHistoriqueVoiture(histVoitures, mat);
                break;
            }
            case 0:
                break;
            default:
                printf("Choix invalide\n");
                break;
        }    
    } while(choix != 0);
}

void menuClients(NodeClient **teteClient, HistoriqueClient *histClients) {
    int choix;
    do {
        printf("\n--- Menu Clients ---\n");
        printf("1. Ajouter un client\n");
        printf("2. Modifier un client\n");
        printf("3. Chercher un client\n");
        printf("4. Lister clients\n");
        printf("5. Supprimer un client\n");
        printf("6. Afficher historique client\n");
        printf("0. Retour\n");
        printf("Choix: ");
        scanf("%d", &choix);

        switch(choix) {
            case 1:
                *teteClient = AjouterClientFin(*teteClient);
                break;
            case 2: {
                int id;
                printf("ID du client a modifier: ");
                scanf("%d", &id);
                ModifierInfos(*teteClient, id);
                break;
            }
            case 3: {
                int id;
                printf("ID du client a chercher: ");
                scanf("%d", &id);
                Recherche(*teteClient, id);
                break;
            }
            case 4:
                afficher(*teteClient);
                break;
            case 5: {
                int id;
                printf("ID du client a supprimer: ");
                scanf("%d", &id);
                *teteClient = SupprimerClientM(*teteClient, id);
                break;
            }
            case 6: {
                int id;
                do {
                    printf("ID du client pour historique (0 pour retourner): ");
                    scanf("%d", &id);
                    if (id == 0) {
                        printf("Retour au menu clients\n");
                        break;
                    }
                    if (Recherche_avec_return(*teteClient, id) == 0) {
                        printf("ID introuvable\n");
                    }
                    else {
                        break;
                    }
                } while(1);
                afficherHistoriqueClient(histClients, id);
                break;
            }
            case 0:
                break;
            default:
                printf("Choix invalide\n");
        }
    } while(choix != 0);
}

void menuReservation(NodeLocation **teteLoc, NodeVoiture *teteVoit, NodeClient **teteClient, Historique **histVoit, HistoriqueClient **histClient) {
    int choix;
    do {
        printf("\n--- Menu Reservations ---\n");
        printf("1. Effectuer une reservation\n");
        printf("2. Modifier une reservation\n");
        printf("3. Annuler une reservation\n");
        printf("4. Lister reservations en cours\n");
        printf("5. Chercher une reservation\n");
        printf("0. Retour\n");
        printf("Choix: ");
        scanf("%d", &choix);

        switch(choix) {
            case 1:
                effectuerReservation(teteLoc, teteVoit, teteClient, histVoit, histClient);
                break;
            case 2:
                modifierReservation(*teteLoc);
                break;
            case 3:
                annulerReservation(teteLoc, teteVoit);
                break;
            case 4:
                listeReservations(*teteLoc);
                break;
            case 5:
                afficherReservation(*teteLoc);
                break;
            case 7: //test cacher pour afficher toutes les reservations sans filtre de statut
                afficherToutesReservations(*teteLoc);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide\n");
        }
    } while(choix != 0);
}

void menuLocation(NodeLocation **teteLoc, NodeVoiture *teteVoit, NodeClient **teteClient, Historique **histVoit, HistoriqueClient **histClient) {
    int choix;
    do{
        printf("\n--- Menu Location ---\n");
        printf("1. Gestion des reservations\n");
        printf("2. Facturation et paiements\n");
        printf("0. Retour\n");
        printf("Choix: ");
        scanf("%d", &choix);
        switch(choix){
            case 1:
                menuReservation(teteLoc, teteVoit, teteClient, histVoit, histClient);
                break;
            case 2:
                retourVoiture(*teteLoc, teteVoit, histVoit, histClient);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide\n");
        }
    }while(choix != 0);
}

int main() {
    NodeVoiture *teteVoit = NULL;
    NodeClient *teteClient = NULL;
    NodeLocation *teteLoc = NULL;
    Historique *histVoitures = NULL;
    HistoriqueClient *histClients = NULL;
    int choix;

    // Ajouter quelques voitures exemple
    Voiture v1 = {"Toyota", "ABC123", 10000.0, 1};
    ajouterVoiture(&teteVoit, v1);
    Voiture v2 = {"Honda", "DEF456", 15000.0, 1};
    ajouterVoiture(&teteVoit, v2);

    do {
        printf("\n--- Menu Principal ---\n");
        printf("1. Gestion Voitures\n");
        printf("2. Gestion Clients\n");
        printf("3. Gestion Location\n");
        printf("0. Quitter\n");
        printf("Choix: ");
        scanf("%d", &choix);

        switch(choix) {
            case 1:
                menuVoitures(&teteVoit, histVoitures);
                break;
            case 2:
                menuClients(&teteClient, histClients);
                break;
            case 3:
                menuLocation(&teteLoc, teteVoit, &teteClient, &histVoitures, &histClients);
                break;
            case 0:
                printf("Au revoir!\n");
                break;
            default:
                printf("Choix invalide\n");
        }
    } while(choix != 0);

    return 0;
}