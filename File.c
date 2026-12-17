#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct Produit
{
    int code ;
    char Nom[30] ;
    float Prix ;
    int Quantite ;
}Produit ;

void Saisie_Produit(Produit *P)
{
    printf("Code : ");
    scanf("%d",&P->code);
    getchar();

    printf("Nom : ");
    scanf("%29s",P->Nom);

    printf("Prix : ");
    scanf("%f",&P->Prix);

    printf("Quantite : ");
    scanf("%d",&P->Quantite);
}

void Saisie(Produit *T,int N)
{   
    for ( int i = 0; i < N ; i++)
    {
        printf("-Produit %d-\n",i+1);

        Saisie_Produit(T+i);
    }
    
}

void Sauvegarde(Produit *T,int N)
{
    FILE *F = fopen("Produit.txt","w+");

    if ( F == NULL )
    {
        printf("Erreur d'ouverture \n");
        exit(1);
    }
    
    for ( int i = 0; i < N ; i++)
    {
        fprintf(F,"%d %s %.2f %d \n",(T+i)->code,(T+i)->Nom,(T+i)->Prix,(T+i)->Quantite);
    }
    
    fclose(F);
}

int Compter(Produit *T)
{
    int cpt = 0 ;
    Produit C ;
    
    FILE *F = fopen("Produit.txt","r");
    
    if ( F == NULL )
    {
        printf("Erreur d'ouverture \n");
        exit(1);
    }

    while ( fscanf(F,"%d %29s %.2f %d",&C.code,C.Nom,&C.Prix,&C.Quantite) == 4 )
    {
        cpt++ ;
    }
    
    fclose(F);
    return cpt ;
}

int Rechercher_Produit(Produit *T,int N,int Code_rech)
{
    for ( int i = 0 ; i < N ; i++)
    {
        if ( (T+i)->code == Code_rech )
        {
            return i ;
        }
    }

    return -1 ;
}

float Valeur_Stock(Produit *T,int N)
{
    float Somme = 0 ;

    for ( int i = 0; i < N ; i++)
    {
        Somme +=  (T+i)->Prix * (T+i)->Quantite  ;
    }
    
    return Somme ;
}

void Trier_Prix(Produit *T,int N)
{
    Produit Produit_temp ;

    for ( int i = 0 ; i < N ; i++)
    {
        for ( int j = i+1 ; j < N ; j++)
        {
            if ( (T+i)->Prix < (T+j)->Prix )
            {
                Produit_temp = *(T+i) ;
                *(T+i) = *(T+j) ;
                *(T+j) = Produit_temp ;
            }   
        }
    }
    
}

void rupture(Produit *T,int N)
{
    FILE *Fr = fopen("Rupture.txt","w");

    if ( Fr == NULL )
    {
        printf("Erreur d'allocation \n");
        exit(1);
    }
    

    for ( int i = 0 ; i < N ; i++)
    {
        if ( (T+i)->Quantite == 0 )
        {
            fprintf(Fr,"%d %s %.2f %d \n",(T+i)->code,(T+i)->Nom,(T+i)->Prix,(T+i)->Quantite);
        }
        
    }
    
    fclose(Fr);
}

void Supprimer(Produit *T,int *N,int Code)
{   
    int pos = Rechercher_Produit(T,*N,Code);

    if ( pos == -1 )
    {
        printf("Produit introuvable \n");
        return ;
    }

    for ( int k = pos ; k < *N - 1 ; k++)
    {
        *(T+k) = *(T+k+1) ;   
    }
    
    (*N)--; 
}

int main()
{
    int N ;
    int choix , Code , pos ;

    do
    {
        printf("Entrer le nombre de produits : ");
        scanf("%d",&N);
    } while ( N <= 0 );
    
    Produit *T = malloc(N*sizeof(Produit));

    if ( T == NULL )
    {
        printf("Erreur d'allocation \n");
        exit(1);
    }

    printf("--- Saisie des produits : ---\n");
    Saisie(T,N);
 
    printf("--- Liste des produits : ---\n");
    Affiche(T,N);

    Sauvegarde(T,N);

    printf("\n Entrer le code du produit a rechercher : \n");
    scanf("%d",&Code);

    pos = Rechercher_Produit(T,N,Code);

    if ( pos == -1 )
    {
        printf("Produit in trouvable");
    }
    else
    {
        printf("\n Produit trouve : \n");
        printf("%d %s %.2f %d \n",(T+pos)->code,(T+pos)->Nom,(T+pos)->Prix,(T+pos)->Quantite);
    }
    
    printf("La valeur du stock : %.2f \n",Valeur_Stock(T,N));

    Trier_Prix(T,N);

    printf("\n--- Les produits tries avec ordre decroissant : ---\n");

    Affiche(T,N);

    Rupture(T,N);

    printf("\nLes produits en rupture sont enregistres dans le fichier Rupture.txt \n");

    printf("Entrer le code que vous voulez supprimer : ");
    scanf("%d",&Code);

    Supprimer(T,&N,Code);

    printf("\n--- Liste apres suppression : ---\n");
    Afficher(T,N);

    Sauvegarder(T,N);

    free(T);

    return 0 ;
}

