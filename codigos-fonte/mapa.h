/*-------------------------------------------------------------------------------------------------------------------------------------------*/

#ifndef MAPA_H
#define MAPA_H

/*------------------// HEADERS //------------------------------------------------------------------------------------------------------------*/

#include "player.h"
#include "enemies.h"
#include "bombs.h"

/*------------------// FUNCOES //------------------------------------------------------------------------------------------------------------*/

void ler_mapa (char mapa[][COLUNAS], char nome_mapa[], Player *player, Inimigo inimigos[]);

void print_mapa (char mapa[][COLUNAS]);

void atualizar_mapa (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[], float delta_time, Som *audio);

void parametros_base (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[]);

void desenhar_hud (char str_hud[], Player *player);

void menu (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[], Som *audios);

void desenhar_menu (void);

void carregar_jogo (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[]);

void salvar_jogo (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[]);

void novo_jogo (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[]);

void checagem_de_parametros (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[], Som *audios);

void passar_fase (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[], Som *audios);

void limpar_explosoes (char mapa[][COLUNAS]);

void load_audios (Som *audios);

void unload_audios (Som *audios);

/*-------------------------------------------------------------------------------------------------------------------------------------------*/

#endif

/*-------------------------------------------------------------------------------------------------------------------------------------------*/
