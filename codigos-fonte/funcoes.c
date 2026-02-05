#include "indice.h"

void parametros_base (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[]) // SET DE PARAMETROS INICIAIS DOS STRUCTS
{
    //DEFINICAO DOS PARAMETROS DO JOGADOR
    player->vidas = MAX_VIDAS;
    player->nchaves = 0;
    player->nbombas = NUMBOMBAS;
    player->pontuacao = 0;
    player->fase = 1;
}


void ler_mapa (char mapa[][COLUNAS], char nome_mapa[], Player *player, Inimigo inimigos[]) // LEITURA DO ARQUIVO MAPA TXT E CONVERSAO EM UM ARRAY MAPA
{
    int k = 0;
    FILE *arq;

    arq = fopen(nome_mapa, "r");//ABERTURA DO ARQUIVO

    if (arq == NULL)
        printf("Erro na abertura do arquivo.");//TESTE DE FALHA

    else
    {
        for (int i = 0; i < LINHAS; i++)
        {
            for (int j = 0; j < COLUNAS; j++)
            {
                fscanf (arq, "%c", &mapa[i][j]);//LEITURA DE CADA CARACTERE
            }

            fgetc (arq);//ELIMINACAO DO \n E \0 NO FINAL DO ARQ TXT
        }

        fclose (arq);//FECHAMENTO
    }

    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
        {
            //ACHAR O JOGADOR E DEFINIR INFORMACOES
            if (mapa[i][j] == 'J')
            {
                player->pos_x = j;
                player->pos_y = i;
                player->x0 = j;
                player->y0 = i;
            }

            //ACHAR CADA INIMIGO E DEFINIR INFORMACOES
            if (mapa[i][j] == 'E')
            {
                inimigos[k].pos_x = j;
                inimigos[k].pos_y = i;
                inimigos[k].ultimo_movimento = 0;
                inimigos[k].vivo = TRUE;
                k++;
            }


        }

    }

}


