
//* INCLUSÃO DE BIBILIOTECAS
#include <stdio.h>      //* ENTRADA/SAIDA
#include <stdlib.h>     //* FUNÇÕES UTILITARIAS 
#include <string.h>     //* MANIPULADOR DE STRING
#include <conio.h>      //* CAPTURA DE TECLAS SEM ENTER
#include <windows.h>    //* API DO WINDOWS PARA CORES, POSIÇÕES...
#include <time.h>       //* PARA FUNÇÕES DE TEMPO, USADO PARA O CRONOMETRO

#define LARG 30         //* RESPONSAVEL PELA LARGURA DO CAMPO
#define ALT  30         //* RESPONSAVEL PELA ALTURA DO CAMPO


//* CONSTANTES DE CORES
#define C_TEXTO    7    
#define C_TITULO  14
#define C_DESTAQUE 15
#define C_SCORE   12
#define C_VERDE   10
#define C_BORDA    8


//* VARIAVEIS GLOBAIS
int gameOver, score, recorde;
int headX, headY, frutaX, frutaY;
int caudaX[400], caudaY[400];
int tamCauda, direcao, velocidade, nivel;
char nomeJogador[30];
time_t tempoInicio;
int frutas, tipoFruta;  //* tipoFruta: 1=vermelha(10pts) 2=azul(20pts) 3=colorida(100pts)
HANDLE hCon;


//*SALVAR E CARREGAR O RECORD EM UM ARQUIVO .TXT
#define ARQ_RECORDE "snake_recorde.dat"
void cor(int c) { SetConsoleTextAttribute(hCon, (WORD)c); }
void xy(int x, int y) {
    COORD p = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(hCon, p);
}
void salvarRecorde() {
    FILE *f = fopen(ARQ_RECORDE, "w");
    if (f) { fprintf(f, "%d", recorde); fclose(f); }
}
void carregarRecorde() {
    FILE *f = fopen(ARQ_RECORDE, "r");
    if (f) { fscanf(f, "%d", &recorde); fclose(f); }
    else recorde = 0;
}


void gerarFruta() {     //* GERA FRUTAS EM LUGARES ALEATORIOS, USANDO O LOOP DO WHILE PARA QUE A FRUTA NÃO APAREÇA NA CALDA OU NA CABEÇA DA COBRA
    int ok;
    do {
        ok = 1;
        frutaX = 1 + rand() % (LARG - 2);
        frutaY = 1 + rand() % (ALT - 2);
        if (frutaX == headX && frutaY == headY) ok = 0;
        for (int i = 0; i < tamCauda; i++)
            if (caudaX[i] == frutaX && caudaY[i] == frutaY) ok = 0;
    } while (!ok);

    //* DEFINE O TIPO DA FRUTA: 10% colorida, 30% azul, 60% vermelha
    int sorte = rand() % 10;
    if (sorte == 0)       tipoFruta = 3;  //! colorida - rara
    else if (sorte <= 3)  tipoFruta = 2;  //! azul
    else                  tipoFruta = 1;  //! vermelha
}


void iniciar() {        //* INICIA A PARTIDA COM TODAS AS VARIAVEIS RESETADAS E DEFINE A VELOCIADADE CONFORME O NIVEL SELECIONADO
    gameOver = 0;
    direcao = 0;
    headX = LARG / 2;
    headY = ALT / 2;
    tamCauda = 0;
    score = 0;
    frutas = 0;
    tempoInicio = time(NULL);
    if (nivel == 1) velocidade = 150;
    else if (nivel == 2) velocidade = 110;
    else velocidade = 75;
    srand((unsigned)time(NULL));
    gerarFruta();

}


