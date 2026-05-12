#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

    float kmDepart;
    float prix;
    int statut; // 0 = en cours, 1 = terminée
} Location;

typedef struct NodeLocation {
    Location data;
    struct NodeLocation *suiv;
    struct NodeLocation *prec;
} NodeLocation;

NodeClient *CreerNode();
NodeVoiture* chercherVoiture(NodeVoiture *tete, char matricule[]);

// Prototypes pour historique
void ajouterHistoriqueVoiture(Historique **tete, char matricule[], char action[]);
void ajouterHistoriqueClient(HistoriqueClient **tete, int idClient, char action[]);
void afficherHistoriqueVoiture(Historique *tete, char matricule[]);
void afficherHistoriqueClient(HistoriqueClient *tete, int idClient);

NodeLocation* chercherReservation(NodeLocation *tete, int id) {
    while (tete != NULL) {
        if (tete->data.id == id)
            return tete;
        tete = tete->suiv;
    }
    return NULL;
}

void effectuerReservation(NodeLocation **tete, NodeVoiture *teteVoit, NodeClient **teteClient, Historique **histVoit, HistoriqueClient **histClient) {
    Location l;
    int choix;

    printf("ID: ");
    scanf("%d", &l.id);

    printf("Matricule: ");
    scanf("%s", l.matriculeVoiture);

    NodeVoiture *v = chercherVoiture(teteVoit, l.matriculeVoiture);

    if (v == NULL || v->data.disponible == 0) {
        printf("Voiture non dispo\n");
        return;
    }

    // ajoute de client soit un noveau client ou un client existant
    do{
        k:
        printf("1. Client existant\n");
        printf("2. Nouveau client\n");
        printf("Choix: ");
        scanf("%d", &choix);
    } while(choix != 1 && choix != 2);

    switch (choix)
    {
    case 1:
        printf("ID client (0 pour retour): ");
        scanf("%d", &l.idClient);
        if (l.idClient == 0) {
            printf("Operation annulee\n");
            goto k; // retour au choix client existant ou nouveau client
        }
        // parcourir la liste des clients pour vérifier que l'id existe
        NodeClient *temp = *teteClient;
        int found = 0;
        while (temp) {
            if (temp->data.id == l.idClient) {
                found = 1;
                break;
            }
            temp = temp->suiv;
        }
        if (!found) {
            printf("Client introuvable\n");
            goto k;
        }
        break;
    case 2: {
        NodeClient *nvClient = CreerNode();
        nvClient->suiv = *teteClient;
        if (*teteClient) (*teteClient)->prec = nvClient; // mise à jour du précédent si la liste n'était pas vide
        *teteClient = nvClient; // mise à jour de la tête de liste
        l.idClient = nvClient->data.id; // assignation de l'id du client à la location
        break;
    }
    default:
        break;
    }

    // date avec controle de validité

    printf("Date debut: ");
    scanf("%d %d %d", &l.dateDebut.jour, &l.dateDebut.mois, &l.dateDebut.annee);

    do{
        printf("Date fin: ");
        scanf("%d %d %d", &l.dateFin.jour, &l.dateFin.mois, &l.dateFin.annee);

        if (l.dateFin.annee < l.dateDebut.annee || // date fin doit être après date debut
            (l.dateFin.annee == l.dateDebut.annee && l.dateFin.mois < l.dateDebut.mois) || // même année mais mois fin doit être après mois debut
            (l.dateFin.annee == l.dateDebut.annee && l.dateFin.mois == l.dateDebut.mois && l.dateFin.jour <= l.dateDebut.jour)) { // même année et même mois mais jour fin doit être après jour debut
            printf("Date fin invalide\n");
        } else {
            break;
        }
    } while(1);

    l.prix = 0; // prix sera calculé au retour
    l.statut = 0; // en cours
    l.kmDepart = v->data.kilometrage; // on prend le kilometrage de la voiture au moment de la location

    NodeLocation *nv = malloc(sizeof(NodeLocation)); // allocation mémoire pour la nouvelle location
    nv->data = l; // assignation des données de la location au noeud
    nv->suiv = *tete; // insertion en tête de liste
    nv->prec = NULL; // le nouveau noeud devient la nouvelle tête, donc pas de précédent

    if (*tete) (*tete)->prec = nv; // mise à jour du précédent de l'ancienne tête si la liste n'était pas vide
    *tete = nv; // mise à jour de la tête de liste

    v->data.disponible = 0; // la voiture n'est plus disponible

    printf("Reservation ajoutee\n");

    // Ajouter à l'historique
    char actionVoit[50];
    sprintf(actionVoit, "Location ID %d pour client %d", l.id, l.idClient); // action détaillée pour le retour de la voiture 
    // sprintf: formate une chaîne de caractères avec les détails de la location (distance parcourue et prix) pour l'historique de la voiture
    ajouterHistoriqueVoiture(histVoit, l.matriculeVoiture, actionVoit);

    char actionClient[100];
    sprintf(actionClient, "Reservation voiture %s (ID %d)", l.matriculeVoiture, l.id);
    ajouterHistoriqueClient(histClient, l.idClient, actionClient);
}

