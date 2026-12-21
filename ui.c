#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

static bool clicou(Rectangle area, Vector2 mouse) {
    return CheckCollisionPointRec(mouse, area) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static bool playlist_protegida(const char *nome) {
    return strcmp(nome, "Favoritas") == 0 || strcmp(nome, "Tocar Todas") == 0;
}

static void limpar_stream(PlayerState *p) {
    if (p->stream_ativo) {
        StopMusicStream(p->stream);
        UnloadMusicStream(p->stream);
        p->stream_ativo = false;
    }
    p->tocando = false;
}

static void tocar_faixa(PlayerState *p, Track id) {
    limpar_stream(p);

    if (id < 0 || id >= p->total_catalogo) {
        p->faixa_atual = -1;
        return;
    }

    p->faixa_atual = id;
    p->stream = LoadMusicStream(p->catalogo[id].arquivo);

    if (p->stream.frameCount > 0 && GetMusicTimeLength(p->stream) > 0.0f) {
        p->stream_ativo = true;
        SetMusicVolume(p->stream, p->volume);
        PlayMusicStream(p->stream);
        p->tocando = true;
    }
}

static void proxima_faixa(PlayerState *p) {
    Track prox;
    if (!deque_empty(p->fila) && deque_pop_front(p->fila, &prox)) {
        if (p->faixa_atual != -1) {
            stack_push(p->historico, p->faixa_atual);
        }
        tocar_faixa(p, prox);
    } else {
        limpar_stream(p);
        p->faixa_atual = -1;
    }
}

static void faixa_anterior(PlayerState *p) {
    Track ant;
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

    Track primeira;
    if (!deque_empty(p->fila) && deque_pop_front(p->fila, &primeira)) {
        tocar_faixa(p, primeira);
    } else {
        limpar_stream(p);
        p->faixa_atual = -1;
    }
}

static List *encontrar_favoritas(const PlayerState *p) {
    long int total = vector_size(p->playlists);
    char nome[101];
    for (long int i = 0; i < total; i++) {
        if (vector_name_consult(p->playlists, (unsigned)i, nome, sizeof(nome))) {
            if (strcmp(nome, "Favoritas") == 0) {
                List *lista = NULL;
                if (vector_consult(p->playlists, (unsigned)i, &lista)) {
                    return lista;
                }
            }
        }
    }
    return NULL;
}

static bool faixa_esta_na_lista(List *lista, Track id) {
    if (lista == NULL) return false;
    bool achou = false;
    int qtd = list_consult(lista);
    for (int i = 0; i < qtd; i++) {
        Track t;
        if (list_remove_first(lista, &t)) {
            if (t == id) achou = true;
            list_insert_last(lista, t);
        }
    }
    return achou;
}

static void alternar_favorita(PlayerState *p, Track id) {
    if (id < 0 || id >= p->total_catalogo) return;
    List *fav = encontrar_favoritas(p);
    if (fav == NULL) return;

    bool removida = false;
    int qtd = list_consult(fav);
    for (int i = 0; i < qtd; i++) {
        Track t;
        if (list_remove_first(fav, &t)) {
            if (t == id && !removida) {
                removida = true;
            } else {
                list_insert_last(fav, t);
            }
        }
    }

    if (!removida) {
        list_insert_last(fav, id);
    }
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
    p->nova_pl_selecionadas = calloc((size_t)total_catalogo, sizeof(bool));

    if (p->fila == NULL || p->historico == NULL || p->nova_pl_selecionadas == NULL) {
        deque_destroy(p->fila);
        stack_destroy(p->historico);
        free(p->nova_pl_selecionadas);
        return 0;
    }

    p->catalogo = catalogo;
    p->total_catalogo = total_catalogo;
    p->playlist_atual = -1;
    p->faixa_atual = -1;
    p->stream_ativo = false;
    p->tocando = false;
    p->volume = 0.8f;
    p->criando_playlist = false;
    p->nova_pl_nome[0] = '\0';
    p->nova_pl_len = 0;

    return 1;
}

static void atualizar_modal_playlist(PlayerState *p, Vector2 mouse) {
    int key = GetCharPressed();
    while (key > 0) {
        if (key >= 32 && key <= 125 && p->nova_pl_len < 100) {
            p->nova_pl_nome[p->nova_pl_len++] = (char)key;
            p->nova_pl_nome[p->nova_pl_len] = '\0';
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && p->nova_pl_len > 0) {
        p->nova_pl_nome[--p->nova_pl_len] = '\0';
    }

    int max_visiveis = p->total_catalogo < 7 ? p->total_catalogo : 7;
    for (int i = 0; i < max_visiveis; i++) {
        Rectangle item = { 244, 155.0f + i * 36.0f, 472, 30 };
        if (clicou(item, mouse)) {
            p->nova_pl_selecionadas[i] = !p->nova_pl_selecionadas[i];
        }
    }

    Rectangle btn_salvar   = { 490, 440, 105, 36 };
    Rectangle btn_cancelar = { 610, 440, 105, 36 };

    if (clicou(btn_cancelar, mouse) || IsKeyPressed(KEY_ESCAPE)) {
        p->criando_playlist = false;
        return;
    }

    if (clicou(btn_salvar, mouse) && p->nova_pl_len > 0) {
        List *nova = list_create();
        if (nova != NULL) {
            for (int i = 0; i < p->total_catalogo; i++) {
                if (p->nova_pl_selecionadas[i]) {
                    list_insert_last(nova, i);
                }
            }
            if (!vector_push_back(p->playlists, nova, p->nova_pl_nome)) {
                list_destroy(nova);
            }
        }
        p->criando_playlist = false;
    }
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

    if (p->criando_playlist) {
        atualizar_modal_playlist(p, mouse);
        return;
    }


    long int total_pl = vector_size(p->playlists);
    char nome_pl[101];
    for (long int i = 0; i < total_pl && i < 8; i++) {
        bool protegida = false;
        if (vector_name_consult(p->playlists, (unsigned)i, nome_pl, sizeof(nome_pl))) {
            protegida = playlist_protegida(nome_pl);
        }

        Rectangle item = { 24, 70.0f + i * 48.0f, protegida ? 212.0f : 174.0f, 40 };

        if (!protegida) {
            Rectangle btn_del = { 202, 74.0f + i * 48.0f, 32, 32 };
            if (clicou(btn_del, mouse)) {
                if (vector_remove(p->playlists, (unsigned)i)) {
                    if ((int)i == p->playlist_atual) {
                        p->playlist_atual = -1;
                    } else if ((int)i < p->playlist_atual) {
                        p->playlist_atual--;
                    }
                }
                break;
            }
        }

        if (clicou(item, mouse)) {
            carregar_playlist(p, (unsigned)i);
        }
    }

    


    Rectangle btn_nova_pl = { 24, 490, 212, 36 };
    if (clicou(btn_nova_pl, mouse)) {
        p->criando_playlist = true;
        p->nova_pl_nome[0] = '\0';
        p->nova_pl_len = 0;
        memset(p->nova_pl_selecionadas, 0, (size_t)p->total_catalogo * sizeof(bool));
        return;
    }

    Rectangle btn_ant  = { 365, 360, 70, 44 };
    Rectangle btn_play = { 445, 355, 70, 54 };
    Rectangle btn_prox = { 525, 360, 70, 44 };

    if (clicou(btn_ant, mouse))  faixa_anterior(p);
    if (clicou(btn_play, mouse)) alternar_pause(p);
    if (clicou(btn_prox, mouse)) proxima_faixa(p);

    Rectangle btn_fav = { 410, 482, 140, 34 };
    if (p->faixa_atual >= 0 && clicou(btn_fav, mouse)) {
        alternar_favorita(p, p->faixa_atual);
    }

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
        Color cor_del_hover = { 210, 65, 65, 255 };

        for (long int i = 0; i < total_pl && i < 8; i++) {
            bool tem_nome = vector_name_consult(p->playlists, (unsigned)i, nome_pl, sizeof(nome_pl));
            bool protegida = tem_nome && playlist_protegida(nome_pl);

            Rectangle item = { 24, 70.0f + i * 48.0f, protegida ? 212.0f : 174.0f, 40 };
            bool sel     = ((int)i == p->playlist_atual);
            bool em_cima = !p->criando_playlist && CheckCollisionPointRec(mouse, item);

            Color cor_item = sel ? destaque : (em_cima ? hover_cor : card);
            Color cor_txt  = sel ? fundo : texto;

            DrawRectangleRounded(item, 0.2f, 6, cor_item);
            if (tem_nome) {
                BeginScissorMode((int)item.x, (int)item.y, (int)item.width - 6, (int)item.height);
                DrawText(nome_pl, (int)item.x + 12, (int)item.y + 11, 16, cor_txt);
                EndScissorMode();
            }

            if (!protegida) {
                Rectangle btn_del = { 202, 74.0f + i * 48.0f, 32, 32 };
                bool del_hov = !p->criando_playlist && CheckCollisionPointRec(mouse, btn_del);
                DrawRectangleRounded(btn_del, 0.25f, 6, del_hov ? cor_del_hover : card);
                DrawText("X", (int)btn_del.x + 11, (int)btn_del.y + 8, 16, del_hov ? texto : texto_sec);
            }
        }
    }



    Rectangle btn_nova_pl = { 24, 490, 212, 36 };
    DrawRectangleRounded(btn_nova_pl, 0.2f, 6,
        (!p->criando_playlist && CheckCollisionPointRec(mouse, btn_nova_pl)) ? hover_cor : card);
    DrawText("+ Nova Playlist", 66, 500, 16, destaque);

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

    if (p->faixa_atual >= 0) {
        List *fav = encontrar_favoritas(p);
        bool eh_fav = faixa_esta_na_lista(fav, p->faixa_atual);
        Rectangle btn_fav = { 410, 482, 140, 34 };
        Color cor_fav = eh_fav ? destaque : (CheckCollisionPointRec(mouse, btn_fav) ? hover_cor : card);
        Color txt_fav = eh_fav ? fundo : texto;
        const char *rotulo = eh_fav ? "* Favorita" : "+ Favoritar";
        DrawRectangleRounded(btn_fav, 0.25f, 6, cor_fav);
        DrawText(rotulo, 480 - MeasureText(rotulo, 15) / 2, 491, 15, txt_fav);
    }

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

    if (p->criando_playlist) {
        DrawRectangle(0, 0, 960, 560, (Color){ 0, 0, 0, 170 });
        DrawRectangleRounded((Rectangle){ 220, 60, 520, 440 }, 0.04f, 8, painel);
        DrawText("CRIAR NOVA PLAYLIST", 244, 80, 18, texto);

        DrawRectangleRounded((Rectangle){ 244, 110, 472, 32 }, 0.2f, 6, card);
        if (p->nova_pl_len > 0) {
            DrawText(p->nova_pl_nome, 254, 118, 16, texto);
        } else {
            DrawText("Digite o nome da playlist...", 254, 118, 16, texto_sec);
        }

        int max_visiveis = p->total_catalogo < 7 ? p->total_catalogo : 7;
        for (int i = 0; i < max_visiveis; i++) {
            Rectangle item = { 244, 155.0f + i * 36.0f, 472, 30 };
            bool sel = p->nova_pl_selecionadas[i];
            DrawRectangleRounded(item, 0.2f, 6, sel ? destaque : card);
            DrawText(TextFormat("%s - %s", p->catalogo[i].titulo, p->catalogo[i].artista),
                     254, (int)item.y + 7, 15, sel ? fundo : texto);
        }

        Rectangle btn_salvar   = { 490, 440, 105, 36 };
        Rectangle btn_cancelar = { 610, 440, 105, 36 };

        DrawRectangleRounded(btn_salvar, 0.2f, 6, p->nova_pl_len > 0 ? destaque : card);
        DrawText("Salvar", 518, 450, 16, p->nova_pl_len > 0 ? fundo : texto_sec);

        DrawRectangleRounded(btn_cancelar, 0.2f, 6, CheckCollisionPointRec(mouse, btn_cancelar) ? hover_cor : card);
        DrawText("Cancelar", 628, 450, 16, texto);
    }
}

void player_destroy(PlayerState *p) {
    if (p == NULL) return;
    limpar_stream(p);
    vector_destroy(p->playlists);
    deque_destroy(p->fila);
    stack_destroy(p->historico);
    free(p->nova_pl_selecionadas);
}
