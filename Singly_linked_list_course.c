#include<stdio.h>
#include<stdlib.h>

typedef struct Noeud
{
    float Note ;
    struct Noeud *Next ;
}Noeud ;

Noeud* Creer_Noeud(float Val)
{
    Noeud *New = malloc(sizeof(Noeud));

    if ( New == NULL )
    {
        printf("Echec d'allocation \n");
        exit(1);
    }
    
    New->Note = Val ;
    New->Next = NULL ;

    return New ;
}

Noeud* Insert_Debut(Noeud *Tete,float Val)
{
    Noeud *New = Creer_Noeud(Val);

    New->Next = Tete ;

    return New ;
}

Noeud* Insert_Fin(Noeud *Tete,float Val)
{
    Noeud *New = Creer_Noeud(Val);

    if ( Tete == NULL )
    {
        printf("La liste est vide \n");

        Tete = New ;
    }
    else
    {
        Noeud *Temp = Tete ;

        while ( Temp->Next != NULL )
        {
            Temp = Temp->Next ; 
        }
        
        Temp->Next = New ;
    }

    return Tete ;
}

Noeud* Insert_Avant(Noeud *Tete,float val,float Vsearch)
{
    if ( Tete == NULL )
    {
        printf("La tete est vide \n"); //on peut inserer
    }
    else if ( Tete->Note == Vsearch )
    {
        Tete = Insert_Debut(Tete,val);
    }
    else
    {
        Noeud *Stock = Tete ;
        Noeud *Temp = Tete->Next ;

        while ( Temp != NULL && Temp->Note != Vsearch )
        {
            Stock = Temp ; // sauvegarder l'adresse d'avant avant de passer a la suivante
            Temp = Temp->Next ;
        }
        
        if ( Temp == NULL )
        {
            printf("Valeur introuvable \n");
        }
        else // Vsearch se trouve dans le noeud pointe par Temp 
        {
            Noeud *New = Creer_Noeud(val);

            Stock->Next = New ;
            New->Next = Temp ;
        }
    }

    return Tete ;
}

Noeud* Insert_Apres(Noeud *Tete,float val,float Vsearch)
{
    if ( Tete == NULL )
    {
        printf("La liste est vide \n");
    }
    
    Noeud *Temp = Tete ;

    while ( Temp != NULL && Temp->Note != Vsearch )
    {
        Temp = Temp->Next ;
    }
    
    if ( Temp == NULL )
    {
        printf("Valeur introuvable \n");
    }
    else //Vsearch se trouve dans le noeud par Temp
    {
        Noeud *New = Creer_Noeud(val) ;
        New->Next = Temp->Next ;
        Temp->Next = New ;
    }

    return Tete ;
}

Noeud* Supprime_Debut(Noeud *Tete)
{
    if ( Tete != NULL ) // si la liste n'est pas vide
    {
        Noeud *Temp = Tete ;
        Tete = Tete->Next ;

        free(Temp) ;
    }
    
    return Tete ;
}

Noeud* Supprime_Fin(Noeud *Tete)
{
    if ( Tete != NULL )
    {
        if ( Tete->Next == NULL )
        {
            free(Tete);
            Tete = NULL ;
        }

        else
        {
            Noeud *Temp = Tete , *Stock ;

            while ( Temp->Next != NULL )
            {
                Stock = Temp ;
                Temp = Temp->Next ;
            }

            Stock->Next = NULL ;
            free(Temp) ;
        }
    }

    return Tete ;   
}

Noeud* Supprimer_Dedans(Noeud *Tete,float Val)
{
    if ( Tete != NULL )
    {
       Noeud *temp=Tete;

       if ( Tete->Note == Val )
       {
            Tete = Tete->Next ;

            free(temp) ;
       }
       else
       {
            Noeud*Stock;
            
            while (temp!=NULL && temp->Note!=Val)
            {
                Stock=temp;
                temp=temp->Next;
            }
        
            if(temp!=NULL)
            {
                Stock->Next=temp->Next;
                free(temp);
            }
            else
            {
                printf("valeur introuvable\n");
            }
       }
    }
    
    return Tete;
}