void print_mapa (char mapa[][COLUNAS]) // IMPRESSAO DA TELA BASEADA NO MAPA
{

    BeginDrawing();

    for (int i = 0; i < LINHAS; i++)
    {
        float centerX, centerY;

        for (int j = 0; j < COLUNAS; j++)
        {
            //OBTENDO COORDENADAS DO CENTRO DO QUADRADO
            Rectangle retangulo = {j*PIXEL_SIZE, i*PIXEL_SIZE, PIXEL_SIZE, PIXEL_SIZE}; // MONTANDO O QUADRADO (20 por 20) PADRAO
            centerX = j * PIXEL_SIZE + PIXEL_SIZE / 2.0;
            centerY = i * PIXEL_SIZE + PIXEL_SIZE / 2.0;

            switch (mapa[i][j]) // DESENHAR FIGURAS BASEADOS NO CARACTERE DO MAPA
            {
                case ' ':
                    DrawRectangleRec(retangulo, GRAY);
                    break;
                case 'J':                                                                   // JOGADOR
                    DrawRectangleRec(retangulo, GRAY);                                          // FUNDO CINZA
                    DrawCircle(centerX, centerY, PIXEL_SIZE / 2.0, BLUE);                       // CORPO
                    DrawCircle(centerX - 4, centerY - 4, 3, BLACK);                             // OLHO ESQUERDO
                    DrawCircle(centerX + 4, centerY - 4, 3, BLACK);                             // OLHO DIREITO
                    break;
                case 'E':                                                                   // INIMGO
                    DrawRectangleRec(retangulo, GRAY);                                          // FUNDO CINZA
                    DrawCircle(centerX, centerY, PIXEL_SIZE / 2.0, MAROON);                     // CORPO
                    DrawCircle(centerX - 4, centerY - 4, 3, RED);                               // OLHO ESQUERODO
                    DrawCircle(centerX + 4, centerY - 4, 3, RED);                               // OLHO DIREITO
                    DrawLine(centerX - 6, centerY - 7, centerX - 2, centerY - 5, BLACK);        // SOBRANCELHA ESQUERDA
                    DrawLine(centerX + 2, centerY - 5, centerX + 6, centerY - 7, BLACK);        // SOBRANCELHA DIREITA
                    break;
                case 'W':                                                                   // PAREDE INDESTRUTIVEL
                    DrawRectangleRec(retangulo, DARKGRAY);                                      // FUNDO CINZA ESCURO
                    DrawRectangleLinesEx(retangulo, 2, BLACK);                                  // BORDA
                    break;
                case 'D':                                                                   // PAREDE DESTRUTIVEL
                    DrawRectangleRec(retangulo, DARKBROWN);                                     // FUNDO MARROM ESCURO
                    DrawRectangleLinesEx(retangulo, 2, BLACK);                                  // BORDA
                    break;
                case 'K':                                                                   // CAIXA COM CHAVE
                    DrawRectangleRec(retangulo, BEIGE);                                         //FUNDO BEGE
                    DrawRectangleLinesEx(retangulo, 2, BLACK);                                  // BORDA
                    break;
                case 'B':                                                                   // CAIXA SEM CHAVE
                    DrawRectangleRec(retangulo, BEIGE);                                         // FUNDO BEGE
                    DrawRectangleLinesEx(retangulo, 2, BLACK);                                  // BORDA
                    break;
                case 'T':                                                                   // BOMBA
                    DrawRectangleRec(retangulo, GRAY);                                          // FUNDO CINZA
                    DrawCircle(centerX, centerY, 10, BLACK);                                    // CORPO DA BOMBA
                    DrawRectangle(centerX - 2, centerY - 10, 4, 4, DARKGRAY);                   // PAVIO
                    DrawCircle(centerX, centerY - 10, 3, RED);                                  // FOGO
                    break;
                case 'C':                                                                   // CHAVE
                    DrawRectangleRec(retangulo, GRAY);                                          // FUNDO CINZA
                    DrawRectangle(centerX -8, centerY - 2, 4, 9, GOLD);                         // PARTE DO ENCAIXE
                    DrawRectangle(centerX - 10, centerY - 2, 12, 4, GOLD);                      // EIXO DA CHAVE
                    DrawCircle(centerX + 4, centerY, 4, GOLD);                                  // ANEL DA CHAVE
                    break;
                case 'X':                                                                   // EXPLOSAO
                    DrawRectangleRec(retangulo, ORANGE);                                        // FUNDO LARANJA
                    DrawText("X", centerX - 4, centerY - 8, 12, RED);                           // TEXTO "X" NO MEIO
                    break;
            }
        }
    }

    EndDrawing();

}


void atualizar_mapa (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[], float delta_time, Som *audios) // MUDANCAS NO MAPA POR ITERACAO
{
    atualizar_player (mapa, player, audios);//FUNCAO QUE ATUALIZA O JOGADOR

    atualizar_inimigos (mapa, inimigos, player, audios);//FUNCAO QUE ATUALIZA OS INIMIGOS

    atualizar_bombas (mapa, bombas, player, inimigos, delta_time, audios);//FUNCAO QUE ATUALIZA AS BOMBAS
}


void atualizar_player (char mapa[][COLUNAS], Player *player, Som *audios) // MUDANCAS NO PLAYER POR ITERACAO
{
    if (IsKeyPressed('W'))
        mover_player(mapa, player, 0, -1, 'W', audios); //CIMA

    else if (IsKeyPressed('S'))
        mover_player(mapa, player, 0, 1, 'S', audios);  //BAIXO

    else if (IsKeyPressed('A'))
        mover_player(mapa, player, -1, 0, 'A', audios); //ESQUERDA

    else if (IsKeyPressed('D'))
        mover_player(mapa, player, 1, 0, 'D', audios);  //DIREITA


    else if (IsKeyPressed(KEY_UP))    //OLHAR PARA CIMA
        player->ultima_direcao = 'W';

    else if (IsKeyPressed(KEY_DOWN))  //OLHAR PARA BAIXO
        player->ultima_direcao = 'S';

    else if (IsKeyPressed(KEY_LEFT))  //OLHAR PARA ESQUERDA
        player->ultima_direcao = 'A';

    else if (IsKeyPressed(KEY_RIGHT)) //OLHAR PARA DIREITA
        player->ultima_direcao = 'D';

}