void modifierReservation(NodeLocation *tete) {
    int id;
    printf("ID a modifier: ");
    scanf("%d", &id);

    NodeLocation *loc = chercherReservation(tete, id);

    if (loc == NULL) {
        printf("Introuvable\n");
        return;
    }

    printf("Nouvelle date fin: ");
    scanf("%d %d %d",
        &loc->data.dateFin.jour,
        &loc->data.dateFin.mois,
        &loc->data.dateFin.annee);

    printf("Modification OK\n");
}

void annulerReservation(NodeLocation **tete, NodeVoiture *teteVoit) { // annulation = suppression de la location et rendre la voiture disponible à nouveau
    int id;
    printf("ID a supprimer: ");
    scanf("%d", &id);

    NodeLocation *tmp = *tete;

    while (tmp) { // recherche de la location à supprimer
        if (tmp->data.id == id) { // si trouvée

            NodeVoiture *v = chercherVoiture(teteVoit, tmp->data.matriculeVoiture); // chercher la voiture associée à la location pour la rendre disponible à nouveau
            if (v) v->data.disponible = 1; // rendre la voiture disponible à nouveau

            if (tmp->prec) tmp->prec->suiv = tmp->suiv; // mise à jour du suivant du précédent

            else *tete = tmp->suiv; // si c'est le premier noeud, mise à jour de la tête

            if (tmp->suiv) tmp->suiv->prec = tmp->prec; // mise à jour du précédent du suivant

            free(tmp); // libération de la mémoire du noeud supprimé
            printf("Supprimee\n");
            return;
        }
        tmp = tmp->suiv;
    }

    printf("Introuvable\n"); // si on a parcouru toute la liste sans trouver l'id
}

void listeReservations(NodeLocation *tete) {
    if (tete == NULL) {
        printf("Aucune reservation\n");
        return;
    }
    while (tete) {
        if (tete->data.statut == 0) {
            printf("ID:%d | Voiture:%s | Client:%d\n",
                tete->data.id,
                tete->data.matriculeVoiture,
                tete->data.idClient);
        }
        tete = tete->suiv;
    }
}

void afficherReservation(NodeLocation *tete) { // recherche par id et affiche details
    int id;
    printf("ID: ");
    scanf("%d", &id);

    NodeLocation *loc = chercherReservation(tete, id);

    if (loc == NULL) {
        printf("Introuvable\n");
        return;
    }

    printf("Voiture: %s | Client: %d | Prix: %.2f\n",
           loc->data.matriculeVoiture,
           loc->data.idClient,
           loc->data.prix);
}

