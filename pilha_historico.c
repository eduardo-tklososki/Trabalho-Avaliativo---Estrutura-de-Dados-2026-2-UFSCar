#include <stdio.h>
#include <stdlib.h>
#include "pilha_historico.h"

struct stack_ {
    unsigned size;
    unsigned capacity;
    Track *v;
};

static int resize(Stack x, unsigned new_capacity) {
    Track *novo = malloc(new_capacity * sizeof *novo);
    if (novo == NULL)
        return 0;

    for (unsigned i = 0; i < x->size; i++)
        novo[i] = x->v[i];

    free(x->v);
    x->v = novo;
    x->capacity = new_capacity;
    return 1;
}

Stack stack_create(unsigned capacity) {
    if (capacity == 0)
        capacity = 1;

    Stack x = malloc(sizeof *x);
    if (x == NULL)
        return NULL;

    x->v = malloc(capacity * sizeof *x->v);
    if (x->v == NULL) {
        free(x);
        return NULL;
    }

    x->size = 0;
    x->capacity = capacity;
    return x;
}

void stack_destroy(Stack x) {
    if (x == NULL)
        return;
    free(x->v);
    free(x);
}

int stack_empty(Stack x) {
    return x == NULL || x->size == 0;
}

int stack_full(Stack x) {
    return x == NULL || x->size == x->capacity;
}

long int stack_size(Stack x) {
    return x == NULL ? 0 : (long int)x->size;
}

int stack_push(Stack x, Track musica) {
    if (x == NULL)
        return 0;

    if (x->size == x->capacity) {
        if (!resize(x, 2 * x->capacity))
            return 0;
    }

    x->v[x->size] = musica;
    x->size++;
    return 1;
}

int stack_top(Stack x, Track *musica) {
    if (x == NULL || musica == NULL || stack_empty(x))
        return 0;

    *musica = x->v[x->size - 1];
    return 1;
}

int stack_pop(Stack x, Track *musica) {
    if (!stack_top(x, musica))
        return 0;

    x->size--;

    if (x->capacity >= 4 && x->size <= x->capacity / 4) {
        resize(x, x->capacity / 2);
    }

    return 1;
}
