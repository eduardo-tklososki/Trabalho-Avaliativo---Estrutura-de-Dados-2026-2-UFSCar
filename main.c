#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "raylib.h"
#include "ui.h"
#include "vector_playlists.h"
#include "list_music.h"

static char *copiar_str(const char *s) {
    size_t len = strlen(s) + 1;
    char *copia = malloc(len);
    if (copia != NULL) {
        memcpy(copia, s, len);
    }
    return copia;
}

static void liberar_catalogo(FaixaInfo *catalogo, int total) {
    if (catalogo == NULL) return;
    for (int i = 0; i < total; i++) {
        free((void *)catalogo[i].titulo);
        free((void *)catalogo[i].artista);
        free((void *)catalogo[i].arquivo);
    }
    free(catalogo);
}

int main(void) {
    if (!DirectoryExists("assets")) {
        fprintf(stderr, "Pasta 'assets' nao encontrada.\n");
        return 1;
    }

    FilePathList files = LoadDirectoryFiles("assets");
    if (files.count == 0) {
        UnloadDirectoryFiles(files);
        fprintf(stderr, "Nenhum arquivo encontrado em 'assets'.\n");
        return 1;
    }

    FaixaInfo *catalogo = malloc((size_t)files.count * sizeof *catalogo);
    if (catalogo == NULL) {
        UnloadDirectoryFiles(files);
        return 1;
    }

    int total_catalogo = 0;
    for (unsigned int i = 0; i < files.count; i++) {
        const char *caminho = files.paths[i];
        if (IsFileExtension(caminho, ".mp3") ||
            IsFileExtension(caminho, ".wav") ||
            IsFileExtension(caminho, ".ogg") ||
            IsFileExtension(caminho, ".flac")) {

            const char *base = GetFileNameWithoutExt(caminho);
            const char *sep = strstr(base, " - ");

            char *titulo = NULL;
            char *artista = NULL;

            if (sep != NULL) {
                size_t tam_t = (size_t)(sep - base);
                titulo = malloc(tam_t + 1);
                if (titulo != NULL) {
                    memcpy(titulo, base, tam_t);
                    titulo[tam_t] = '\0';
                }
                artista = copiar_str(sep + 3);
            } else {
                titulo = copiar_str(base);
                artista = copiar_str("Artista Desconhecido");
            }

            char *arq = copiar_str(caminho);
            if (titulo == NULL || artista == NULL || arq == NULL) {
                free(titulo);
                free(artista);
                free(arq);
                liberar_catalogo(catalogo, total_catalogo);
                UnloadDirectoryFiles(files);
                return 1;
            }

            catalogo[total_catalogo].titulo = titulo;
            catalogo[total_catalogo].artista = artista;
            catalogo[total_catalogo].arquivo = arq;
            total_catalogo++;
        }
    }
    UnloadDirectoryFiles(files);

    if (total_catalogo == 0) {
        free(catalogo);
        fprintf(stderr, "Nenhuma musica (.mp3, .wav, .ogg, .flac) encontrada em 'assets'.\n");
        return 1;
    }

    Vector playlists = vector_create(4);
    if (playlists == NULL) {
        liberar_catalogo(catalogo, total_catalogo);
        return 1;
    }

    List *pl_fav = list_create();
    if (pl_fav == NULL) {
        vector_destroy(playlists);
        liberar_catalogo(catalogo, total_catalogo);
        return 1;
    }
    for (int i = 0; i < total_catalogo && i < 2; i++) {
        list_insert_last(pl_fav, i);
    }
    if (!vector_push_back(playlists, pl_fav, "Favoritas")) {
        list_destroy(pl_fav);
        vector_destroy(playlists);
        liberar_catalogo(catalogo, total_catalogo);
        return 1;
    }

    List *pl_aleatoria = list_create();
    if (pl_aleatoria == NULL) {
        vector_destroy(playlists);
        liberar_catalogo(catalogo, total_catalogo);
        return 1;
    }

    int *indices = malloc((size_t)total_catalogo * sizeof *indices);
    if (indices == NULL) {
        list_destroy(pl_aleatoria);
        vector_destroy(playlists);
        liberar_catalogo(catalogo, total_catalogo);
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
        liberar_catalogo(catalogo, total_catalogo);
        return 1;
    }

    InitWindow(960, 560, "Music Player");
    InitAudioDevice();
    SetTargetFPS(60);

    PlayerState player;
    if (!player_init(&player, playlists, catalogo, total_catalogo)) {
        fprintf(stderr, "Erro ao inicializar o player.\n");
        vector_destroy(playlists);
        liberar_catalogo(catalogo, total_catalogo);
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
    liberar_catalogo(catalogo, total_catalogo);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