void retourVoiture(NodeLocation *teteLoc, NodeVoiture *teteVoit, Historique **histVoit, HistoriqueClient **histClient) {

    int id;
    printf("ID reservation: ");
    scanf("%d", &id);

    // chercher réservation
    NodeLocation *loc = chercherReservation(teteLoc, id);

    if (loc == NULL) {
        printf("Reservation introuvable\n");
        return;
    }

    // déjà terminée
    if (loc->data.statut == 1) {
        printf("Voiture deja retournee\n");
        return;
    }

    // chercher voiture
    NodeVoiture *v = chercherVoiture(teteVoit, loc->data.matriculeVoiture);

    if (v == NULL) {
        printf("Voiture introuvable\n");
        return;
    }

    float kmRetour;
    do{
         printf("Kilometrage de retour (kilometrage precedent: %.2f): ", loc->data.kmDepart);
         scanf("%f", &kmRetour);

         if (kmRetour < loc->data.kmDepart) {
             printf("Kilometrage invalide\n");
         } else {
             break;
         }
    } while(1);

    // calcul distance
    float distance = kmRetour - loc->data.kmDepart;

    // calcul prix
    float prix = distance * 0.5;

    // mise à jour voiture
    v->data.kilometrage = kmRetour;
    v->data.disponible = 1;

    // mise à jour location
    loc->data.prix = prix;
    loc->data.statut = 1;

    printf("Distance parcourue: %.2f km\n", distance);
    printf("Prix a payer: %.2f DH\n", prix);

    // Ajouter à l'historique
    char actionVoit[50];
    sprintf(actionVoit, "Retour - Distance %.2f km, Prix %.2f DH", distance, prix);
    ajouterHistoriqueVoiture(histVoit, loc->data.matriculeVoiture, actionVoit);

    char actionClient[100];
    sprintf(actionClient, "Paiement %.2f DH pour voiture %s", prix, loc->data.matriculeVoiture);
    ajouterHistoriqueClient(histClient, loc->data.idClient, actionClient);
}

void afficherToutesReservations(NodeLocation *tete) {
    if (tete == NULL) {
        printf("Aucune reservation\n");
        return;
    }
    while (tete) {
        printf("ID:%d | Voiture:%s | Client:%d | Statut: %s\n",
            tete->data.id,
            tete->data.matriculeVoiture,
            tete->data.idClient,
            tete->data.statut == 0 ? "En cours" : "Terminee");
        tete = tete->suiv;
    }
}

// Fonctions pour l'historique

void ajouterHistoriqueVoiture(Historique **tete, char matricule[], char action[]) {
    Historique *nv = (Historique*)malloc(sizeof(Historique));
    if (nv == NULL) return;
    strcpy(nv->matricule, matricule);
    strcpy(nv->action, action);
    nv->suiv = *tete;
    nv->prec = NULL;
    if (*tete) (*tete)->prec = nv;
    *tete = nv;
}

void ajouterHistoriqueClient(HistoriqueClient **tete, int idClient, char action[]) {
    HistoriqueClient *nv = (HistoriqueClient*)malloc(sizeof(HistoriqueClient));
    if (nv == NULL) return;
    nv->idClient = idClient;
    strcpy(nv->action, action);
    nv->suiv = *tete;
    nv->prec = NULL;
    if (*tete) (*tete)->prec = nv;
    *tete = nv;
}

void afficherHistoriqueVoiture(Historique *tete, char matricule[]) {
    Historique *tmp = tete;
    printf("Historique de location pour la voiture %s:\n", matricule);
    while (tmp) {
        if (strcmp(tmp->matricule, matricule) == 0) {
            printf("- %s\n", tmp->action);
        }
        tmp = tmp->suiv;
    }
}

void afficherHistoriqueClient(HistoriqueClient *tete, int idClient) {
    HistoriqueClient *tmp = tete;
    printf("Historique des locations et paiements pour le client ID %d:\n", idClient);
    while (tmp) {
        if (tmp->idClient == idClient) {
            printf("- %s\n", tmp->action);
        }
        tmp = tmp->suiv;
    }
}