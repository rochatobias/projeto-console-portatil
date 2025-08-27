// --- Definições específicas do Pong ---
#define PONG_PADDLE_WIDTH 8
#define PONG_PADDLE_HEIGHT 45
#define PONG_BALL_SIZE 8
#define PONG_PADDLE_COLOR SNAKE_COLOR // Reutilizando cores globais
#define PONG_BALL_COLOR FOOD_COLOR
#define PONG_CENTER_LINE_COLOR 0x39E7

// --- Constantes de Ajuste do Jogo ---
const int PONG_PADDLE_SPEED = 5;
const int PONG_INITIAL_BALL_SPEED_X = 2;
const int PONG_INITIAL_BALL_SPEED_Y = 2;
const int PONG_MAX_BALL_SPEED = 8;
const int PONG_WINNING_SCORE = 5;
const unsigned long PONG_GAME_START_DELAY_MS = 500;

// --- Estados do Jogo ---
enum PongGameState {
    PONG_PLAYING,
    PONG_MENU,
    PONG_GAME_OVER
};

// --- Estrutura para os dados do jogo ---
typedef struct {
    int playerPaddleY, cpuPaddleY;
    int ballX, ballY, ballVX, ballVY;
    int playerScore, cpuScore;
    unsigned long lastMoveTime;
    int gameSpeedMs;
    PongGameState currentState;
} PongGameData;

PongGameData pong_gameData;
bool pong_exit_game_flag; // Flag para sair do loop principal

// --- Variáveis do Menu ---
const char* const pong_menuOptions[] = {"Continuar", "Reiniciar", "Sair"};
const int PONG_MENU_COUNT = 3;
int pong_menuSelection;

// --- Protótipos das Funções ---
void showPongSplashScreen();
void pong_setupGame();
void pong_loopGame();
void pong_handleInput();
void pong_updateGame();
void pong_drawGame();
void pong_resetBall(int direction);
void pong_drawScore();
void pong_endGame(bool playerWon);
void pong_drawDottedLine(int x, int y1, int y2, int dotLength, int gapLength, uint16_t color);
void pong_runMenu();
void pong_drawMenu(int previousSelection);
void pong_redrawAll();

/** @brief Ponto de entrada do jogo, exibe a tela inicial. */
void showPongSplashScreen() {
    tft.fillScreen(BACKGROUND_COLOR);
    tft.setTextColor(PONG_PADDLE_COLOR);
    tft.setTextSize(3);
    const char* title = "PONG";
    int16_t x1, y1;
    uint16_t w, h;
    tft.getTextBounds(title, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2 - 20);
    tft.println(title);

    tft.setTextColor(TEXT_COLOR);
    tft.setTextSize(1);
    const char* message = "Pressione qualquer botao para iniciar";
    tft.getTextBounds(message, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2 + 20);
    tft.println(message);

    while (digitalRead(BTN_UP) == HIGH && digitalRead(BTN_DOWN) == HIGH &&
           digitalRead(BTN_LEFT) == HIGH && digitalRead(BTN_RIGHT) == HIGH
           #ifdef BTN_SELECT
           && digitalRead(BTN_SELECT) == HIGH
           #endif
          ) { delay(50); }
    
    pong_setupGame();
    pong_loopGame();
}

/** @brief Configura ou reinicia o estado do jogo. */
void pong_setupGame() {
    pong_exit_game_flag = false;
    pong_gameData.playerScore = 0;
    pong_gameData.cpuScore = 0;
    pong_gameData.gameSpeedMs = 15;
    pong_gameData.playerPaddleY = (tft.height() - PONG_PADDLE_HEIGHT) / 2;
    pong_gameData.cpuPaddleY = (tft.height() - PONG_PADDLE_HEIGHT) / 2;

    pong_redrawAll(); // Desenha o estado inicial
    pong_resetBall((random(2) == 0) ? 1 : -1); // Inicia a bola
    pong_gameData.currentState = PONG_PLAYING;
}

/** @brief Loop principal do jogo, agora baseado em estados. */
void pong_loopGame() {
    while (!pong_exit_game_flag) {
        switch (pong_gameData.currentState) {
            case PONG_PLAYING:
                pong_handleInput();
                if (millis() - pong_gameData.lastMoveTime > pong_gameData.gameSpeedMs) {
                    pong_updateGame();
                    if (pong_gameData.currentState == PONG_PLAYING) {
                        pong_drawGame();
                    }
                    pong_gameData.lastMoveTime = millis();
                }
                break;

            case PONG_MENU:
                pong_runMenu();
                break;

            case PONG_GAME_OVER:
                delay(500);
                while (digitalRead(BTN_UP) == HIGH && digitalRead(BTN_DOWN) == HIGH &&
                       digitalRead(BTN_LEFT) == HIGH && digitalRead(BTN_RIGHT) == HIGH
                       #ifdef BTN_SELECT
                       && digitalRead(BTN_SELECT) == HIGH
                       #endif
                      ) { delay(50); }
                pong_exit_game_flag = true;
                break;
        }
        delay(5);
    }
}

