/* On inclut l'interface publique */
#include "mem.h"
/* ainsi que les détails d'implémentation locaux */
#include "common.h"

#include <assert.h>
#include <stddef.h>
#include <string.h>

/* Définition de l'alignement recherché
 * Avec gcc, on peut utiliser __BIGGEST_ALIGNMENT__
 * sinon, on utilise 16 qui conviendra aux plateformes qu'on cible
 */
#ifdef __BIGGEST_ALIGNMENT__
#define ALIGNMENT __BIGGEST_ALIGNMENT__
#else
#define ALIGNMENT 16
#endif

#define MAX_ADDRESSES 1024  // Nombre maximum d'adresses à suivre

void *address_tracker[MAX_ADDRESSES];
size_t tracker_count = 0;

/* structure placée au début de la zone de l'allocateur

   Elle contient toutes les variables globales nécessaires au
   fonctionnement de l'allocateur

   Elle peut bien évidemment être complétée
*/
struct allocator_header {
    size_t memory_size;
    mem_fit_function_t *fit;
    struct fb *first;
};

/* La seule variable globale autorisée
 * On trouve à cette adresse le début de la zone à gérer
 * (et une structure 'struct allocator_header)
 */
static void *memory_addr;

static inline void *get_system_memory_addr() {
    return memory_addr;
}

static inline struct allocator_header *get_header() {
    struct allocator_header *h;
    h = get_system_memory_addr();
    return h;
}

static inline size_t get_system_memory_size() {
    return get_header()->memory_size;
}

struct fb {
    // Taille, entête compris
    size_t size;
    struct fb *next;
       /* ... */
};






void mem_init(void *mem, size_t taille) {
    memory_addr = mem;
    /* On vérifie qu'on a bien enregistré les infos et qu'on
     * sera capable de les récupérer par la suite
     */
     
    assert(mem == get_system_memory_addr());
    struct allocator_header *header = get_header();//récupérer l'entête
    header->memory_size = taille;
    assert(taille == get_system_memory_size());
    header->fit = mem_fit_first;
    struct fb *first = (struct fb *)(mem + sizeof(struct allocator_header));
    first->size =taille-sizeof(struct allocator_header);
    first->next=NULL;
    header->first=first;
    /* ... */

    /* On enregistre une fonction de recherche par défaut */
    mem_fit(&mem_fit_first);
}

void mem_show(void (*print)(void *zone, size_t size, int free)) {
    // Obtenir l'entête global de l'allocateur
    struct allocator_header *header = get_header();
    struct fb *first =header->first;
    struct fb * cursf=first;
    void *cursb=(char*)header +sizeof(struct allocator_header);//curseur pour parcourir la mémoire
    while (cursb!=NULL && (size_t)cursb<(size_t)(get_memory_adr()+get_memory_size())){
        if(cursb==cursf){
            print((void*)cursb,((struct fb *) cursb)->size,1);
            cursb=cursb+cursf->size;
            cursf=cursf->next;
        }
        else {
            print((void*)cursb,((struct ob*)(cursb))->size, 0);
            cursb=((struct ob*)(cursb))->size+cursb;
        }

    }
}


void mem_fit(mem_fit_function_t *f) {
    get_header()->fit=f;
}

//on ajoute l'adresse lors d'une allocation de mémoire
void add_address(void *addr) {
    if (tracker_count < MAX_ADDRESSES) {
        address_tracker[tracker_count++] = addr;
        // Affichage pour le débogage
        
    } else {
        // Affichage d'une erreur si le tableau est plein
        printf("Error: address tracker is full!\n");
    }
}
void *mem_alloc(size_t taille) {
    if(taille<=0) return NULL;
    //le block occupé qu il faut le deplacer et le renvoyer à la fin
    struct ob* allouefinal;
    
    /*on ajoute la taille a la taille de la structure usedblock */
    taille=taille+sizeof(struct ob);
    if(taille<sizeof(struct fb)){
        taille=sizeof(struct fb);
    }
    
    taille =(taille+(ALIGNMENT-1))&~(ALIGNMENT-1);
    struct allocator_header *header = get_header();
    /*notre but est de rechercher un bloc libre (fb) disponible a etre alloué: fit first
    puisqu on a initiale la memeoir a fit first*/
    mem_fit_function_t* mem_fit=header ->fit;
    struct fb* alloue=mem_fit((header->first),taille);
    struct fb* parcour=header->first;
    /*verification la presence un bloc libre */
    if(alloue!=NULL && taille>0){
        /*on verifie si on a la possibilite de crée un bloc libre a la suite d un bloc alloué*/
        if((size_t)((char*)alloue+taille)<(size_t)(get_memory_adr()+get_memory_size())){
          if(alloue->size!=taille){
          struct fb* ajout=(struct fb*)((char*)alloue+taille);
          ajout->next=alloue->next;
          ajout->size=alloue->size-taille;
          if(alloue!=parcour){
            while(parcour->next!=alloue){
                parcour=parcour->next;
            }
            parcour->next=ajout;
          }
          /*si le bloc alloué était le 1er bloc libre , donc on change premier bloc libre au prochain*/
          if(alloue==(header->first)){
            header->first=ajout;
          }
        }
        else{
            if(parcour!=alloue){
            while (parcour->next!=alloue){
                parcour=parcour->next;
            }
            parcour->next=alloue->next;

          }
          /*si le bloc alloué était le 1er bloc libre , donc on change premier bloc libre au prochain*/
            if(alloue ==header->first){
                header->first=alloue->next;
          }
            allouefinal=((void*)alloue);
            allouefinal->size=alloue->size;
        }
        }

    else{
        if (parcour!=alloue) {
				while (parcour->next!=alloue) {
					parcour=parcour->next;
				}
				parcour->next=alloue->next;
			}
		}
		/*on modifie la bloc libre en bloc occupe qu il faut renvoyer */
	allouefinal=(void *)alloue;
	allouefinal->size=taille;

    }
    else {return NULL;}

    add_address((void*)allouefinal);//ajouter l adresse au tableau
    return allouefinal ;

    }    



