#include <stdio.h>
#include <stdlib.h>

#include "pilha_historico.h"

typedef struct stack_ *Stack{
    unsigned size;
    unsigned capacity;
    int *v;
}

Stack stack_create(unsigned capacity){
    if (capacity == 0) return NULL;
    Stack x = malloc(sizeof *x);
    if (x == NULL) return NULL;
    x->v = malloc(capacity * sizeof *x->v);
    if (x->v == NULL) {
        free(x);
        return NULL;
    }
    x->size = 0;
    x->capacity = capacity;
    return x;
}

void stack_destroy(Stack x){
    if (x != NULL) {
    free(x->v);
    free(x);
    }
}

int stack_empty(Stack x){
    return x == NULL || x->size == 0;
}

int stack_full(Stack x){
    return x == NULL || x->size == x->capacity;
}

long int stack_size(Stack x){
    return x == NULL ? 0 : x->size;
}

int stack_push(Stack x, int musica){
    if (x == NULL || stack_full(x)) return 0;
    x->v[x->size] = musica;
    x->size++;
    return 1;

}

nt stack_top(Stack x, int *musica){
    if (x == NULL || musica == NULL || stack_empty(x)) return 0;
    *musica = x->v[x->size-1];
    return 1;
}


int stack_pop(Stack x, int *musica){
    if (!stack_top(x, musica)) return 0;
    x->size--;
    return 1;
}

}