/** @brief Lida com a entrada dos botões durante o jogo. */
void pong_handleInput() {
    #ifdef BTN_SELECT
    if (digitalRead(BTN_SELECT) == LOW) {
        delay(50);
        if (digitalRead(BTN_SELECT) == LOW) {
            pong_gameData.currentState = PONG_MENU;
            while (digitalRead(BTN_SELECT) == LOW) { delay(10); }
            return;
        }
    }
    #endif

    if (digitalRead(BTN_UP) == LOW) {
        pong_gameData.playerPaddleY -= PONG_PADDLE_SPEED;
        if (pong_gameData.playerPaddleY < MAZE_OFFSET_Y) {
            pong_gameData.playerPaddleY = MAZE_OFFSET_Y;
        }
    } else if (digitalRead(BTN_DOWN) == LOW) {
        pong_gameData.playerPaddleY += PONG_PADDLE_SPEED;
        if (pong_gameData.playerPaddleY + PONG_PADDLE_HEIGHT > tft.height()) {
            pong_gameData.playerPaddleY = tft.height() - PONG_PADDLE_HEIGHT;
        }
    }
}

/** @brief Atualiza a lógica do jogo (movimento, colisões). */
void pong_updateGame() {
    pong_gameData.ballX += pong_gameData.ballVX;
    pong_gameData.ballY += pong_gameData.ballVY;

    int cpuPaddleCenter = pong_gameData.cpuPaddleY + PONG_PADDLE_HEIGHT / 2;
    if (cpuPaddleCenter < pong_gameData.ballY) {
        pong_gameData.cpuPaddleY += PONG_PADDLE_SPEED - 1; // IA um pouco mais lenta
    } else if (cpuPaddleCenter > pong_gameData.ballY) {
        pong_gameData.cpuPaddleY -= PONG_PADDLE_SPEED - 1;
    }
    if (pong_gameData.cpuPaddleY < MAZE_OFFSET_Y) pong_gameData.cpuPaddleY = MAZE_OFFSET_Y;
    if (pong_gameData.cpuPaddleY + PONG_PADDLE_HEIGHT > tft.height()) pong_gameData.cpuPaddleY = tft.height() - PONG_PADDLE_HEIGHT;

    if (pong_gameData.ballY <= MAZE_OFFSET_Y || pong_gameData.ballY + PONG_BALL_SIZE >= tft.height()) {
        pong_gameData.ballVY *= -1;
    }

    if ((pong_gameData.ballX <= PONG_PADDLE_WIDTH) && (pong_gameData.ballY + PONG_BALL_SIZE >= pong_gameData.playerPaddleY) && (pong_gameData.ballY <= pong_gameData.playerPaddleY + PONG_PADDLE_HEIGHT)) {
        pong_gameData.ballVX *= -1;
        pong_gameData.ballX = PONG_PADDLE_WIDTH;
    }
    if ((pong_gameData.ballX + PONG_BALL_SIZE >= tft.width() - PONG_PADDLE_WIDTH) && (pong_gameData.ballY + PONG_BALL_SIZE >= pong_gameData.cpuPaddleY) && (pong_gameData.ballY <= pong_gameData.cpuPaddleY + PONG_PADDLE_HEIGHT)) {
        pong_gameData.ballVX *= -1;
        pong_gameData.ballX = tft.width() - PONG_PADDLE_WIDTH - PONG_BALL_SIZE;
    }

    if (pong_gameData.ballX < 0) {
        pong_gameData.cpuScore++;
        if (pong_gameData.cpuScore >= PONG_WINNING_SCORE) { pong_endGame(false); }
        else { pong_drawScore(); pong_resetBall(1); }
    }
    if (pong_gameData.ballX + PONG_BALL_SIZE > tft.width()) {
        pong_gameData.playerScore++;
        if (pong_gameData.playerScore >= PONG_WINNING_SCORE) { pong_endGame(true); }
        else { pong_drawScore(); pong_resetBall(-1); }
    }
}