//fusion du bloc avec le bloc libre précedent 
/*void fusion(void *mem,struct fb* freeb,struct fb* freeprevious,struct fb* parcour){

   if((size_t)(((struct fb*)mem)->size+mem)==(size_t)(freeb->next)){
    ((struct fb*)mem)->size=((struct fb*)mem)->size+(freeb->next)->size;
    ((struct fb*)mem)->next=(freeb->next)->next;
   }
   else if((size_t)(((struct fb*)mem)->size+mem)==(size_t)freeb){
    ((struct fb*)mem)->size=((struct fb*)mem)->size+freeb->size;
    ((struct fb*)mem)->next=freeb->next;
   }
   if (freeb == parcour){
    freeb->next=((struct fb*)mem)->next;
    freeb->size+=((struct fb*)mem)->size;
   }
   else if (freeprevious !=NULL){
    freeprevious->next=mem;
   }
    if((size_t)mem<(size_t)(get_header()->first)){
        get_header()->first=mem;
    }
}*/


//lorsqu on libere le bloc , on l'enleve du tableau
int remove_address(void *addr) {
    for (size_t i = 0; i < tracker_count; i++) {
        if (address_tracker[i] == addr) {
            address_tracker[i] = address_tracker[--tracker_count];  // Remplacer par le dernier élément
            
            return 1;
        }
    }
    printf("Error: address not found: %p\n", addr);
    return 0;
}
//cette fonction verifie si le bloc est déja allouée
int existed(void*addr){for (size_t i = 0; i < tracker_count; i++) {
        if (address_tracker[i] == addr) {
            return 1;
        }
    }
    return 0;
    
}
int is_allocated(void *addr) {
    struct allocator_header *header = get_header(); // Obtenir l'entête de l'allocateur
    void *current = (char*)header + sizeof(struct allocator_header); // Adresse du premier bloc (libre ou occupé)
    struct fb *free_block = header->first; // Premier bloc libre

    while ((size_t)current < (size_t)memory_addr + header->memory_size) {
        // Vérifiez si l'adresse actuelle est celle d'un bloc libre
        if (current == free_block) {
            if (free_block->next) {
                current = (char*)free_block->next; // Passer au prochain bloc libre
                free_block = free_block->next; // Mettre à jour le bloc libre actuel
            } else {
                // Plus de blocs libres, sauter à la fin de la mémoire
                current = (char*)memory_addr + header->memory_size;
            }
        } else {
            // Bloc occupé, vérifier si c'est l'adresse que nous recherchons
            if (addr == current) {
                return 1; // L'adresse est un bloc occupé
            }
            // Passer au bloc suivant en utilisant la taille enregistrée dans le bloc occupé
            current = (char*)current + ((struct ob*)current)->size;
        }
    }
    return 0; // Aucun bloc occupé correspondant à l'adresse n'a été trouvé
}