void mover_player(char mapa[][COLUNAS], Player *player, int dx, int dy, char direcao, Som *audios) // MOVER A POCISAO DO JOGADOR
{
    int novo_x = player->pos_x + dx;
    int novo_y = player->pos_y + dy;

    if (mapa[novo_y][novo_x] == ' ') // MOVER PARA UMA POSICAO VAZIA
    {
        mapa[novo_y][novo_x] = 'J';
        mapa[player->pos_y][player->pos_x] = ' ';
        player->pos_x = novo_x;
        player->pos_y = novo_y;
    }
    else if (mapa[novo_y][novo_x] == 'E') // MOVER EM DIRECAO A UM INIMIGO
    {
        mapa[player->pos_y][player->pos_x] = ' ';
        player->pos_x = player->x0;
        player->pos_y = player->y0;
        mapa[player->pos_y][player->pos_x] = 'J';
        player->vidas--;
        player->pontuacao -= 100;
        PlaySound(audios->death);
    }
    else if (mapa[novo_y][novo_x] == 'C') // COLETAR UMA CHAVE
    {
        mapa[novo_y][novo_x] = 'J';
        mapa[player->pos_y][player->pos_x] = ' ';
        player->pos_x = novo_x;
        player->pos_y = novo_y;
        player->nchaves++;
        PlaySound(audios->coin);
    }
    else if (mapa[novo_y][novo_x] == 'X') // ENTRAR EM UMA EXPLOSAO
    {
        mapa[player->pos_y][player->pos_x] = ' ';
        player->pos_x = player->x0;
        player->pos_y = player->y0;
        mapa[player->pos_y][player->pos_x] = 'J';
        player->vidas--;
        player->pontuacao -= 100;
        PlaySound(audios->death);
    }

    player->ultima_direcao = direcao; // MUDA A ORIENTACAO PARA A DIRECAO ANDADA
}


void atualizar_inimigos (char mapa[][COLUNAS], Inimigo inimigos[], Player *player, Som *audios) // MUDANCAS NOS INIMIGOS POR ITERACAO
{
    float tempo_atual = GetTime(); // PEGAR O TEMPO DESDE O INICIO DO EXECUTAVEL

    for (int i = 0; i < 5; i++)
    {
        if (tempo_atual - inimigos[i].ultimo_movimento >= 1.5f) // VERIFICAR SE O TEMPO PASSADO EH SUFICIENTE PARA QUE HAJA MOVIMENTO
        {
            int direcao = rand() % 4; // GERACAO DE UM NUMERO ALETORIO


            switch (direcao) // DIRECAO DE MOVIMENTO BASEADA NESSE NUMERO ALEATORIO
            {
            case 0:
                mover_inimigo(mapa, &inimigos[i], player, 0, 1, audios);  //BAIXO
                break;
            case 1:
                mover_inimigo(mapa, &inimigos[i], player, 0, -1, audios); //CIMA
                break;
            case 2:
                mover_inimigo(mapa, &inimigos[i], player, 1, 0, audios);  //DIREITA
                break;
            case 3:
                mover_inimigo(mapa, &inimigos[i], player, -1, 0, audios); //ESQUERDA
                break;
            }

            inimigos[i].ultimo_movimento = tempo_atual;//SET DO TEMPO DO ULTIMO MOVIMENTO
        }
    }
}


