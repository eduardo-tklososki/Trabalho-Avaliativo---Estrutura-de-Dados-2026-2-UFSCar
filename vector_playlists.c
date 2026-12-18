#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vector_playlists.h"

typedef struct {
    char name[101];
    int *p;
} playlist;


typedef struct vector_{
	unsigned size;
	unsigned capacity;
	playlist *v;
} *Vector;

static int resize(Vector x, unsigned capacidade){
	playlist *novo = malloc(capacidade * sizeof *novo);
	if (novo == NULL)
		return 1;

	for (unsigned i = 0; i < x->size; i++)
		novo[i] = x->v[i];

	free(x->v);
	x->v = novo;
	x->capacity = capacidade;

	return 0;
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

int vector_consult(Vector x, unsigned i, int **val){
	if (x == NULL || val == NULL || i >= x->size)
		return 1;
	*val = x->v[i].p;
	return 0;
}

int vector_replace(Vector x, unsigned i, int *val, char nome[]){
	if (x == NULL || nome == NULL || i >= x->size)
		return 1;
	x->v[i].p = val;
	strcpy(x->v[i].name, nome);
	return 0;
}

int vector_push_back(Vector x, int *val, char nome[]){
	if (x == NULL || nome == NULL)
		return 1;
	if(x->size == x->capacity)
		if(resize(x, 2*x->capacity))
			return 1;

	x->v[x->size].p = val;
	strcpy(x->v[x->size].name, nome);
    x->size++;

	return 0;
}

int vector_pop_back(Vector x){
	if (x == NULL || x->size == 0)
		return 1;
	x->size--;
	if (x->capacity >= 2 && x->size <= x->capacity/4){
		unsigned nova = x->capacity/2;
		if (nova < 2)
			nova = 2;
		resize(x, nova);
	}

	return 0;
}
	



