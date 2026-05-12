#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Client
{
  int id;
  char nom[50];
  char prenom[50];
  char telephone[20];
} Client;

typedef struct NodeClient
{
  Client data;
  struct NodeClient *suiv;
  struct NodeClient *prec;
} NodeClient;


// Prototypes
Client CreerClient()
{
  Client X;
  printf("veuillez saisir l'id: ");
  scanf("%d", &X.id);
  fflush(stdin);
  printf("veuillez saisir le nom : ");
  gets(X.nom);
  fflush(stdin);
  printf("veuillez saisir le prenom : ");
  gets(X.prenom);
  fflush(stdin);
  printf("veuillez saisir le numero de telephone : ");
  gets(X.telephone);
  fflush(stdin);
  return X;
}

NodeClient *CreerNode()
{
  NodeClient *b;
  b = (NodeClient *)malloc(1 * sizeof(NodeClient));
  b->data = CreerClient();
  b->suiv = NULL;
  b->prec = NULL;
  return b;
}


NodeClient *AjouterClientDebut(NodeClient *tete)
{
  NodeClient *b;
  b = CreerNode();
  if (tete == NULL)
  {
    tete = b;
    return tete;
  }
  b->suiv = tete;
  tete->prec = b;
  tete = b;
  return tete;
}


NodeClient *AjouterClientMilieuAp(NodeClient *tete, int ident)
{
  NodeClient *b, *temp = tete;
  b = CreerNode();
  if (tete == NULL)
  {
    tete = b;
    return tete;
  }
  while (temp != NULL)
  {
    if (temp->data.id == ident && temp->suiv != NULL)
    {
      b->suiv = temp->suiv;
      b->prec = temp;
      temp->suiv->prec = b;
      temp->suiv = b;
      return tete;
    }
    else if (temp->data.id == ident && temp->suiv == NULL)
    {
      temp->suiv = b;
      b->prec = temp;
      return tete;
    }
    temp = temp->suiv;
  }
  printf("id introuvable\n");
  return tete;
}


NodeClient *AjouterClientMilieuAv(NodeClient *tete, int ident)
{
  NodeClient *b, *temp = tete;
  b = CreerNode();
  if (tete == NULL)
  {
    tete = b;
    return tete;
  }
  if (tete->data.id == ident)
  {
    b->suiv = tete;
    tete->prec = b;
    tete = b;
    return tete;
  }
  while (temp != NULL)
  {
    if (temp->data.id == ident)
    {
      b->suiv = temp;
      b->prec = temp->prec;
      temp->prec->suiv = b;
      temp->prec = b;
      return tete;
    }
    temp = temp->suiv;
  }
  printf("id non trouvee\n");
  return tete;
}

NodeClient *AjouterClientFin(NodeClient *tete)
{
  NodeClient *b, *temp = tete;
  b = CreerNode();
  if (tete == NULL)
  {
    tete = b;
    return tete;
  }
  while (temp->suiv != NULL)
  {
    temp = temp->suiv;
  }
  temp->suiv = b;
  b->prec = temp;
  return tete;
}

NodeClient *SupprimerClientD(NodeClient *tete)
{
  NodeClient *temp = tete;
  if (tete == NULL)
  {
    printf("la liste est vide\n");
    return tete;
  }
  if (tete->suiv == NULL)
  {
    free(tete);
    tete = NULL;
    return tete;
  }
  tete = tete->suiv;
  tete->prec = NULL;
  free(temp);
  return tete;
}

NodeClient *SupprimerClientF(NodeClient *tete)
{
  NodeClient *temp = tete;
  if (tete == NULL)
  {
    printf("la liste est vide\n");
    return tete;
  }
  if (tete->suiv == NULL)
  {
    free(tete);
    tete = NULL;
    return tete;
  }
  while (temp->suiv != NULL)
  {
    temp = temp->suiv;
  }
  temp->prec->suiv = NULL;
  free(temp);
  return tete;
}

NodeClient *SupprimerClientM(NodeClient *tete, int ident)
{
  NodeClient *temp = tete;
  if (tete == NULL)
  {
    printf("la liste est vide\n");
    return tete;
  }
  if (tete->data.id == ident && tete->suiv == NULL)
  {
    free(tete);
    tete = NULL;
    return tete;
  }
  if (tete->data.id == ident && tete->suiv != NULL)
  {
    tete = tete->suiv;
    tete->prec = NULL;
    free(temp);
    return tete;
  }
  while (temp != NULL)
  {
    if (temp->data.id == ident && temp->suiv != NULL)
    {
      temp->prec->suiv = temp->suiv;
      temp->suiv->prec = temp->prec;
      free(temp);
      return tete;
    }
    else if (temp->data.id == ident && temp->suiv == NULL)
    {
      temp->prec->suiv = NULL;
      free(temp);
      return tete;
    }
    temp = temp->suiv;
  }
  printf("id non trovee\n");
  return tete;
}


void ModifierInfos(NodeClient *tete, int identifiant)
{
  NodeClient *temp = tete;
  while (temp != NULL)
  {
    if (temp->data.id == identifiant)
    {
      temp->data = CreerClient();
      return; // pour forcer la sortie
    }
    temp = temp->suiv;
  }
  printf("id non trouvee\n");
  return;
}


void afficher(NodeClient *tete)
{
  NodeClient *temp = tete;
  if (tete == NULL)
  {
    printf("la liste est vide\n");
    return;
  }
  while (temp != NULL)
  {
    printf("\nid: %d, nom: %s, prenom: %s, tel: %s", temp->data.id, temp->data.nom, temp->data.prenom, temp->data.telephone);
    temp = temp->suiv;
  }
  printf("\n\n");
}

void Recherche(NodeClient *tete, int id)
{
  NodeClient *temp = tete;
  while (temp != NULL)
  {
    if (temp->data.id == id)
    {
      printf("le client est trouvee\n");
      return;
    }
    temp = temp->suiv;
  }
  printf("le client est non trouvee\n");
  return;
}


void TrierParNomDec(NodeClient *tete)
{
  NodeClient *temp = tete, *Tmp = tete;
  Client C;
  if (tete == NULL)
  {
    printf("la liste est vide :\n ");
    return;
  }
  Tmp = Tmp->suiv;
  while (temp->suiv != NULL)
  {
    Tmp = temp->suiv;
    while (Tmp != NULL)
    {
      if (strcmp(temp->data.nom, Tmp->data.nom) < 0)
      {
        C = temp->data;
        temp->data = Tmp->data;
        Tmp->data = C;
      }
      Tmp = Tmp->suiv;
    }
    temp = temp->suiv;
  }
}

int Recherche_avec_return(NodeClient *tete, int id)
{
  NodeClient *temp = tete;
  while (temp != NULL)
  {
    if (temp->data.id == id)
    {
      return 1; // le client est trouvee
    }
    temp = temp->suiv;
  }
  return 0; // le client est non trouvee
}