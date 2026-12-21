#include <stdio.h>
#include <stdlib.h>
#include "list_music.h"

typedef struct node{
    Track  music;
    struct node *before;
    struct node *after;
} Node;

struct list_ {
    Node *sentinel;
    int size;
};

List *list_create(void){
    List *l = malloc(sizeof *l);
    if(l == NULL) return NULL;

    l->sentinel = malloc(sizeof *l->sentinel);
    if(l->sentinel == NULL){
        free(l);
        return NULL;
    }

    l->sentinel->after = l->sentinel;
    l->sentinel->before = l->sentinel;
    l->size = 0;

    return l;
}

void list_destroy(List *l){
    if(l == NULL) return;
    Node *p = l->sentinel->after;

    while (p != l->sentinel) {
        Node *after = p->after;
        free(p);
        p = after;
    }

    free(l->sentinel);
    free(l);
}

static void connect(Node *a, Node *b){
    a->after = b;
    b->before = a;
}

static void insert_inbetween(Node *a, Node *b, Node *new){
    connect(a, new);
    connect(new, b);
}

static void turn_off(Node *p){
    connect(p->before, p->after);
}

int list_empty(const List *l){
    return l == NULL || l->size == 0;
}

int list_consult(const List *l){
    return l == NULL ? 0 : l->size;
}

int list_first(const List *l, Track *music){
    if (l == NULL || l->size == 0 || music == NULL)
        return 0;
    
    *music = l->sentinel->after->music;
    return 1;
}

int list_last(const List *l, Track *music){
    if (l == NULL || l->size == 0 || music == NULL)
        return 0;

    *music = l->sentinel->before->music;
    return 1;
}

int list_insert_first(List *l, Track music){
    if (l == NULL) return 0;

    Node *new = malloc(sizeof *new);
    if(new == NULL) return 0;

    new->music = music;

    insert_inbetween(l->sentinel, l->sentinel->after, new);
    l->size++;
    return 1;
}

int list_insert_last(List *l, Track music){
    if(l == NULL) return 0;

    Node *new = malloc(sizeof *new);
    if(new == NULL) return 0;

    new->music = music;
    insert_inbetween(l->sentinel->before, l->sentinel, new);
    l->size++;
    
    return 1;

} 

int list_remove_first(List *l, Track *music){
    if(l == NULL || l->size == 0 || music == NULL) return 0;

    Node *p = l->sentinel->after;
    *music = p->music;

    turn_off(p);
    free(p);
    
    l->size--;
    
    return 1;
}

int list_remove_last(List *l, Track *music){
    if(l == NULL || l->size == 0 || music == NULL) return 0;

    Node *p = l->sentinel->before;
    *music = p->music;

    turn_off(p);
    free(p);
    
    l->size--;
    
    return 1;
}

int list_skip(const List *l, Track *music){
    if(l == NULL || l->size <= 1 || music == NULL) return 0;
    return 0;
}
