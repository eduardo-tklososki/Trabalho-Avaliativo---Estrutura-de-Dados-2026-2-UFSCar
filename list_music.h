typedef int Music;
typedef struct list_ List;

List *list_create(void);
void list_destroy(List *l);

int list_empty(const List *l);
int list_consult(const List *l);
int list_first(const List *l, Music *music);
int list_last(const List *l, Music *music);
int list_insert_first(List *l, Music music);
int list_insert_last(List *l, Music music);
int list_remove_first(List *l, Music *music);
int list_remove_last(List *l, Music *music);

int list_skip(const List *l, Music *music);