void mem_free(void *mem) {
    //pour eviter les bugs de libération dans notre memshell , on verifie si la memeoire qu'on veut libérer est déja alloué
    if(remove_address(mem) ==0){
        return;
        }
    /*if(existed(mem) ==0){
        return;
        }*///on utilisse pour tester test_ls (avec make test_ls)
    struct fb* first =get_header()->first;
    struct fb* freeb =first;//free block
    struct fb* freeprevious=NULL;//block free previous
    void* parcour =(char*)get_header() + sizeof(struct allocator_header);
    //on verifie si notre parcour a atteint l adresse alloué
    if(mem==parcour){
        //on traite le premier cas :si le premier bloc de l adresse est alloue 
        //1:si les deux blocs ont la meme taille on les concaten en un seul bloc
        if(parcour+((struct ob*)parcour)->size==first){
            ((struct fb*)parcour)->next=first->next;
            ((struct fb*)parcour)->size=first->size+((struct ob*) parcour)->size;
    
        }
        else {((struct fb*)parcour)->next=first;
            ((struct fb*)parcour)->size=((struct ob*) parcour)->size;
        }
        get_header()->first=parcour;
    }
    else {
        //on parcours maintenat les blocs jusqu a atteindre mem 
        while(parcour !=NULL && parcour +((struct ob*)(parcour))->size !=mem){
            if(parcour==freeb){
                parcour=((struct ob *)parcour)->size+parcour;
                freeprevious=freeb;
                freeb=freeb->next;
            }
            else{parcour=parcour+((struct ob*)parcour)->size;}
        }

        //on tronsforme le bloc alloué en un bloc libre
        if(((size_t)mem)>(size_t)(freeb)){
            ((struct fb*)mem)->next=freeb->next;

        }
        else{
            ((struct fb*)mem)->next=freeb;
        }
        ((struct fb*)mem)->size=((struct ob*)mem)->size;
        // Tente de fusionner le bloc libéré avec les blocs libres adjacents si possible.
         if((size_t)(((struct fb*)mem)->size+mem)==(size_t)(freeb->next)){
        ((struct fb*)mem)->size=((struct fb*)mem)->size+(freeb->next)->size;
        ((struct fb*)mem)->next=(freeb->next)->next;
        }
        else if((size_t)(((struct fb*)mem)->size+mem)==(size_t)freeb){
            ((struct fb*)mem)->size=((struct fb*)mem)->size+freeb->size;
            ((struct fb*)mem)->next=freeb->next;
                }
        if (freeb == parcour){
        freeb->next=((struct fb*)mem)->next;
        freeb->size+=((struct fb*)mem)->size;
        }
        else if (freeprevious !=NULL){
        freeprevious->next=mem;
        }
        // Si le bloc libéré est maintenant le premier bloc libre, met à jour le pointeur du premier bloc libre.
        if((size_t)mem<(size_t)(get_header()->first)){
            get_header()->first=mem;
        }
    }

}

struct fb *mem_fit_first(struct fb *list, size_t size) {
    struct fb * fl=list;
	while (fl!=NULL) {
		if (fl->size >= size) {
			return fl;
		}
		fl=fl->next;
	}
	return fl;
}

/* Fonction à faire dans un second temps
 * - utilisée par realloc() dans malloc_stub.c
 * - nécessaire pour remplacer l'allocateur de la libc
 * - donc nécessaire pour 'make test_ls'
 * Lire malloc_stub.c pour comprendre son utilisation
 * (ou en discuter avec l'enseignant)
 */
size_t mem_get_size(void *zone) {
   if(zone == NULL)
		return 0;
	struct ob *occupied_zone = (struct ob *)zone;
	return occupied_zone->size;
}

/* Fonctions facultatives
 * autres stratégies d'allocation
 */
struct fb *mem_fit_best(struct fb *list, size_t size) {
   struct fb* prev = list;
	struct fb* retour = NULL;

	size_t diff = get_system_memory_size();	//diff = la taille maximum possible pour trouver le minimum
	if(prev->size >= size){	//Si la première zone libre a une taille suffisante pour l'allocation
		diff = prev->size - size;														
		retour= prev;
	}																				
	while(prev->next){//Tant que prev-> next n'est pas null
		prev = prev->next;
		if(prev->size >= size && prev->size - size <= diff){// Si prev a une taille suffisante pour l'allocation et plus proche 
			diff = prev->size - size;
			retour = prev;
		}
	}
	return retour;

}

/*la fonction mem_fit worst renvoie le bloc libre dont la taille est le plus élpignée de celle de la taille demandée
on assure de choisir la zone z telle que taille(z)-tailleZone soit maximal au contraire de mem_fit _best.
Lorssqu'on veut libérer une zone , celle-ci est réinsérée dans la liste et fusionnée.*/

struct fb *mem_fit_worst(struct fb *list, size_t size) {
    struct fb * Wf=list;
	struct fb * memFit=NULL;
	while (Wf!=NULL) {
		if (Wf->size >= size) {
			if (memFit==NULL || (memFit->size-size < Wf->size-size)) {
				memFit=Wf;
			}
		}
		Wf=Wf->next;
	}
	return memFit;
}

