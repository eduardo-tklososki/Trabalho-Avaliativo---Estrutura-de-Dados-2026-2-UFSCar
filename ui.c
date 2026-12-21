#include "ui.h"
#include <stdio.h>
#include <stddef.h>

static bool clicou(Rectangle area, Vector2 mouse) {
    return CheckCollisionPointRec(mouse, area) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static void limpar_stream(PlayerState *p) {
    if (p->stream_ativo) {
        StopMusicStream(p->stream);
        UnloadMusicStream(p->stream);
        p->stream_ativo = false;
    }
    p->tocando = false;
}

static void tocar_faixa(PlayerState *p, int id) {
    if (id < 0 || id >= p->total_catalogo) return;

    limpar_stream(p);

    p->faixa_atual = id;
    p->stream = LoadMusicStream(p->catalogo[id].arquivo);

    if (p->stream.frameCount > 0) {
        p->stream_ativo = true;
        SetMusicVolume(p->stream, p->volume);
        PlayMusicStream(p->stream);
        p->tocando = true;
    }
}

static void proxima_faixa(PlayerState *p) {
    Track prox;
    if (!deque_empty(p->fila) && deque_pop_front(p->fila, &prox)) {
        if (p->faixa_atual != -1 && !stack_full(p->historico)) {
            stack_push(p->historico, p->faixa_atual);
        }
        tocar_faixa(p, prox);
    } else {
        limpar_stream(p);
        p->faixa_atual = -1;
    }
}

static void faixa_anterior(PlayerState *p) {
    int ant;
    if (!stack_empty(p->historico) && stack_pop(p->historico, &ant)) {
        if (p->faixa_atual != -1) {
            deque_push_front(p->fila, p->faixa_atual);
        }
        tocar_faixa(p, ant);
    }
}

static void alternar_pause(PlayerState *p) {
    if (!p->stream_ativo) {
        if (!deque_empty(p->fila)) {
            proxima_faixa(p);
        }
        return;
    }

    if (p->tocando) {
        PauseMusicStream(p->stream);
        p->tocando = false;
    } else {
        ResumeMusicStream(p->stream);
        p->tocando = true;
    }
}

static void carregar_playlist(PlayerState *p, unsigned indice) {
    List *lista = NULL;
    if (!vector_consult(p->playlists, indice, &lista) || lista == NULL) return;

    p->playlist_atual = (int)indice;
    deque_clear(p->fila);

    int qtd = list_consult(lista);
    for (int i = 0; i < qtd; i++) {
        Track t;
        if (list_remove_first(lista, &t)) {
            deque_push_back(p->fila, t);
            list_insert_last(lista, t);
        }
    }

    proxima_faixa(p);
}

static void formata_tempo(float seg, char *buf, int tam) {
    if (seg < 0) seg = 0;
    int s = (int)seg;
    snprintf(buf, tam, "%02d:%02d", s / 60, s % 60);
}

int player_init(PlayerState *p, Vector playlists, const FaixaInfo *catalogo, int total_catalogo) {
    if (p == NULL || playlists == NULL || catalogo == NULL || total_catalogo <= 0) return 0;

    p->playlists = playlists;
    p->fila = deque_create(16);
    p->historico = stack_create(64);

    if (p->fila == NULL || p->historico == NULL) {
        deque_destroy(p->fila);
        stack_destroy(p->historico);
        return 0;
    }

    p->catalogo = catalogo;
    p->total_catalogo = total_catalogo;
    p->playlist_atual = -1;
    p->faixa_atual = -1;
    p->stream_ativo = false;
    p->tocando = false;
    p->volume = 0.8f;

    return 1;
}

void player_update(PlayerState *p) {
    if (p == NULL) return;

    Vector2 mouse = GetMousePosition();

    if (p->stream_ativo) {
        UpdateMusicStream(p->stream);
        float tocado = GetMusicTimePlayed(p->stream);
        float total = GetMusicTimeLength(p->stream);

        if (p->tocando && total > 0.0f && tocado >= total - 0.1f) {
            proxima_faixa(p);
        }
    }

    long int total_pl = vector_size(p->playlists);
    for (long int i = 0; i < total_pl; i++) {
        Rectangle item = { 24, 70.0f + i * 48.0f, 212, 40 };
        if (clicou(item, mouse)) {
            carregar_playlist(p, (unsigned)i);
        }
    }

    Rectangle btn_ant  = { 365, 360, 70, 44 };
    Rectangle btn_play = { 445, 355, 70, 54 };
    Rectangle btn_prox = { 525, 360, 70, 44 };

    if (clicou(btn_ant, mouse))  faixa_anterior(p);
    if (clicou(btn_play, mouse)) alternar_pause(p);
    if (clicou(btn_prox, mouse)) proxima_faixa(p);

    Rectangle barra_prog = { 290, 310, 380, 10 };
    if (p->stream_ativo && clicou(barra_prog, mouse)) {
        float prop = (mouse.x - barra_prog.x) / barra_prog.width;
        if (prop < 0.0f) prop = 0.0f;
        if (prop > 1.0f) prop = 1.0f;
        SeekMusicStream(p->stream, prop * GetMusicTimeLength(p->stream));
    }

    Rectangle barra_vol = { 390, 445, 180, 10 };
    if (CheckCollisionPointRec(mouse, barra_vol) && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        float vol = (mouse.x - barra_vol.x) / barra_vol.width;
        if (vol < 0.0f) vol = 0.0f;
        if (vol > 1.0f) vol = 1.0f;
        p->volume = vol;
        if (p->stream_ativo) {
            SetMusicVolume(p->stream, p->volume);
        }
    }

    Rectangle btn_limpar = { 720, 490, 220, 36 };
    if (clicou(btn_limpar, mouse)) {
        deque_clear(p->fila);
    }
}

void player_draw(const PlayerState *p) {
    if (p == NULL) return;

    Color fundo     = { 20, 22, 28, 255 };
    Color painel    = { 30, 33, 42, 255 };
    Color card      = { 40, 44, 56, 255 };
    Color destaque  = { 30, 215, 96, 255 };
    Color hover_cor = { 55, 60, 75, 255 };
    Color texto     = { 240, 240, 245, 255 };
    Color texto_sec = { 155, 160, 175, 255 };

    Vector2 mouse = GetMousePosition();
    ClearBackground(fundo);

    DrawRectangleRounded((Rectangle){ 12, 12, 236, 536 }, 0.04f, 8, painel);
    DrawText("PLAYLISTS", 28, 30, 18, texto);

    long int total_pl = vector_size(p->playlists);
    if (total_pl <= 0) {
        DrawText("Nenhuma playlist.", 28, 75, 15, texto_sec);
    } else {
        char nome_pl[101];
        for (long int i = 0; i < total_pl; i++) {
            Rectangle item = { 24, 70.0f + i * 48.0f, 212, 40 };
            bool sel = ((int)i == p->playlist_atual);
            bool em_cima = CheckCollisionPointRec(mouse, item);

            Color cor_item = sel ? destaque : (em_cima ? hover_cor : card);
            Color cor_txt = sel ? fundo : texto;

            DrawRectangleRounded(item, 0.2f, 6, cor_item);
            if (vector_name_consult(p->playlists, (unsigned)i, nome_pl)) {
                DrawText(nome_pl, (int)item.x + 12, (int)item.y + 11, 16, cor_txt);
            }
        }
    }

    DrawRectangleRounded((Rectangle){ 260, 12, 440, 536 }, 0.04f, 8, painel);
    DrawRectangleRounded((Rectangle){ 380, 50, 200, 170 }, 0.08f, 8, card);
    DrawText("MUSIC", 438, 122, 26, p->tocando ? destaque : texto_sec);

    if (p->faixa_atual >= 0 && p->faixa_atual < p->total_catalogo) {
        const char *titulo = p->catalogo[p->faixa_atual].titulo;
        const char *artista = p->catalogo[p->faixa_atual].artista;
        DrawText(titulo, 480 - MeasureText(titulo, 22) / 2, 240, 22, texto);
        DrawText(artista, 480 - MeasureText(artista, 16) / 2, 268, 16, texto_sec);
    } else {
        const char *msg = "Selecione uma playlist";
        DrawText(msg, 480 - MeasureText(msg, 20) / 2, 250, 20, texto_sec);
    }

    Rectangle barra_prog = { 290, 310, 380, 10 };
    DrawRectangleRounded(barra_prog, 0.5f, 4, card);

    float tocado = p->stream_ativo ? GetMusicTimePlayed(p->stream) : 0.0f;
    float total  = p->stream_ativo ? GetMusicTimeLength(p->stream) : 0.0f;
    float prog   = (total > 0.0f) ? (tocado / total) : 0.0f;
    if (prog > 1.0f) prog = 1.0f;

    DrawRectangleRounded((Rectangle){ barra_prog.x, barra_prog.y, barra_prog.width * prog, barra_prog.height }, 0.5f, 4, destaque);

    char t_atual[16], t_total[16];
    formata_tempo(tocado, t_atual, sizeof(t_atual));
    formata_tempo(total, t_total, sizeof(t_total));
    DrawText(t_atual, 290, 326, 14, texto_sec);
    DrawText(t_total, 632, 326, 14, texto_sec);

    Rectangle btn_ant  = { 365, 360, 70, 44 };
    Rectangle btn_play = { 445, 355, 70, 54 };
    Rectangle btn_prox = { 525, 360, 70, 44 };

    DrawRectangleRounded(btn_ant, 0.25f, 6, CheckCollisionPointRec(mouse, btn_ant) ? hover_cor : card);
    DrawText("<<", (int)btn_ant.x + 24, (int)btn_ant.y + 12, 20, texto);

    DrawRectangleRounded(btn_play, 0.3f, 6, destaque);
    DrawText(p->tocando ? "II" : ">", (int)btn_play.x + 28, (int)btn_play.y + 16, 22, fundo);

    DrawRectangleRounded(btn_prox, 0.25f, 6, CheckCollisionPointRec(mouse, btn_prox) ? hover_cor : card);
    DrawText(">>", (int)btn_prox.x + 24, (int)btn_prox.y + 12, 20, texto);

    DrawText("Vol:", 345, 442, 16, texto_sec);
    Rectangle barra_vol = { 390, 445, 180, 10 };
    DrawRectangleRounded(barra_vol, 0.5f, 4, card);
    DrawRectangleRounded((Rectangle){ barra_vol.x, barra_vol.y, barra_vol.width * p->volume, barra_vol.height }, 0.5f, 4, texto);

    DrawRectangleRounded((Rectangle){ 712, 12, 236, 536 }, 0.04f, 8, painel);
    DrawText("FILA DE REPRODUCAO", 726, 30, 16, texto);

    DrawText(TextFormat("Na fila: %ld", deque_size(p->fila)), 726, 65, 16, texto_sec);
    DrawText(TextFormat("Historico: %ld", stack_size(p->historico)), 726, 90, 16, texto_sec);

    DrawText("Proxima faixa:", 726, 135, 16, texto);
    Track prox;
    if (!deque_empty(p->fila) && deque_front(p->fila, &prox) && prox >= 0 && prox < p->total_catalogo) {
        DrawRectangleRounded((Rectangle){ 724, 162, 212, 64 }, 0.15f, 6, card);
        DrawText(p->catalogo[prox].titulo, 734, 174, 16, destaque);
        DrawText(p->catalogo[prox].artista, 734, 198, 14, texto_sec);
    } else {
        DrawText("Fila vazia", 726, 165, 15, texto_sec);
    }

    Rectangle btn_limpar = { 720, 490, 220, 36 };
    DrawRectangleRounded(btn_limpar, 0.2f, 6, CheckCollisionPointRec(mouse, btn_limpar) ? hover_cor : card);
    DrawText("Limpar Fila", 782, 500, 16, texto);
}

void player_destroy(PlayerState *p) {
    if (p == NULL) return;
    limpar_stream(p);
    vector_destroy(p->playlists);
    deque_destroy(p->fila);
    stack_destroy(p->historico);
}
