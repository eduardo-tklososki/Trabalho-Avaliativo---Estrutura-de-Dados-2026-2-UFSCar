#ifndef PILHA_HISTORICO_H
#define PILHA_HISTORICO_H

typedef struct stack_ *Stack;

Stack stack_create(unsigned capacity);
void stack_destroy(Stack x);
int stack_empty(Stack x);
int stack_full(Stack x);
long int stack_size(Stack x);
int stack_push(Stack x, int *musica);
int stack_pop(Stack x, int *musica);
int stack_pop(Stack x, int *musica);

#endif