void mover_inimigo(char mapa[][COLUNAS], Inimigo *inimigo, Player *player, int dx, int dy, Som *audios) // MOVER A POCISAO DOS INIMIGOS
{
    int novo_y = inimigo->pos_y + dy;
    int novo_x = inimigo->pos_x + dx;

    if (inimigo->vivo == TRUE)
    {
        if (mapa[novo_y][novo_x] == ' ') //MOVIMENTO PARA POSICAO VAIZA
        {
            mapa[novo_y][novo_x] = 'E';
            mapa[inimigo->pos_y][inimigo->pos_x] = ' ';
            inimigo->pos_y = novo_y;
            inimigo->pos_x = novo_x;
        }
        else if (mapa[novo_y][novo_x] == 'J') //COLISAO COM O JOGADOR
        {
            //MOVIMENTO DO INIMIGO
            mapa[novo_y][novo_x] = 'E';
            mapa[inimigo->pos_y][inimigo->pos_x] = ' ';
            inimigo->pos_y = novo_y;
            inimigo->pos_x = novo_x;

            //RESET DA POSICAO DO JOGADOR
            player->pos_x = player->x0;
            player->pos_y = player->y0;
            mapa[player->pos_y][player->pos_x] = 'J';
            player->vidas--;
            player->pontuacao -= 100;
            PlaySound(audios->death);
        }
        else if (mapa[novo_y][novo_x] == 'X')
        {
            mapa[inimigo->pos_y][inimigo->pos_x] = ' ';
            inimigo->vivo = FALSE;
            player->pontuacao += 20;
        }
    }
}