/** @brief Desenha os elementos do jogo que mudam a cada frame. */
void pong_drawGame() {
    static int lastPlayerY = -1, lastCpuY = -1, lastBallX = -1, lastBallY = -1;

    // --- ETAPA 1: APAGAR OS ELEMENTOS MÓVEIS ---
    tft.fillRect(lastBallX, lastBallY, PONG_BALL_SIZE, PONG_BALL_SIZE, BACKGROUND_COLOR);
    if (lastPlayerY != pong_gameData.playerPaddleY) {
        tft.fillRect(0, lastPlayerY, PONG_PADDLE_WIDTH, PONG_PADDLE_HEIGHT, BACKGROUND_COLOR);
    }
    if (lastCpuY != pong_gameData.cpuPaddleY) {
        tft.fillRect(tft.width() - PONG_PADDLE_WIDTH, lastCpuY, PONG_PADDLE_WIDTH, PONG_PADDLE_HEIGHT, BACKGROUND_COLOR);
    }

    // --- ETAPA 2: REPARAR O CENÁRIO ESTÁTICO ---
    pong_drawDottedLine(tft.width() / 2, MAZE_OFFSET_Y, tft.height(), 10, 5, PONG_CENTER_LINE_COLOR);

    // --- ETAPA 3: DESENHAR OS ELEMENTOS NAS NOVAS POSIÇÕES ---
    tft.fillRect(0, pong_gameData.playerPaddleY, PONG_PADDLE_WIDTH, PONG_PADDLE_HEIGHT, PONG_PADDLE_COLOR);
    tft.fillRect(tft.width() - PONG_PADDLE_WIDTH, pong_gameData.cpuPaddleY, PONG_PADDLE_WIDTH, PONG_PADDLE_HEIGHT, PONG_PADDLE_COLOR);
    tft.fillRect(pong_gameData.ballX, pong_gameData.ballY, PONG_BALL_SIZE, PONG_BALL_SIZE, PONG_BALL_COLOR);

    // --- ETAPA 4: ATUALIZAR AS POSIÇÕES ANTIGAS ---
    lastPlayerY = pong_gameData.playerPaddleY;
    lastCpuY = pong_gameData.cpuPaddleY;
    lastBallX = pong_gameData.ballX;
    lastBallY = pong_gameData.ballY;
}

/** @brief Redesenha todos os elementos estáticos e dinâmicos do jogo. */
void pong_redrawAll() {
    tft.fillScreen(BACKGROUND_COLOR);
    pong_drawScore();
    pong_drawDottedLine(tft.width() / 2, MAZE_OFFSET_Y, tft.height(), 10, 5, PONG_CENTER_LINE_COLOR);
    tft.fillRect(0, pong_gameData.playerPaddleY, PONG_PADDLE_WIDTH, PONG_PADDLE_HEIGHT, PONG_PADDLE_COLOR);
    tft.fillRect(tft.width() - PONG_PADDLE_WIDTH, pong_gameData.cpuPaddleY, PONG_PADDLE_WIDTH, PONG_PADDLE_HEIGHT, PONG_PADDLE_COLOR);
    tft.fillRect(pong_gameData.ballX, pong_gameData.ballY, PONG_BALL_SIZE, PONG_BALL_SIZE, PONG_BALL_COLOR);
}

/** @brief Reposiciona a bola no centro após um ponto. */
void pong_resetBall(int direction) {
    pong_redrawAll(); // Redesenha tudo para limpar a tela de qualquer artefato.
    pong_gameData.ballX = tft.width() / 2 - PONG_BALL_SIZE / 2;
    pong_gameData.ballY = tft.height() / 2 - PONG_BALL_SIZE / 2;
    pong_gameData.ballVX = direction * PONG_INITIAL_BALL_SPEED_X;
    pong_gameData.ballVY = (random(2) == 0) ? PONG_INITIAL_BALL_SPEED_Y : -PONG_INITIAL_BALL_SPEED_Y;
    delay(PONG_GAME_START_DELAY_MS);
    pong_gameData.lastMoveTime = millis();
}

/** @brief Desenha as pontuações. */
void pong_drawScore() {
    tft.fillRect(0, 0, tft.width(), MAZE_OFFSET_Y - 1, BACKGROUND_COLOR);
    tft.setCursor(5, 5);
    tft.setTextColor(TEXT_COLOR);
    tft.setTextSize(2);
    tft.print("P1: ");
    tft.print(pong_gameData.playerScore);
    tft.setCursor(tft.width() - 80, 5);
    tft.print("CPU: ");
    tft.print(pong_gameData.cpuScore);
}

