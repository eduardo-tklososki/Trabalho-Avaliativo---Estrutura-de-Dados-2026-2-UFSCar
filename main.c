#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#include "ui.h"
#include "vector_playlists.h"
#include "list_music.h"

int main(void) {
    const FaixaInfo catalogo[] = {
        { "Faixa 1", "Artista A", "assets/musica1.mp3" },
        { "Faixa 2", "Artista B", "assets/musica2.mp3" },
        { "Faixa 3", "Artista C", "assets/musica3.wav" },
        { "Faixa 4", "Artista D", "assets/musica4.ogg" }
    };
    int total_catalogo = (int)(sizeof(catalogo) / sizeof(catalogo));

    Vector playlists = vector_create(4);
    if (playlists == NULL) {
        fprintf(stderr, "Erro ao criar vetor de playlists.\n");
        return 1;
    }

    List *pl_fav = list_create();
    if (pl_fav == NULL) {
        vector_destroy(playlists);
        return 1;
    }
    list_insert_last(pl_fav, 0);
    list_insert_last(pl_fav, 2);
    if (!vector_push_back(playlists, pl_fav, "Favoritas")) {
        list_destroy(pl_fav);
        vector_destroy(playlists);
        return 1;
    }

    List *pl_aleatoria = list_create();
    if (pl_aleatoria == NULL) {
        vector_destroy(playlists);
        return 1;
    }

    int *indices = malloc((size_t)total_catalogo * sizeof *indices);
    if (indices == NULL) {
        list_destroy(pl_aleatoria);
        vector_destroy(playlists);
        return 1;
    }

    for (int i = 0; i < total_catalogo; i++) {
        indices[i] = i;
    }

    srand((unsigned)time(NULL));
    for (int i = total_catalogo - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = indices[i];
        indices[i] = indices[j];
        indices[j] = tmp;
    }

    for (int i = 0; i < total_catalogo; i++) {
        list_insert_last(pl_aleatoria, indices[i]);
    }
    free(indices);

    if (!vector_push_back(playlists, pl_aleatoria, "Tocar Todas")) {
        list_destroy(pl_aleatoria);
        vector_destroy(playlists);
        return 1;
    }

    InitWindow(960, 560, "Music Player");
    InitAudioDevice();
    SetTargetFPS(60);

    PlayerState player;
    if (!player_init(&player, playlists, catalogo, total_catalogo)) {
        fprintf(stderr, "Erro ao inicializar o player.\n");
        vector_destroy(playlists);
        CloseAudioDevice();
        CloseWindow();
        return 1;
    }

    while (!WindowShouldClose()) {
        player_update(&player);

        BeginDrawing();
        player_draw(&player);
        EndDrawing();
    }

    player_destroy(&player);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