void atualizar_bombas (char mapa[][COLUNAS], Bomba bombas[], Player *player, Inimigo inimigos[], float delta_time, Som *audios) // MUDANCAS NAS BOMBAS POR ITERACAO
{
    for (int i = 0; i < NUMBOMBAS; i++)
    {
        if (bombas[i].ativa) // PROCURA POR UMA BOMBA ATIVA
        {
            bombas[i].tempo_ativo += delta_time; // AUMENTA O TEMPO QUE A BOMBA ESTA ATIVA A CADA ITERACAO

            if (bombas[i].tempo_ativo >= 3.0f) // PERMITE A ENTRADA QUANDO ESSE TEMPO ALCANCA 3 SEGUNDOS
            {
                mapa[bombas[i].y][bombas[i].x] = 'X';    // LIMPA A POSICAO DA BOMBA

                if (bombas[i].tempo_ativo <= 3.1f )
                    PlaySound(audios->explosion);

                // EFEITOS DA EXPLOSAO DA BOMBA
                bomba_explodir (mapa, bombas, player, inimigos, i, 1, 0, ALCANCE_BOMBA, delta_time, audios);
                bomba_explodir (mapa, bombas, player, inimigos, i, -1, 0, ALCANCE_BOMBA, delta_time, audios);
                bomba_explodir (mapa, bombas, player, inimigos, i, 0, 1, ALCANCE_BOMBA, delta_time, audios);
                bomba_explodir (mapa, bombas, player, inimigos, i, 0, -1, ALCANCE_BOMBA, delta_time, audios);


                if (bombas[i].tempo_ativo >= 3.5) // ENTRA 0.5 SEGUNDOS APOS A EXPLOSAO
                {
                    limpar_explosoes (mapa);               // REMOVER AS EXPLOSOES
                    bombas[i].ativa = 0;                   // DESATIVA A BOMBA
                    bombas[i].tempo_ativo = 0;             // RESETA O TEMPO
                    player->nbombas ++;                    // ADICIONA UMA BOMBA
                }

            }
        }
    }

    // COLOCAR UMA NOVA BOMBA, GARANTINDO TAMBEM QUE O NUMERO DE BOMBAS NUNCA SEJA NEGATIVO
    if (IsKeyPressed('B') && player->nbombas > 0)

    {
        PlaySound (audios->bomb_placing);

        for (int i = 0; i < NUMBOMBAS; i++)
        {
            if (bombas[i].ativa == FALSE) // PROCURA POR UMA BOMBA INATIVA (NAO PLANTADA)
            {
                switch (player->ultima_direcao) // COLOCA A BOMBA COM RELACAO A ORIENTACAO DO JOGADOR
                {
                case 'W':
                    if (mapa[player->pos_y - 1][player->pos_x] == ' ') // SE O ESPACO A FRENTE DESSA ORIENTACAO FOR VAZIO, A BOMBA EH COLOCADA
                    {
                        bombas[i].y = player->pos_y - 1;
                        bombas[i].x = player->pos_x;
                        mapa[bombas[i].y][bombas[i].x] = 'T';
                        bombas[i].ativa = TRUE;
                        bombas[i].tempo_ativo = 0;
                        player->nbombas--;
                    }
                    break;
                case 'S':
                    if (mapa[player->pos_y + 1][player->pos_x] == ' ') // SE O ESPACO A FRENTE DESSA ORIENTACAO FOR VAZIO, A BOMBA EH COLOCADA
                    {
                        bombas[i].y = player->pos_y + 1;
                        bombas[i].x = player->pos_x;
                        mapa[bombas[i].y][bombas[i].x] = 'T';
                        bombas[i].ativa = TRUE;
                        bombas[i].tempo_ativo = 0;
                        player->nbombas--;
                    }
                    break;
                case 'A':
                    if (mapa[player->pos_y][player->pos_x - 1] == ' ') // SE O ESPACO A FRENTE DESSA ORIENTACAO FOR VAZIO, A BOMBA EH COLOCADA
                    {
                        bombas[i].y = player->pos_y;
                        bombas[i].x = player->pos_x - 1;
                        mapa[bombas[i].y][bombas[i].x] = 'T';
                        bombas[i].ativa = TRUE;
                        bombas[i].tempo_ativo = 0;
                        player->nbombas--;
                    }
                    break;
                case 'D':
                    if (mapa[player->pos_y][player->pos_x + 1] == ' ') // SE O ESPACO A FRENTE DESSA ORIENTACAO FOR VAZIO, A BOMBA EH COLOCADA
                    {
                        bombas[i].y = player->pos_y;
                        bombas[i].x = player->pos_x + 1;
                        mapa[bombas[i].y][bombas[i].x] = 'T';
                        bombas[i].ativa = TRUE;
                        bombas[i].tempo_ativo = 0;
                        player->nbombas--;
                    }
                    break;
                }
                // FIM DO LOOP
            }
        }
    }
}


void limpar_explosoes (char mapa[][COLUNAS]) // VARRE TODAS AS EXPLOSOES DO MAPA
{
    for (int i = 0; i < LINHAS; i++)
    {
        for (int j = 0; j < COLUNAS; j++)
        {
            if (mapa[i][j] == 'X')
                {
                    mapa[i][j] = ' ';
                }
        }
    }
}


