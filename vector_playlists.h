#ifndef VECTOR_PLAYLISTS_H
#define VECTOR_PLAYLISTS_H

typedef struct vector_ *Vector;

Vector vector_create(unsigned capacidade);
void vector_destroy(Vector x);
long int vector_size(Vector x);
int vector_empty(Vector x);
int vector_consult(Vector x, unsigned i, int **val);
int vector_replace(Vector x, unsigned i, int *val, char nome[]);
int vector_push_back(Vector x, int *val, char nome[]);
int vector_pop_back(Vector x);

#endif
