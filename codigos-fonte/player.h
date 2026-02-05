/*-------------------------------------------------------------------------------------------------------------------------------------------*/

#ifndef PLAYER_H
#define PLAYER_H

/*------------------// STRUCTS //-----------------------------------------------------------------------------------------------------------*/

typedef struct{
    int pos_x;
    int pos_y;
    int vidas;
    int x0;
    int y0;
    int nbombas;
    int nchaves;
    int pontuacao;
    int fase;
    char ultima_direcao;
} Player;

typedef struct{
    Sound coin;
    Sound death;
    Sound explosion;
    Sound key_box;
    Sound next_level;
    Sound open_menu;
    Sound bomb_placing;
    Sound game_win;
}Som;

/*------------------// FUNCOES //------------------------------------------------------------------------------------------------------------*/

void atualizar_player (char mapa[][COLUNAS], Player *player, Som *audio);

void mover_player(char mapa[][COLUNAS], Player *player, int dx, int dy, char direcao, Som *audio);

/*-------------------------------------------------------------------------------------------------------------------------------------------*/

#endif

/*-------------------------------------------------------------------------------------------------------------------------------------------*/
