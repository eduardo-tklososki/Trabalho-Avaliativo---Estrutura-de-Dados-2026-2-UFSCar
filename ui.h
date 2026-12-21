#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "vector_playlists.h"
#include "list_music.h"
#include "deque_reproducao.h"
#include "pilha_historico.h"

typedef struct {
    const char *titulo;
    const char *artista;
    const char *arquivo;
} FaixaInfo;

typedef struct {
    Vector playlists;
    Deque fila;
    Stack historico;
    const FaixaInfo *catalogo;
    int total_catalogo;
    int playlist_atual;
    Track faixa_atual;
    Music stream;
    bool stream_ativo;
    bool tocando;
    float volume;
    bool criando_playlist;
    char nova_pl_nome[101];
    int nova_pl_len;
    bool *nova_pl_selecionadas;
} PlayerState;

int player_init(PlayerState *p, Vector playlists, const FaixaInfo *catalogo, int total_catalogo);
void player_update(PlayerState *p);
void player_draw(const PlayerState *p);
void player_destroy(PlayerState *p);

#endif