void desenhar() {       //* VARRE TODAS A NOVESSENTAS POSIÇÕES E CLASSIFICA COMO PAREDE, CABEÇA. FRUTA...
    for (int y = 0; y < ALT; y++) {
        xy(0, y);
        for (int x = 0; x < LARG; x++) {
            int isWall = (y == 0 || y == ALT - 1 || x == 0 || x == LARG - 1);
            int isHead = (x == headX && y == headY);
            int isFruit = (x == frutaX && y == frutaY);
            int isTail = 0;
            if (!isWall && !isHead && !isFruit) {
                for (int k = 0; k < tamCauda; k++) {
                    if (caudaX[k] == x && caudaY[k] == y) {
                        isTail = 1;
                        break;
                    }
                }
            }


            if (isWall) {

                //? DEFINE A COR E O CARACTER DA BORDA
                cor(0x01);
                if (y == 0 || y == ALT - 1)
                    printf("--");
                else if (x == 0)
                    printf(" |");
                else
                    printf("| ");
            } else if (isHead) {

                //? DEFINE A COR E OS CARACTER RESPONSAVEL PELOS OLHOS DA CABEÇA DA COBRA
                cor(0xA0 | 0x00); 
                printf("..");

            } else if (isTail) {

                //? DEFINE O CORPO DA COBRA E A COR DELA
                cor(0x20);
                printf("()");
            } else if (isFruit) {

                //? DEFINE O CARACTER DA FRUTA E A COR CONFORME O TIPO
                if (tipoFruta == 1)      cor(0x0C);              //! vermelha
                else if (tipoFruta == 2) cor(0x09);              //! azul
                else {                                           //! colorida - cicla entre cores
                    int cores[] = {0x0C, 0x0E, 0x0A, 0x0B, 0x0D};
                    cor(cores[(int)(time(NULL)) % 5]);
                }
                printf("\xe2\xa6\xbf ");
            } else {

                //? DEFINE O FUNDO DA AREA ONDE A COBRA FICA
                if ((x + y) % 2 == 0) {
                    cor(0x08);
                    printf(" .");
                } else {

                    cor(0x00);
                    printf("  ");
                }
            }
        }
        
        cor(C_TEXTO);       //* RESPONSAVEL PELO PAINEL LATERAL DURANTE A PARTIDA
        printf("  ");
        int tempoJogo = (int)(time(NULL) - tempoInicio);
        int mn = tempoJogo / 60;
        int sg = tempoJogo % 60;
        char nivelTxt[15];
        if (nivel == 1) strcpy(nivelTxt, "Facil");
        else if (nivel == 2) strcpy(nivelTxt, "Medio");
        else strcpy(nivelTxt, "Dificil");
        switch (y) {
            case 1:
                cor(C_TITULO); printf("  SNAKE GAME"); break;
            case 2:
                cor(C_BORDA); printf("  ____________"); break;
            case 4:
                cor(C_TEXTO); printf("  Jogador: ");
                cor(C_DESTAQUE); printf("%s", nomeJogador); break;
            case 5:
                cor(C_TEXTO); printf("  Nivel:   ");
                cor(C_DESTAQUE); printf("%s", nivelTxt); break;
            case 7:
                cor(C_BORDA); printf("  ____________"); break;
            case 9:
                cor(C_TEXTO); printf("  Score:   ");
                cor(C_TITULO); printf("%d   ", score); break;
            case 10:
                cor(C_TEXTO); printf("  Recorde: ");
                cor(C_SCORE); printf("%d   ", recorde); break;
            case 11:
                cor(C_TEXTO); printf("  Frutas:  ");
                cor(C_VERDE); printf("%d   ", frutas); break;
            case 12:
                cor(C_TEXTO); printf("  Tamanho: ");
                cor(C_VERDE); printf("%d   ", tamCauda + 1); break;
            case 13:
                cor(C_TEXTO); printf("  Tempo:   ");
                cor(C_DESTAQUE); printf("%02d:%02d", mn, sg); break;
            case 15:
                cor(C_BORDA); printf("  ____________"); break;
            case 17:
                cor(C_TEXTO); printf("  WASD = mover"); break;
            case 18:
                cor(C_TEXTO); printf("  P = pausar"); break;
            case 19:
                cor(C_TEXTO); printf("  X = sair"); break;
        }
    }
}


void entrada() {        //* DETERMINA O ID DE DIREÇÃO DE CADA TECLA E DEPOIS CHAMA ELAS DETERMINANDO A CORRESPONDECIA DE CADA TECLA (EX: DIREÇÃO 1 = ESQUERDA / ESQUERDA = TECLA "A" ) 
    if (_kbhit()) {
        char t = _getch();
        if (t == -32 || t == 0) {
            // Setas do teclado
            char seta = _getch();
            switch (seta) {
                case 75: if (direcao != 2) direcao = 1; break; //! esquerda
                case 77: if (direcao != 1) direcao = 2; break; //! direita
                case 72: if (direcao != 4) direcao = 3; break; //! cima
                case 80: if (direcao != 3) direcao = 4; break; //! baixo
            }
            return;
        }
        switch (t) {
            case 'a': case 'A': if (direcao != 2) direcao = 1; break;
            case 'd': case 'D': if (direcao != 1) direcao = 2; break;
            case 'w': case 'W': if (direcao != 4) direcao = 3; break;
            case 's': case 'S': if (direcao != 3) direcao = 4; break;
            case 'x': case 'X': gameOver = 1; break;
            case 'p': case 'P':
                cor(C_TITULO);
                xy(LARG * 2 + 4, ALT / 2);
                printf("  PAUSADO");
                xy(LARG * 2 + 4, ALT / 2 + 1);
                cor(C_TEXTO);
                printf("  P = continuar");
                while (1) {
                    if (_kbhit()) {
                        char p = _getch();
                        if (p == 'p' || p == 'P') break;
                    }
                    Sleep(50);
                }
                xy(LARG * 2 + 4, ALT / 2);
                printf("              ");
                xy(LARG * 2 + 4, ALT / 2 + 1);
                printf("               ");
                break;
        }
    }
}


