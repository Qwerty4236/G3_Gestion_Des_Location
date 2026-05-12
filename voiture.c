#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Voiture
{
    char marque[50];
    char matricule[20];
    float kilometrage;
    int disponible;

} Voiture;

typedef struct NodeVoiture
{
    Voiture data;
    struct NodeVoiture *suiv;
    struct NodeVoiture *prec;

} NodeVoiture;

// Prototypes
NodeVoiture* creerNoeud(Voiture v)
{
    NodeVoiture *nv;

    nv = (NodeVoiture*)malloc(sizeof(NodeVoiture));

    if(nv == NULL)
    {
        return NULL;
    }

    nv->data = v;
    nv->suiv = NULL;
    nv->prec = NULL;

    return nv;
}

void ajouterVoiture(NodeVoiture **tete, Voiture v){
    NodeVoiture *nv;
    NodeVoiture *tmp;

    nv = creerNoeud(v);

    if(nv == NULL)
    {
        return;
    }

    if(*tete == NULL)
    {
        *tete = nv;
    }
    else
    {
        tmp = *tete;

        while(tmp->suiv != NULL)
        {
            tmp = tmp->suiv;
        }

        tmp->suiv = nv;
        nv->prec = tmp;
    }
}

NodeVoiture* chercherVoiture(NodeVoiture *tete, char matricule[])
{
    NodeVoiture *tmp;

    tmp = tete;

    while(tmp != NULL)
    {
        if(strcmp(tmp->data.matricule, matricule) == 0)
        {
            return tmp;
        }

        tmp = tmp->suiv;
    }

    return NULL;
}

int modifierVoiture(NodeVoiture *tete, char matricule[], Voiture nvVoiture)
{
    NodeVoiture *tmp;

    tmp = chercherVoiture(tete, matricule);

    if(tmp == NULL)
    {
        return 0;
    }

    tmp->data = nvVoiture;

    return 1;
}


int supprimerVoiture(NodeVoiture **tete, char matricule[])
{
    NodeVoiture *tmp;

    tmp = chercherVoiture(*tete, matricule);

    if(tmp == NULL)
    {
        return 0;
    }

    /* Cas premier noeud */
    if(tmp->prec == NULL)
    {
        *tete = tmp->suiv;

        if(*tete != NULL)
        {
            (*tete)->prec = NULL;
        }
    }
    else
    {
        tmp->prec->suiv = tmp->suiv;

        if(tmp->suiv != NULL)
        {
            tmp->suiv->prec = tmp->prec;
        }
    }

    free(tmp);

    return 1;
}
void listeVoitures(NodeVoiture *tete)
{
    NodeVoiture *tmp;

    tmp = tete;

    while(tmp != NULL)
    {
        printf("Marque : %s\n", tmp->data.marque);
        printf("Matricule : %s\n", tmp->data.matricule);
        printf("Kilometrage : %.2f\n", tmp->data.kilometrage);
        printf("Disponibilite : %d\n", tmp->data.disponible);

        printf("-------------------\n");

        tmp = tmp->suiv;
    }
}

void listeVoituresDisponibles(NodeVoiture *tete)
{
    NodeVoiture *tmp;

    tmp = tete;

    while(tmp != NULL)
    {
        if(tmp->data.disponible == 1)
        {
            printf("Marque : %s\n", tmp->data.marque);
            printf("Matricule : %s\n", tmp->data.matricule);
            printf("Kilometrage : %.2f\n", tmp->data.kilometrage);

            printf("-------------------\n");
        }

        tmp = tmp->suiv;
    }
}