/** @brief Encerra o jogo e exibe a tela final. */
void pong_endGame(bool playerWon) {
    pong_gameData.currentState = PONG_GAME_OVER;
    tft.fillScreen(BACKGROUND_COLOR);
    int16_t x1, y1;
    uint16_t w, h;
    tft.setTextColor(ILI9341_RED);
    tft.setTextSize(3);
    const char* gameOverText = "GAME OVER";
    tft.getTextBounds(gameOverText, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2 - 40);
    tft.println(gameOverText);
    tft.setTextColor(playerWon ? ILI9341_GREEN : ILI9341_CYAN);
    tft.setTextSize(2);
    String winnerText = playerWon ? "Voce Venceu!" : "CPU Venceu!";
    tft.getTextBounds(winnerText, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2);
    tft.println(winnerText);
    tft.setTextSize(1);
    const char* returnMessage = "Pressione qualquer botao para retornar";
    tft.getTextBounds(returnMessage, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2 + 40);
    tft.println(returnMessage);
}

/** @brief Desenha uma linha vertical pontilhada. */
void pong_drawDottedLine(int x, int y1, int y2, int dotLength, int gapLength, uint16_t color) {
    for (int y = y1; y < y2; y += (dotLength + gapLength)) {
        tft.drawFastVLine(x, y, dotLength, color);
    }
}

// --- FUNÇÕES DO MENU DE PAUSA ---

/** @brief Lida com a lógica e o loop do menu de pausa. */
void pong_runMenu() {
    pong_menuSelection = 0;
    int previousSelection = -1;
    pong_drawMenu(previousSelection);
    previousSelection = pong_menuSelection;
    while (pong_gameData.currentState == PONG_MENU) {
        bool selectionChanged = false;
        if (digitalRead(BTN_DOWN) == LOW) {
            delay(50);
            if(digitalRead(BTN_DOWN) == LOW) {
                pong_menuSelection = (pong_menuSelection + 1) % PONG_MENU_COUNT;
                selectionChanged = true;
                while(digitalRead(BTN_DOWN) == LOW) delay(10);
            }
        }
        if (digitalRead(BTN_UP) == LOW) {
            delay(50);
            if(digitalRead(BTN_UP) == LOW) {
                pong_menuSelection = (pong_menuSelection - 1 + PONG_MENU_COUNT) % PONG_MENU_COUNT;
                selectionChanged = true;
                while(digitalRead(BTN_UP) == LOW) delay(10);
            }
        }
        if (selectionChanged) {
            pong_drawMenu(previousSelection);
            previousSelection = pong_menuSelection;
        }
        #ifdef BTN_SELECT
        if (digitalRead(BTN_SELECT) == LOW) {
            delay(50);
            if(digitalRead(BTN_SELECT) == LOW) {
                switch (pong_menuSelection) {
                    case 0: // Continuar
                        pong_gameData.currentState = PONG_PLAYING;
                        pong_redrawAll();
                        pong_gameData.lastMoveTime = millis();
                        break;
                    case 1: // Reiniciar
                        pong_setupGame();
                        break;
                    case 2: // Sair
                        pong_exit_game_flag = true;
                        pong_gameData.currentState = PONG_PLAYING; // Para quebrar o loop do menu
                        break;
                }
                while(digitalRead(BTN_SELECT) == LOW) delay(10);
            }
        }
        #endif
        delay(20);
    }
}

/** @brief Desenha o menu de pausa na tela. */
void pong_drawMenu(int previousSelection) {
    int menuWidth = 150, menuHeight = 100;
    int menuX = (tft.width() - menuWidth) / 2;
    int menuY = (tft.height() - menuHeight) / 2;
    int itemHeight = 20;

    if (previousSelection == -1) {
        tft.fillRect(menuX, menuY, menuWidth, menuHeight, ILI9341_DARKGREY);
        tft.drawRect(menuX, menuY, menuWidth, menuHeight, ILI9341_WHITE);
    }
    tft.setTextSize(2);
    for (int i = 0; i < PONG_MENU_COUNT; i++) {
        int itemY = menuY + 15 + (i * (itemHeight + 5));
        uint16_t bgColor = (i == pong_menuSelection) ? ILI9341_WHITE : ILI9341_DARKGREY;
        uint16_t txColor = (i == pong_menuSelection) ? ILI9341_BLACK : ILI9341_WHITE;

        if (previousSelection != -1) {
            if (i == previousSelection || i == pong_menuSelection) {
                 tft.setTextColor(txColor, bgColor);
                 tft.setCursor(menuX + 15, itemY);
                 tft.print(pong_menuOptions[i]);
            }
        } else {
            tft.setTextColor(txColor, bgColor);
            tft.setCursor(menuX + 15, itemY);
            tft.print(pong_menuOptions[i]);
        }
    }
}