/*
typedef struct Client
{
    int ID ;
    char Nom[25];
    int Age ;
}Client ;

void Saisie_Client(Client *T)
{
    printf("ID : ");
    scanf("%d",&T->ID);
    printf("Nom : ");
    scanf("%24s",T->Nom);
    printf("Age : ");
    scanf("%d",&T->Age);
}

void Saisie(Client *T,int N)
{
    for ( int i = 0 ; i < N ; i++)
    {
        printf("Client : %d \n",i+1);

        Saisie_Client((T+i));
    }
}

void Affiche(Client *T,int N)
{
    for ( int i = 0 ; i < N ; i++)
    {
        printf("%d %s %d \n",(T+i)->ID,(T+i)->Nom,(T+i)->Age);
    }

}

void Sauvegarde(Client *T,int N)
{
    FILE *F = fopen("Clients.txt","a");
    
    if ( F == NULL )
    {
        printf("ERREUR d'ouverture \n");
        exit(1);
    }
    
    for ( int i = 0 ; i < N ; i++)
    {
        fprintf(F,"%d %s %d \n",(T+i)->ID,(T+i)->Nom,(T+i)->Age);
    }
    
    fclose(F);
}

void Lire_Clients(Client *T,int N)
{
    FILE *Fr = fopen("Clients.txt","r");

    if ( Fr == NULL )
    {
        printf("ERREUR d'ouverture \n");
        exit(1);
    }

    Client C ;
    
    while ( fscanf(Fr,"%d %24s %d",&C.ID,C.Nom,&C.Age) == 3 )
    {
        printf("%d %s %d \n",C.ID,C.Nom,C.Age);
    }
    
    fclose(Fr);
}

int Compter_Client(Client *T)
{
    int cpt = 0 ;
    Client C ;

    FILE *Fr = fopen("Clients.txt","r");

    if ( Fr == NULL )
    {
        printf("ERREUR d'ouverture \n");
        exit(1);
    }
    
    while ( fscanf(Fr,"%d %24s %d",&C.ID,C.Nom,&C.Age) == 3 )
    {
        cpt ++ ;
    }
    
    fclose(Fr);

    return cpt ;
}

Client *Charger(char *Clients,int N)
{
    FILE *F = fopen(Clients,"r");

    if ( F == NULL )
    {
        printf("ERREUR d'ouverture \n");
        exit(1);
    }
    
    Client *T = malloc(N*sizeof(Client));

    if ( T == NULL )
    {
        printf("Erreur D'allocation \n");
        exit(1);
    }
    
    for ( int i = 0 ; i < N ; i++)
    {
        fscanf(F,"%d %s %d",&(T+i)->ID,(T+i)->Nom,&(T+i)->Age);
    }
    
    fclose(F);
    return T ;
}

int main()
{
    int N ;

    do
    {
        printf("Entrer le nombre clients : ");
        scanf("%d",&N);
    } while ( N <= 0 );
    

    Client *T = malloc(N*sizeof(Client));

    if ( T == NULL )
    {
        printf("Erreur d'allocation \n");
        return 1 ;
    }
    
    Saisie(T,N);
    
    printf("\n--- Clients saisis ---\n");

    Affiche(T,N);

    Sauvegarde(T,N);

    printf("\n--- Contenu des clients ---\n");
    
    Lire_Clients(T,N);

    int Total = Compter_Client(T) ;

    printf("Le nombre de clients dans le fichier est : %d ",Total);

    Client *Tf = Charger("Clients.txt",N);

    printf("\n--- Clients charges en memoire (%d) ---\n",Total);

    Affiche(Tf,Total);

    free(Tf);

    free(T);
}
*/

void main()
{
    int N ;
    int Code ;
    char Nom[100] ;
    float Prix ;

    FILE *F = fopen("Produits.txt","w");

    if ( F == NULL )
    {
        printf("Erreur d'ouverture \n");
        return ;
    }
    
    printf("Entrer combien de produits voulez-vous entrer : ");
    scanf("%d",&N);

    for ( int i = 0 ; i < N ; i++)
    {
        printf("Code : ");
        scanf("%d",&Code);
        getchar();

        printf("Nom : ");
        fgets(Nom,100,stdin);
        Nom[strspn(Nom,"\n")] == '\0' ;
        
        printf("Prix : ");
        scanf("%f",&Prix);

        fprintf(F,"%d %s %.2f \n",Code,Nom,Prix);
    }

    fclose(F);

    FILE *Fr = fopen("Produits.txt","r");

    if ( Fr == NULL )
    {
        printf("Erreur d'ouverture \n");
        return ;
    }
    
    char L[100];

    while ( fgets(L,100,Fr) != NULL )
    {
        printf("%s",L);
    }
    
    fclose(Fr);
}
