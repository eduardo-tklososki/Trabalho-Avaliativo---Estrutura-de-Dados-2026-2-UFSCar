#ifndef PILHA_HISTORICO_H
#define PILHA_HISTORICO_H

#include "list_music.h"

typedef struct stack_ *Stack;

Stack stack_create(unsigned capacity);
void stack_destroy(Stack x);

int stack_empty(Stack x);
int stack_full(Stack x);
long int stack_size(Stack x);

int stack_push(Stack x, Track musica);
int stack_top(Stack x, Track *musica);
int stack_pop(Stack x, Track *musica);

#endif
