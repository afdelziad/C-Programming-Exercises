#include<stdio.h>
#include<stdlib.h>

typedef struct Noeud
{
    int val ;
    struct Noeud *Next ;
} Noeud ;

void Affecte_Tab(Noeud* New,int Val)
{
    New->val = Val ;
    New->Next = NULL ;
}

Noeud* Inserer_liste(int T[],int N)
{
    Noeud *Tete = NULL ;
    Noeud *P = NULL ;

    for ( int i = 0 ; i < N ; i++ )
    {
        Noeud *New = malloc(sizeof(Noeud)) ;

        if ( New == NULL )
        {
            printf("Echec d'allocation \n");
            exit(1);
        }

        Affecte_Tab(New,T[i]);

        if ( Tete == NULL )
        {
            Tete = New ;
            P = New ;
        }
        else
        {
            P->Next = New ;
            P = New ;
        }
    }

    return Tete ;
}

int Cherche_Valeur(Noeud *Tete,int Vsearch)
{
    if ( Tete == NULL )
    {
        printf("La list est vide \n");
        return -1 ;
    }
    else
    {
        Noeud* Temp = Tete ;

        while ( Temp != NULL )
        {
            if ( Temp->val == Vsearch )
            {
                return 1 ;
            }

            Temp = Temp->Next ;
        }
    }

    return -1 ;
}

void Afficher_Liste(Noeud *Tete)
{
    if ( Tete == NULL )
    {
        printf("La liste est vide \n");
        exit(1);
    }
    else
    {
        Noeud *Temp = Tete ;

        while ( Temp != NULL )
        {
            printf("%d \t",Temp->val);

            Temp = Temp->Next ;
        }
    }

    printf("\n");
}

void Afficher_Pairs(Noeud *Tete)
{
    if ( Tete == NULL )
    {
        printf("La liste est vide \n");
        exit(1);
    }
    else
    {
        Noeud *Temp = Tete ;

        while ( Temp != NULL )
        {
            if ( Temp->val % 2 == 0 )
            {
                printf("%d \t",Temp->val);
            }
            
            Temp = Temp->Next ;
        }
    }

    printf("\n");
}

void Somme(Noeud *Tete)
{
    int Somme = 0 ;

    if ( Tete == NULL )
    {
        printf("La liste est vide \n");
        exit(1);
    }
    else
    {
        Noeud *Temp = Tete ;

        while ( Temp != NULL )
        {
            Somme += Temp->val ;

            Temp = Temp->Next ;
        }
        
        printf("La somme des elements de la liste est : %d \n",Somme);
    }

}

int Minimum(Noeud *Tete)
{
    if ( Tete == NULL )
    {
        printf("La liste est vide \n");
        exit(1);
    }

    int min = Tete->val ;

    Noeud *Temp = Tete ;

    while ( Temp != NULL )
    {
        if ( Temp->val < min )
        {
            min = Temp->val ;
        }
            
        Temp = Temp->Next ;
    }

    return min ;
}

int Tri(Noeud *Tete)
{
    Noeud *P , *Q ;
    int temp ;

    for ( P = Tete ; P != NULL ; P = P->Next )
    {
        for ( Q = P->Next ; Q != NULL ; Q = Q->Next )
        {
            if ( P->val > Q->val )
            {
                temp = P->val ;
                P->val = Q->val ;
                Q->val = temp ;
            }
        }
    }
    
}

void Fusionner_2_Listes(Noeud *L1,Noeud *L2)
{
    Noeud *Tete = NULL ;
    Noeud *P = NULL ;
    Noeud *Min ;

    while ( L1 != NULL && L2 != NULL )
    {
        if ( L1->val <= L2 ->val )
        {
            Min = L1 ;
            L1 = L1->Next ;
        }
        else
        {
            Min = L2 ;
            L2 = L2->Next ;
        }

        if ( Tete == NULL )
        {
            Tete = Min ;
            P = Min ;
        }
        else
        {
            P->Next = Min ;
            P = Min ;
        }
    }

    Noeud *Reste ;

    if ( L1 != NULL )
    {
        Reste = L1 ;
    }
    else
    {
        Reste = L2 ;
    }
    
    P->Next = Reste ;

    if ( Tete == NULL )
    {
        return Reste ;
    }
    
}

Noeud* Liberer_Liste(Noeud *Tete)
{
    while ( Tete != NULL )
    {
        Noeud *Temp = Tete ;

        Tete = Tete->Next ;

        free(Temp);
    }
    
}

void main()
{
    int N1 ;

    do
    {
        printf("Entrer la taille du tableau : ");
        scanf("%d",&N1);
    } while ( N1 <= 0 );
    
    int *T = malloc(N1*sizeof(int));

    if ( T == NULL )
    {
        printf("Echecs d'allocation \n");
        exit(1);
    }
    
    for ( int i = 0 ; i < N1 ; i++)
    {
        printf("T[%d] : ",i+1);
        scanf("%d",&T[i]);
    }
    
    Noeud *Tete = Inserer_liste(T,N1);

    int Vsearch , result ;

    printf("Entrer la valeur que vous voulez chercher : ");
    scanf("%d",&Vsearch);
 
    result = Cherche_Valeur(Tete,Vsearch);

    if ( result == 1 )
    {
        printf("La valeur %d est trouve \n",Vsearch);
    }
    else
    {
        printf("La valeur %d est introuvable \n",Vsearch);
    }

    printf("Les elements de la liste sont : \n");

    Afficher_Liste(Tete);

    printf("Les nombres pairs present dans la liste sont : \n");

    Afficher_Pairs(Tete);

    Somme(Tete);

    int Min = Minimum(Tete) ;

    printf("Le minimum des elements de la liste est : %d \n",Min);

    int N2 ;

    do
    {
        printf("Entrer la taille du deuxieme tableau : ");
        scanf("%d",&N2);
    } while ( N2 <= 0 );
    
    int *T2 = malloc(N2*sizeof(int)) ;

    if ( T2 == NULL )
    {
        printf("Echecs d'ouverture \n");
        exit(1);
    }
    Noeud *Tete2 = Inserer_liste(T2,N2);

    Tri(Tete);
    Tri(Tete2);

    Noeud *Tete3 = Fusionner(Tete,Tete2);

    printf("La liste fusionnee est : \n");

    Afficher_Liste(Tete3);

    Liberer_Liste(Tete);
    Liberer_Liste(Tete2);
    Liberer_Liste(Tete3);
}