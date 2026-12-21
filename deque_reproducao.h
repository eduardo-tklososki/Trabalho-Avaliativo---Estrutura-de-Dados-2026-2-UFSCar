#ifndef DEQUE_REPRODUCAO_H
#define DEQUE_REPRODUCAO_H

#include "list_music.h"

typedef struct deque_ *Deque;

Deque deque_create(unsigned capacity);
void deque_destroy(Deque d);
void deque_clear(Deque d);

int deque_empty(Deque d);
long int deque_size(Deque d);

int deque_push_front(Deque d, Track m);
int deque_push_back(Deque d, Track m);
int deque_pop_front(Deque d, Track *m);
int deque_pop_back(Deque d, Track *m);
int deque_front(Deque d, Track *m);
int deque_back(Deque d, Track *m);

#endif