void logica() {         //* DETERMINA O QUE ACONTECE DURANTE A PARTIDA - BATER = GAMEOVER / COMER FRUTA = +1 FRUTA NO CONTADOR ... 
    int px = headX, py = headY, px2, py2;
    for (int i = 0; i < tamCauda; i++) {
        px2 = caudaX[i]; py2 = caudaY[i];
        caudaX[i] = px; caudaY[i] = py;
        px = px2; py = py2;
    }
    switch (direcao) {
        case 1: headX--; break;
        case 2: headX++; break;
        case 3: headY--; break;
        case 4: headY++; break;
    }
    if (headX <= 0 || headX >= LARG - 1 || headY <= 0 || headY >= ALT - 1)
        gameOver = 1;
    for (int i = 0; i < tamCauda; i++)
        if (caudaX[i] == headX && caudaY[i] == headY)
            gameOver = 1;
    if (headX == frutaX && headY == frutaY) {
        if (tipoFruta == 1)      score += 10;   //! vermelha  = 10 pts
        else if (tipoFruta == 2) score += 20;   //! azul      = 20 pts
        else                     score += 100;  //! colorida  = 100 pts
        frutas++;
        tamCauda++;
        gerarFruta();
        if (velocidade > 40) velocidade -= 2;
    }
}


void telaMenu() {       //* PAINEL DE INICIO - PRIMEIRA TELA QUE APARECE AO ABRIR O JOGO
    system("cls");
    cor(C_TITULO);
    printf("\n\n");
    printf("         +=================================+\n");
    printf("         |                                 |\n");
    printf("         |      S N A K E  G A M E        |\n");
    printf("         |                                 |\n");
    printf("         +=================================+\n\n");
    cor(C_BORDA);
    printf("         ---------------------------------\n\n");
    cor(C_TITULO);
    printf("              Como jogar:\n\n");
    cor(C_TEXTO);
    printf("          Use WASD ou as setas para mover\n");
    printf("          Coma as frutas para crescer\n");
    printf("          Nao bata nas paredes ou em\n");
    printf("          voce mesmo ou voce perde!\n\n");
    cor(C_TITULO);
    printf("              Controles:\n\n");
    cor(C_TEXTO);
    printf("          W / Seta cima    = mover cima\n");
    printf("          S / Seta baixo   = mover baixo\n");
    printf("          A / Seta esq.    = mover esquerda\n");
    printf("          D / Seta dir.    = mover direita\n");
    printf("          P                = pausar\n");
    printf("          X                = sair\n\n");
    cor(C_BORDA);
    printf("         ---------------------------------\n\n");
    cor(C_VERDE);  printf("              [ENTER]");
    cor(C_TEXTO);  printf(" Iniciar o jogo\n\n");
    cor(C_SCORE);  printf("              [X]");
    cor(C_TEXTO);  printf("     Sair\n\n");
    cor(C_BORDA);
    printf("         ---------------------------------\n");
    cor(C_DESTAQUE);
    printf("\n         Recorde atual: ");
    cor(C_SCORE);
    printf("%d\n", recorde);
    cor(C_TEXTO);
    printf("\n         Pressione ENTER para comecar...\n");

    while (1) {
        if (_kbhit()) {
            char t = _getch();
            if (t == '\r' || t == '\n') break;
            if (t == 'x' || t == 'X') {
                system("cls");
                cor(C_TEXTO);
                printf("\n  Ate a proxima!\n\n");
                exit(0);
            }
        }
        Sleep(50);
    }
}


void telaInicio() {     //* TELA DE MENU INICIAL - RESPONSAVEL POR EXIBIR TITULO, INSTRUÇÕES E PEDE O NOME DO JOGAD0R PARA IR PARA A PROXIMA TELA
    system("cls");
    cor(C_TITULO);
    printf("\n");
    printf("  ===========================\n");
    printf("       SNAKE GAME\n");
    printf("  ===========================\n\n");
    cor(C_TEXTO);
    printf("  Coma as frutas para crescer!\n");
    printf("  Nao bata nas paredes ou em\n");
    printf("  voce mesmo!\n\n");
    cor(C_TITULO);
    printf("  ===========================\n\n");
    cor(C_DESTAQUE);
    printf("  Digite seu nome: ");
    cor(C_TITULO);
    CONSOLE_CURSOR_INFO ci = {25, TRUE};
    SetConsoleCursorInfo(hCon, &ci);
    fgets(nomeJogador, 20, stdin);
    int len = (int)strlen(nomeJogador);
    if (len > 0 && nomeJogador[len - 1] == '\n')
        nomeJogador[len - 1] = '\0';
    if (strlen(nomeJogador) == 0)
        strcpy(nomeJogador, "Jogador");
}


