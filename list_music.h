#ifndef LIST_MUSIC_H
#define LIST_MUSIC_H

typedef int Track;
typedef struct list_ List;

List *list_create(void);
void list_destroy(List *l);

int list_empty(const List *l);
int list_consult(const List *l);
int list_first(const List *l, Track *music);
int list_last(const List *l, Track *music);
int list_insert_first(List *l, Track music);
int list_insert_last(List *l, Track music);
int list_remove_first(List *l, Track *music);
int list_remove_last(List *l, Track *music);

int list_skip(const List *l, Track *music);

#endif