void bomba_explodir (char mapa[][COLUNAS], Bomba bombas[], Player *player, Inimigo inimigos[], int i, int dx, int dy, int alcance, float delta_time, Som *audios) // EXPLOSAO DAS BOMBAS E DESTRUICAO DE OBJETOS
{
    int y, x;

    for (int j = 1; j <= alcance; j++)
    {
        y = bombas[i].y + j * dy;
        x = bombas[i].x + j * dx;

        if (mapa[y][x] == 'D' || mapa[y][x] == 'B')   // PAREDE DESTRUTÍVEL OU CAIXA
        {
            mapa[y][x] = 'X';
            player->pontuacao += 10;
        }
        else if (mapa[y][x] == 'J') // JOGADOR
        {
            mapa[y][x] = 'X';
            player->pos_x = player->x0;
            player->pos_y = player->y0;
            mapa[player->pos_y][player->pos_x] = 'J'; // RESETA A POSICAO DO JOGADOR
            player->vidas--;                          // DESCONTA UMA VIDA
            player->pontuacao -= 100;                 // DIMINUI A PONTUACAO
            PlaySound(audios->death);
        }
        else if (mapa[y][x] == 'E') // INIMIGO
        {
            for (int k = 0; k < 5; k++)
            {
                if (inimigos[k].vivo && y == inimigos[k].pos_y && x == inimigos[k].pos_x) // PROCURA PELO INIMIGO QUE FOI EXPLODIDO
                {
                    inimigos[k].vivo = FALSE;                                             // DESATIVA O INIMIGO
                    mapa[inimigos[k].pos_y][inimigos[k].pos_x] = 'X';                     // RETIRA DA TELA
                    player->pontuacao += 20;                                              // AUMENTA PONTUACAO
                }
            }
        }
        else if (mapa[y][x] == 'K')   // CAIXA COM CHAVE
        {
            mapa[y][x] = 'C';         // LIBERA A CHAVE NA EXPLOSAO
            player->pontuacao += 10;  // INCREMENTA A PONTUACAO
            PlaySound(audios->key_box);
            break;
        }
        else if (mapa[y][x] == 'W')   // PAREDE INDESTRUTIVEL
        {
            break;                    //SAI DO LOOP QUANDO ENCONTRA A PAREDE
        }
        else if (mapa[y][x] == ' ')   // ESPACO VAZIO
        {
            mapa[y][x] = 'X';         // SUBSTITUI POR EXPLOSAO
        }
        else if (mapa[y][x] == 'T')   // BOMBA
        {
            for (int k = 0; k < NUMBOMBAS; k++)
            {
                if (y == bombas[k].y && x == bombas[k].x) // PROCURA QUAL BOMBA ESTAVA NA EXPLOSAO
                    bombas[k].tempo_ativo = 3.0;          // MAXIMIZA O TEMPO DE ATIVACAO
            }
        }

    }

}


void desenhar_hud (char str_hud[], Player *player) // FUNCAO QUE EXIBE AS INFORMACOES DO PLAYER ABAIXO DO MAPA
{
    // COLOCA TODAS AS INFORMACOES DENTRO DE UMA STRING A SER EXIBIDA
    snprintf (str_hud, 90, "Vidas: %d    Bombas: %d    Chaves: %d    Pontuacao: %d    Fase: %d", player->vidas, player->nbombas, player->nchaves, player->pontuacao, player->fase);

    DrawText (str_hud, 70, 550, 30, LIGHTGRAY);// EXIBE NA TELA ESSA STRING
}


void menu (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[], Som *audios) // FUNCAO DO MENU
{
    char escolha = '\0'; // ESCOLHA DA OPCAO DO MENU SETADA PARA UM VALOR DIFERENTE DAS OPCOES

    PlaySound (audios->open_menu);

    while (escolha != 'V') // ENQUANTO A ESCOLHA FOR DIFERENTE DE 'V' (SAIR), O MENU PERMANECE RODANDO
    {
        desenhar_menu (); // DESENHA O MENU

        escolha = GetKeyPressed(); // ATRIBUI A ESCOLHA O VALOR DA TECLA PRESSIONADA

        switch (escolha)
        {
        case 'N':
            novo_jogo (mapa, player, inimigos, bombas);     // NOVO JOGO
            escolha = 'V';
            break;

        case 'C':
            carregar_jogo (mapa, player, inimigos, bombas); // CARREGAR SAVE
            escolha = 'V';
            break;

        case 'S':
            salvar_jogo (mapa, player, inimigos, bombas);   // SALVAR JOGO
            escolha = 'V';
            break;

        case 'Q':
            CloseWindow ();                                 // FECHAR JOGO
        }
    }

    PlaySound (audios->open_menu);
}


