#include "common.h"
#include "mem.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#define NB_TESTS 10
#define MAX_ALLOCATION 1024  // Taille maximale pour les tests d'allocation

void test_alloc_free() {
    void *ptrs[NB_TESTS];
    size_t size;

    // Initialisation de la mémoire
    mem_init(get_memory_adr(), get_memory_size());

    // Test d'allocation
    for (int i = 0; i < NB_TESTS; i++) {
        size = (i + 1) * (MAX_ALLOCATION / NB_TESTS); // Augmente la taille à chaque itération
        ptrs[i] = mem_alloc(size);
        assert(ptrs[i] != NULL); // Vérifie que l'allocation a réussi
        fprintf(stderr, "Allocation %d réussie: %p, taille %zu octets\n", i, ptrs[i], size);
    }

    // Test de libération
    for (int i = 0; i < NB_TESTS; i++) {
        mem_free(ptrs[i]); // Libération de la mémoire
        fprintf(stderr, "Libération %d réussie: %p\n", i, ptrs[i]);
    }

    // Vérifiez après libération
    fprintf(stderr, "Tous les blocs ont été libérés.\n");
}

int main(int argc, char *argv[]) {
    fprintf(stderr, "Début des tests de l'allocateur de mémoire personnalisé.\n");
    for (int i = 0; i < NB_TESTS; i++) {
        fprintf(stderr, "Test d'allocation et libération %d...\n", i + 1);
        test_alloc_free();
    }

    printf("Tous les tests sont passés avec succès.\n");
    return 0;
}
