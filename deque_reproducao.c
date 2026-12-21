#include <stdio.h>
#include <stdlib.h>
#include "deque_reproducao.h"

struct deque_ {
    Track *v;
    unsigned head;
    unsigned size;
    unsigned capacity;
};

static unsigned idx(const struct deque_ *d, unsigned i){
    return (d->head + i) % d->capacity;
}

static int resize(Deque d, unsigned new_capacity){
    Track *novo = malloc(new_capacity * sizeof *novo);
    if (novo == NULL) return 0;

    for (unsigned i = 0; i < d->size; i++)
        novo[i] = d->v[idx(d, i)];

    free(d->v);
    d->v = novo;
    d->head = 0;
    d->capacity = new_capacity;
    return 1;
}

static int grow_if_full(Deque d){
    if (d->size < d->capacity) return 1;
    return resize(d, 2 * d->capacity);
}

static void shrink_if_sparse(Deque d){
    if (d->capacity >= 4 && d->size <= d->capacity / 4)
        resize(d, d->capacity / 2);
}

Deque deque_create(unsigned capacity){
    if (capacity == 0) capacity = 1;

    Deque d = malloc(sizeof *d);
    if (d == NULL) return NULL;

    d->v = malloc(capacity * sizeof *d->v);
    if (d->v == NULL){
        free(d);
        return NULL;
    }

    d->head = 0;
    d->size = 0;
    d->capacity = capacity;
    return d;
}

void deque_destroy(Deque d){
    if (d == NULL) return;
    free(d->v);
    free(d);
}

void deque_clear(Deque d){
    if (d == NULL) return;
    d->head = 0;
    d->size = 0;
}

int deque_empty(Deque d){
    return d == NULL || d->size == 0;
}

long int deque_size(Deque d){
    return d == NULL ? 0 : d->size;
}

int deque_push_front(Deque d, Track m){
    if (d == NULL || !grow_if_full(d)) return 0;

    d->head = (d->head + d->capacity - 1) % d->capacity;
    d->v[d->head] = m;
    d->size++;
    return 1;
}

int deque_push_back(Deque d, Track m){
    if (d == NULL || !grow_if_full(d)) return 0;

    d->v[idx(d, d->size)] = m;
    d->size++;
    return 1;
}

int deque_pop_front(Deque d, Track *m){
    if (d == NULL || m == NULL || d->size == 0) return 0;

    *m = d->v[d->head];
    d->head = (d->head + 1) % d->capacity;
    d->size--;
    shrink_if_sparse(d);
    return 1;
}

int deque_pop_back(Deque d, Track *m){
    if (d == NULL || m == NULL || d->size == 0) return 0;

    *m = d->v[idx(d, d->size - 1)];
    d->size--;
    shrink_if_sparse(d);
    return 1;
}

int deque_front(Deque d, Track *m){
    if (d == NULL || m == NULL || d->size == 0) return 0;

    *m = d->v[d->head];
    return 1;
}

int deque_back(Deque d, Track *m){
    if (d == NULL || m == NULL || d->size == 0) return 0;

    *m = d->v[idx(d, d->size - 1)];
    return 1;
}