void desenhar_menu (void) // DESENHA O MENU
{
    BeginDrawing ();

    ClearBackground(BLACK); // FUNDO PRETO

    DrawText("(N) Novo Jogo\n"
             "(C) Carregar jogo\n"
             "(S) Salvar jogo\n"
             "(Q) Sair do jogo\n"
             "(V) Voltar", 200, 200, 40, LIGHTGRAY); // DESENHA AS OPCOES NA TELA

    EndDrawing ();
}


void salvar_jogo (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[]) // SALVA O JOGO
{
    FILE *arq;

    arq = fopen ("save.bin", "wb"); // CRIA OU REESCREVE UM ARQUIVO BINARIO DE SAVE

    if (arq == NULL)
        printf("Erro na abertura do arquivo"); // CHECA POR ERROS NA ABERTURA
    else
    {
        for (int i = 0; i < LINHAS; i++)
        {
            for (int j = 0; j < COLUNAS; j++)
            {
                if (fwrite (&mapa[i][j], sizeof(char), 1, arq) != 1) // SALVA O ESTADO DO MAPA
                    printf ("Erro na escrita do arquivo");
            }
        }
        if (fwrite (player, sizeof(Player), 1, arq) != 1) // SALVA O PLAYER E SEUS ATRIBUTOS
            printf ("Erro na escrita do arquivo");

        if (fwrite (inimigos, sizeof(Inimigo), NUMINIMIGOS, arq) != NUMINIMIGOS) // SALVA A POCISAO DOS INIMIGOS
            printf ("Erro na escrita do arquivo");

        if (fwrite (bombas, sizeof(Bomba), NUMBOMBAS, arq) != NUMBOMBAS) // SALVA AS BOMBAS
            printf ("Erro na escrita do arquivo");

        fclose (arq); // FECHA O ARQUIVO

    }
}


void carregar_jogo (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[]) // CARREGA O JOGO
{
    FILE *arq;

    arq = fopen ("save.bin", "rb"); // ABRE O ARQUIVO SAVE

    if (arq == NULL)
        printf("Erro na abertura do arquivo"); // CHECA POR ERRO NA ABERTURA DO ARQUIVO
    else
    {
        for (int i = 0; i < LINHAS; i++)
        {
            for (int j = 0; j < COLUNAS; j++)
            {
                if (fread (&mapa[i][j], sizeof(char), 1, arq) != 1) // LE O MAPA SALVO
                    printf ("Erro na leitura do arquivo");
            }
        }
        if (fread (player, sizeof(Player), 1, arq) != 1) // LE OS ATRIBUTOS DO PLAYER
            printf ("Erro na leitura do arquivo");

        if (fread (inimigos, sizeof(Inimigo), NUMINIMIGOS, arq) != NUMINIMIGOS) // LE OS ATRIBUTOS DOS INIMIGOS
            printf ("Erro na leitura do arquivo");

        if (fread (bombas, sizeof(Bomba), NUMBOMBAS, arq) != NUMBOMBAS) // LE AS INFORMACOES DAS BOMBAS
            printf ("Erro na leitura do arquivo");

        fclose (arq); // FECHA O ARQUIVO

    }
}


void novo_jogo (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[]) // RECOMECA O JOJO
{
    ler_mapa (mapa, "mapas/Mapa01.txt", player, inimigos); // LE O PRIMEIRO MAPA NOVAMENTE

    parametros_base (mapa, player, inimigos, bombas); // RESETA OS PARAMETROS DO JOGADOR E INIMIGOS

    for (int i = 0; i < NUMBOMBAS; i++) // DESATIVA TODAS AS BOMBAS
        bombas[i].ativa = FALSE;
}