void telaDificuldade() {        //* MENU PARA O JOGAR SELECIONAR A DIFICULDADE DA PARTIDA
    system("cls");
    cor(C_TITULO);
    printf("\n");
    printf("  ===========================\n");
    printf("    Bem-vindo, %s!\n", nomeJogador);
    printf("  ===========================\n\n");
    cor(C_DESTAQUE);
    printf("  Escolha a dificuldade:\n\n");
    cor(C_VERDE);  printf("  [1]"); cor(C_TEXTO); printf(" Facil   (lento)\n");
    cor(C_TITULO); printf("  [2]"); cor(C_TEXTO); printf(" Medio   (normal)\n");
    cor(C_SCORE);  printf("  [3]"); cor(C_TEXTO); printf(" Dificil (rapido)\n\n");
    cor(C_DESTAQUE);
    printf("  Opcao: ");
    nivel = 0;
    while (nivel < 1 || nivel > 3) {
        if (_kbhit()) {
            char t = _getch();
            if (t == '1') nivel = 1;
            else if (t == '2') nivel = 2;
            else if (t == '3') nivel = 3;
        }
        Sleep(50);
    }
    cor(C_TITULO);
    printf("%d\n", nivel);
    Sleep(500);
}


void telaGameOver() {       //* RESPONSAVEL PELA MENSAGEM DE QUANDO O JOGADOR BATE A COBRA NA PAREDE E SALVAR O RECORD
    if (score > recorde) {  
        recorde = score;
        salvarRecorde();
    }

    int tempoJogo = (int)(time(NULL) - tempoInicio);
    int mn = tempoJogo / 60;
    int sg = tempoJogo % 60;
    char nivelTxt[15];
    if (nivel == 1) strcpy(nivelTxt, "Facil");
    else if (nivel == 2) strcpy(nivelTxt, "Medio");
    else strcpy(nivelTxt, "Dificil");
    system("cls");
    cor(C_SCORE);
    printf("\n");
    printf("  ===========================\n");
    printf("        GAME OVER!\n");
    printf("  ===========================\n\n");
    cor(C_TEXTO);    printf("  Jogador:  ");
    cor(C_DESTAQUE); printf("%s\n", nomeJogador);
    cor(C_TEXTO);    printf("  Nivel:    ");
    cor(C_DESTAQUE); printf("%s\n\n", nivelTxt);
    cor(C_BORDA);    printf("  ---------------------------\n");
    cor(C_TEXTO);    printf("  Score:    ");
    cor(C_TITULO);   printf("%d\n", score);
    cor(C_TEXTO);    printf("  Recorde:  ");
    cor(C_SCORE);    printf("%d\n", recorde);
    cor(C_TEXTO);    printf("  Frutas:   ");
    cor(C_VERDE);    printf("%d\n", frutas);
    cor(C_TEXTO);    printf("  Tamanho:  ");
    cor(C_VERDE);    printf("%d\n", tamCauda + 1);
    cor(C_TEXTO);    printf("  Tempo:    ");
    cor(C_DESTAQUE); printf("%02d:%02d\n", mn, sg);
    cor(C_BORDA);    printf("  ---------------------------\n\n");
    if (score >= recorde && score > 0) {
        cor(C_TITULO);
        printf("  *** NOVO RECORDE! ***\n\n");
    }
    cor(C_VERDE);    printf("  [R]");
    cor(C_TEXTO);    printf(" Jogar de novo\n");
    cor(C_SCORE);    printf("  [X]");
    cor(C_TEXTO);    printf(" Sair\n");
}


int main() {        //* RESPONSAVEL POR ORGANIZAR TUDO O QUE ACONTECE NO JOGO, DESDE DE O INCIAR DO PROGAMA ATÉ O FINAL
    hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleOutputCP(65001);
    carregarRecorde();
    telaMenu();
    telaInicio();
    telaDificuldade();
    // Esconder cursor
    CONSOLE_CURSOR_INFO ci = {25, FALSE};
    SetConsoleCursorInfo(hCon, &ci);
    int jogar = 1;
    while (jogar) {
        iniciar();
        system("cls");
        while (!gameOver) {
            desenhar();
            entrada();
            logica();
            Sleep(velocidade);
        }
        telaGameOver();
        int esp = 1;
        while (esp) {
            if (_kbhit()) {
                char t = _getch();
                if (t == 'r' || t == 'R') esp = 0;
                else if (t == 'x' || t == 'X') { esp = 0; jogar = 0; }
            }
            Sleep(50);
        }
    }
    system("cls");
    cor(C_TEXTO);
    printf("\n  Obrigado por jogar, %s!\n", nomeJogador);
    printf("  Seu recorde: %d\n\n", recorde);
    return 0;
}
