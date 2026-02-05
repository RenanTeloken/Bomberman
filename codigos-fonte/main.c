#include "indice.h"


int main()
{
    // DECLARACAO DAS VARIAVEIS
    char mapa[LINHAS][COLUNAS];
    char str_hud[100];
    float delta_time;
    Player player;
    Inimigo inimigos[NUMINIMIGOS];
    Bomba bombas[NUMBOMBAS];
    Som audios;

    // SETANDO AS BOMBAS COMO DESATIVADAS
    for (int i = 0; i < NUMBOMBAS; i++)
        bombas[i].ativa = FALSE;


    srand(time(NULL));// GERACAO DA SEED ALEATORIA


    parametros_base (mapa, &player, inimigos, bombas);// FUNCAO PARA SETAR OS PARAMETROS BASE (VIDAS, CHAVES, ETC.)


    ler_mapa (mapa, "mapas/Mapa01.txt", &player, inimigos);// FUNCAO PARA LER O ARQUIVO TXT DO MAPA


    // INICIALIZACAO DA JANELA, DO AUDIO E DO FPS
    InitWindow (SCREEN_WIDTH, SCREEN_HEIGHT, "BOMBERMAN");
    InitAudioDevice();
    SetTargetFPS(60);

    load_audios (&audios); // CARREGAMENTO DOS AUDIOS

    // INICIALIZACAO DO LOOP PRINCIPAL
    while (!WindowShouldClose())
    {

    if (IsKeyPressed(KEY_TAB)) // CHECA SE O MENU FOI ABERTO VIA TAB
    {
        menu (mapa, &player, inimigos, bombas, &audios); //FUNCAO MENU
    }


    ClearBackground(BLACK); // LIMPA O FUNDO


    print_mapa (mapa); // IMPRESSAO DO MAPA


    desenhar_hud (str_hud, &player); // DESENHA O HUD COM AS VIDAS, BOMBAS E CHAVES DO PERSONAGEM


    delta_time = GetFrameTime(); // OBTEM O TEMPO DESDE O ULTIMO FRAME


    atualizar_mapa (mapa, &player, inimigos, bombas, delta_time, &audios); // ATUALIZACAO DO MAPA


    checagem_de_parametros (mapa, &player, inimigos, bombas, &audios); // CHECA SE TODOS OS PARAMETROS ESTAO DENTRO DO LIMITE (VIDAS, CHAVES, PONTUACAO)

    }

    unload_audios (&audios); // UNLOAD DOS AUDIOS

    CloseAudioDevice(); // FECHAMENTO DOS AUDIOS

    CloseWindow(); // FECHAMENTO DA JANELA

    return 0;

}
