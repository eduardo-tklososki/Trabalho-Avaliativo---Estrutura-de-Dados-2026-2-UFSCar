#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vector_playlists.h"

typedef struct {
    char name[101];
    List *p;
} playlist;


struct vector_{
	unsigned size;
	unsigned capacity;
	playlist *v;
};

static int resize(Vector x, unsigned capacidade){
	playlist *novo = malloc(capacidade * sizeof *novo);
	if (novo == NULL)
		return 0;

	for (unsigned i = 0; i < x->size; i++)
		novo[i] = x->v[i];

	free(x->v);
	x->v = novo;
	x->capacity = capacidade;

	return 1;
}

Vector vector_create(unsigned capacidade){
	if (capacidade == 0)
		capacidade = 1;
	Vector y = malloc(sizeof *y);
	if (y == NULL)
		return NULL;
	y->v = malloc(capacidade * sizeof *(y->v));
	if (y->v == NULL){
		free(y);
		return NULL;
	}
	y->size = 0;
	y->capacity = capacidade;
	return y;
}

void vector_destroy(Vector x){
	if (x != NULL){
        for (int i = 0; i < x->size; i++)
            list_destroy(x->v[i].p);
		free(x->v);
		free(x);
	}
}

long int vector_size(Vector x){
	if (x == NULL)
		return -1;
	return x->size;
}

int vector_empty(Vector x){
	if (x == NULL)
		return -1;
	return x->size == 0;
}

int vector_consult(Vector x, unsigned i, List **val){
	if (x == NULL || val == NULL || i >= x->size)
		return 0;
	*val = x->v[i].p;
	return 1;
}

int vector_replace(Vector x, unsigned i, List *val, const char *nome){
	if (x == NULL || nome == NULL || i >= x->size)
		return 0;
	if (x->v[i].p != val)
    	list_destroy(x->v[i].p);
	x->v[i].p = val;
	snprintf(x->v[i].name, sizeof x->v[i].name, "%s", nome);
	return 1;
}

int vector_push_back(Vector x, List *val, const char *nome){
	if (x == NULL || nome == NULL)
		return 0;
	if(x->size == x->capacity)
		if(!resize(x, 2*x->capacity))
			return 0;

	x->v[x->size].p = val;
	snprintf(x->v[x->size].name, sizeof x->v[x->size].name, "%s", nome);   
	x->size++;

	return 1;
}

int vector_pop_back(Vector x){
	if (x == NULL || x->size == 0)
		return 0;
    list_destroy(x->v[x->size-1].p);
	x->size--;
	if (x->capacity >= 2 && x->size <= x->capacity/4){
		unsigned nova = x->capacity/2;
		if (nova < 2)
			nova = 2;
		if (!resize(x, nova))
            return 0;
	}

	return 1;
}
	
int vector_name_consult(Vector x, unsigned i, char *nome, size_t max_len){
    if (x == NULL || nome == NULL || i >= x->size || max_len == 0)
        return 0;
    snprintf(nome, max_len, "%s", x->v[i].name);
    return 1;
}

int vector_remove(Vector x, unsigned i){
    if (x == NULL || i >= x->size)
        return 0;

    if (x->v[i].p != NULL)
        list_destroy(x->v[i].p);

    for (unsigned j = i; j + 1 < x->size; j++) {
        x->v[j] = x->v[j + 1];
    }

    x->size--;

    if (x->capacity >= 2 && x->size <= x->capacity / 4) {
        unsigned nova = x->capacity / 2;
        if (nova < 2)
            nova = 2;
        if (!resize(x, nova))
            return 0;
    }

    return 1;
}