void checagem_de_parametros (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[], Som *audios) // CHECA SE OS PARAMETROS ESTAO DENTRO DOS VALORES ADEQUADOS
{
    if (player->pontuacao < 0) // PONTUACAO NEGATIVA
        player->pontuacao = 0; // RESET PARA ZERO

    if (player->vidas <= 0) // PLAYER SEM MAIS VIDAS
        novo_jogo (mapa, player, inimigos, bombas); // JOGO RECOMECA

    if (player->nchaves == 5) // NUMERO DE CHAVES IGUAL A 5
        passar_fase (mapa, player, inimigos, bombas, audios); // AVANCAR DE FASE
}


void passar_fase (char mapa[][COLUNAS], Player *player, Inimigo inimigos[], Bomba bombas[], Som *audios) // AVANCA A FASE
{
    char str_mapa_nivel[20]; // STRING COM O NOME DO MAPA
    FILE *arq;

    player->fase ++; // INCREMENTO DA FASE

    if (player->fase < 10)
        snprintf (str_mapa_nivel, 20, "mapas/Mapa0%d.txt", player->fase); // CRIACAO DA STRING COM O NOME DO ARQUIVO MAPA  (COM O ZERO NA FRENTE PARA OS NUMEROS DE 1 ATE 9)

    else
    {
        snprintf (str_mapa_nivel, 20, "mapas/Mapa%d.txt", player->fase); // CRIACAO DA STRING COM O NOME DO ARQUIVO MAPA (SEM O ZERO PARA OS DEMAIS NUMEROS)
    }


    if (!(arq = fopen(str_mapa_nivel, "r"))) // CHECA PARA VER SE O ARQUIVO EXISTE
    {
        // TELA DE FINALIZACAO DO JOGO
        PlaySound(audios->game_win);
        BeginDrawing ();
        ClearBackground (BLACK);
        DrawText ("CONGRATULATIONS!!!", 75, 100, 100, WHITE);
        DrawText ("You have beaten BOMBERMAN!!!", 200, 200, 50, WHITE);
        DrawText ("Carregando novo jogo...", 420, 470, 30, WHITE);
        EndDrawing ();
        WaitTime (5.0);

        novo_jogo (mapa, player, inimigos, bombas);
    }

    else // SE O ARQUIVO EXISTE, O JOGO CONTINUA
    {
        fclose (arq); // FECHA-SE O ARQUIVO

        ler_mapa (mapa, str_mapa_nivel, player, inimigos); // LE O PROXIMO MAPA

        PlaySound (audios->next_level);

        player->nchaves = 0; // RESETA O NUMERO DE CHAVES

        for (int i = 0; i < NUMBOMBAS; i++)
        {
            if (bombas->ativa != FALSE) // AO AVANCAR DE FASE COM UMA BOMBA ATIVA
            {
                bombas->ativa = FALSE; // DESATIVA A BOMBA ATIVA
                player->nbombas ++; //INCREMENTA O NUMERO DE BOMBAS
            }
        }
    }
}


void load_audios (Som *audios) // CARREGAMENTO DOS AUDIOS
{
    SetMasterVolume (0.3);

    audios->coin = LoadSound ("audios/getting_a_key.wav");
    audios->key_box = LoadSound ("audios/key_box.wav");
    audios->death = LoadSound ("audios/death.wav");
    audios->explosion = LoadSound ("audios/explosion.wav");
    audios->next_level = LoadSound ("audios/next_level.wav");
    audios->open_menu = LoadSound ("audios/open_menu.wav");
    audios->bomb_placing = LoadSound ("audios/placing_bomb.mp3");
    audios->game_win = LoadSound ("audios/game_win.wav");
}


void unload_audios (Som *audios) // DESCARREGAMENTO DOS AUDIOS
{
    UnloadSound(audios->coin);
    UnloadSound(audios->key_box);
    UnloadSound(audios->death);
    UnloadSound(audios->explosion);
    UnloadSound(audios->next_level);
    UnloadSound(audios->open_menu);
    UnloadSound(audios->bomb_placing);
    UnloadSound (audios->game_win);
}
