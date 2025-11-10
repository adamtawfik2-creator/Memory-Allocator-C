#include "common.h"
#include "mem.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *mem_realloc(void *ptr, size_t new_size) {
    if (new_size == 0) {
        mem_free(ptr);
        return NULL;
    }
    if (ptr == NULL) {
        return mem_alloc(new_size);
    }

    void *new_ptr = mem_alloc(new_size);
    if (new_ptr == NULL) {
        return NULL; // Échec de l'allocation du nouveau bloc
    }

    // Obtenir la taille actuelle du bloc (à implémenter dans votre gestionnaire de mémoire)
    size_t old_size = mem_get_size(ptr);
    memcpy(new_ptr, ptr, old_size < new_size ? old_size : new_size);
    mem_free(ptr);
    return new_ptr;
}

void test_realloc() {
    size_t initial_size = 1024;
    size_t new_size = 2048;
    mem_init(get_memory_adr(), get_memory_size());

    void *ptr = mem_alloc(initial_size);
    assert(ptr != NULL);
    printf("Allocation réussie: %p, taille %zu\n", ptr, initial_size);

    ptr = mem_realloc(ptr, new_size);
    assert(ptr != NULL);
    printf("Reallocation réussie: %p, nouvelle taille %zu\n", ptr, new_size);

    mem_free(ptr);
    printf("Libération après reallocation réussie.\n");
}

int main(int argc, char *argv[]) {
    printf("Début des tests de reallocation.\n");
    test_realloc();
    printf("Test de reallocation passé avec succès.\n");
    return 0;
}
