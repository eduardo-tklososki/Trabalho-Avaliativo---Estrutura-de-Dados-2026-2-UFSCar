#ifndef VECTOR_PLAYLISTS_H
#define VECTOR_PLAYLISTS_H

#include <stddef.h>
#include "list_music.h"

typedef struct vector_ *Vector;

Vector vector_create(unsigned capacidade);
void vector_destroy(Vector x);
long int vector_size(Vector x);
int vector_empty(Vector x);
int vector_consult(Vector x, unsigned i, List **val);
int vector_replace(Vector x, unsigned i, List *val, const char *nome);
int vector_push_back(Vector x, List *val, const char *nome);
int vector_pop_back(Vector x);
int vector_name_consult(Vector x, unsigned i, char *nome, size_t max_len);
int vector_remove(Vector x, unsigned i);

#endif
