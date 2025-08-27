// pacman_game.ino

// Este arquivo contém a lógica do jogo Pac-Man.
// As bibliotecas e definições de pinos e CORES (BACKGROUND_COLOR, TEXT_COLOR, etc.)
// e TILE_SIZE já estão em main.ino e são automaticamente incluídas pelo IDE do Arduino.

// --- ESTRUTURAS E VARIÁVEIS GLOBAIS ---

struct Ghost {
    int x, y, dir;
    uint16_t color;
    int speed;
    unsigned long lastMoveTime;
};

// NOVO: Máquina de estados para controlar o fluxo do jogo Pac-Man
enum PacmanGameState {
    PACMAN_PLAYING,
    PACMAN_MENU,
    PACMAN_GAME_OVER
};
PacmanGameState pacman_gameState;
bool pacman_exit_game_flag; // Flag para sair do loop principal do jogo e voltar ao menu

// Variáveis do menu de pausa
const char* const pacman_menuOptions[] = {"Continuar", "Reiniciar", "Sair"};
const int PACMAN_MENU_COUNT = 3;
int pacman_menuSelection;

const int MAZE_WIDTH_MAX = 32;
const int MAZE_HEIGHT_MAX = 22;
#define MAZE_OFFSET_X 0
#define MAZE_OFFSET_Y 20

const byte originalMaze[MAZE_HEIGHT_MAX][MAZE_WIDTH_MAX] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,2,2,2,2,2,2,2,2,2,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
    {1,2,1,1,1,2,1,1,1,2,1,2,1,1,1,2,1,1,1,1,2,1,1,1,1,2,1,1,1,1,2,1},
    {1,2,1,1,1,2,1,1,1,2,1,2,1,1,1,2,1,1,1,1,2,1,1,1,1,2,1,1,1,1,2,1},
    {1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
    {1,2,1,1,1,2,1,2,1,1,1,1,1,2,1,2,1,1,1,1,2,1,1,1,1,2,1,1,1,1,2,1},
    {1,2,2,2,2,2,1,2,2,2,2,2,2,2,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
    {1,1,1,1,1,2,1,1,1,1,1,1,1,1,1,2,1,1,1,1,1,1,1,1,1,2,1,1,1,1,1,1},
    {0,0,0,0,1,2,1,0,0,0,0,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0},
    {1,1,1,1,1,2,1,1,1,1,1,1,1,1,1,2,1,1,1,1,1,1,1,1,1,2,1,1,1,1,1,1},
    {1,2,2,2,2,2,2,2,1,0,0,0,1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
    {1,1,1,1,1,2,1,2,1,1,1,1,1,2,1,2,1,1,1,1,1,1,1,1,1,2,1,1,1,1,1,1},
    {0,0,0,0,1,2,1,2,2,2,2,2,2,2,1,2,2,2,2,2,2,2,2,2,2,2,1,0,0,0,0,0},
    {1,1,1,1,1,2,1,1,1,1,1,1,1,1,1,2,1,1,1,1,1,1,1,1,1,2,1,1,1,1,1,1},
    {1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
    {1,2,1,1,1,2,1,1,1,2,1,2,1,1,1,2,1,1,1,1,2,1,1,1,1,2,1,1,1,1,2,1},
    {1,2,2,2,1,2,2,2,2,2,1,2,2,2,2,2,1,2,2,2,2,2,2,2,2,2,1,2,2,2,2,1},
    {1,1,1,2,1,2,1,1,1,1,1,1,1,1,1,2,1,2,1,1,1,1,1,1,1,2,1,2,1,1,1,1},
    {1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
    {1,2,1,1,1,1,1,1,1,2,1,2,1,1,1,1,1,1,1,2,1,1,1,1,1,2,1,1,1,1,2,1},
    {1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

byte maze[MAZE_HEIGHT_MAX][MAZE_WIDTH_MAX];
int totalPellets;
Ghost blinky;
int pacmanX, pacmanY, pacmanDir, scorePacman;
unsigned long lastPacmanMoveTime;
int pacmanSpeed = 150;
bool pacmanMouthOpen = true;
unsigned long lastMouthToggleTime;
const int MOUTH_TOGGLE_SPEED = 70;

// --- PROTÓTIPOS ---
void setupPacmanGame();
void loopPacmanGame();
void showPacmanSplashScreen();
void drawMaze();
void drawPacman();
void movePacman();
void checkPacmanInput();
void drawPacmanScore();
void endGamePacman(bool won);
void countAndResetPellets();
void drawGhost(const Ghost& g);
void moveGhost(Ghost& g);
bool isPathClear(int x, int y, int dir);
void checkPacmanGhostCollision();
void pacman_runMenu();
void pacman_drawMenu(int previousSelection);
void pacman_redrawAll();

// --- FUNÇÕES PRINCIPAIS ---

/** @brief Ponto de entrada do jogo, exibe a tela inicial. */
void showPacmanSplashScreen() {
    tft.fillScreen(BACKGROUND_COLOR);
    tft.setCursor(tft.width() / 2 - 70, tft.height() / 2 - 20);
    tft.setTextColor(PACMAN_COLOR);
    tft.setTextSize(3);
    tft.println("PAC-MAN");
    tft.setCursor(tft.width() / 2 - 100, tft.height() / 2 + 20);
    tft.setTextColor(TEXT_COLOR);
    tft.setTextSize(1);
    tft.println("Pressione qualquer botao para iniciar");
    while (true) {
        if (digitalRead(BTN_UP) == LOW || digitalRead(BTN_DOWN) == LOW ||
            digitalRead(BTN_LEFT) == LOW || digitalRead(BTN_RIGHT) == LOW
            #ifdef BTN_SELECT
            || digitalRead(BTN_SELECT) == LOW
            #endif
           ) { break; }
        delay(50);
    }
    setupPacmanGame();
    loopPacmanGame();
}

/** @brief Configura ou reinicia o estado do jogo. */
void setupPacmanGame() {
    tft.fillScreen(BACKGROUND_COLOR);
    scorePacman = 0;
    pacmanSpeed = 150;
    pacman_exit_game_flag = false;

    countAndResetPellets();

    pacmanX = MAZE_OFFSET_X + TILE_SIZE;
    pacmanY = MAZE_OFFSET_Y + TILE_SIZE;
    pacmanDir = 1;
    lastPacmanMoveTime = millis();
    lastMouthToggleTime = millis();

    blinky.x = MAZE_OFFSET_X + 15 * TILE_SIZE;
    blinky.y = MAZE_OFFSET_Y + 10 * TILE_SIZE;
    blinky.dir = 0;
    blinky.color = ILI9341_RED;
    blinky.speed = 200;
    blinky.lastMoveTime = millis();

    drawPacmanScore();
    pacman_redrawAll(); // Desenha o estado inicial completo
    pacman_gameState = PACMAN_PLAYING;
}

/** @brief Loop principal do jogo, agora baseado em estados. (CORRIGIDO) */
void loopPacmanGame() {
    while (!pacman_exit_game_flag) {
        switch (pacman_gameState) {
            case PACMAN_PLAYING:
                checkPacmanInput();
                
                if (millis() - lastPacmanMoveTime > pacmanSpeed) {
                    movePacman();
                    if (pacman_gameState == PACMAN_GAME_OVER) break; // Sai se venceu
                    
                    checkPacmanGhostCollision();
                    if (pacman_gameState == PACMAN_GAME_OVER) break; // Sai se colidiu após mover
                    
                    lastPacmanMoveTime = millis();
                }

                if (millis() - blinky.lastMoveTime > blinky.speed) {
                    moveGhost(blinky);
                    
                    checkPacmanGhostCollision();
                    if (pacman_gameState == PACMAN_GAME_OVER) break; // Sai se colidiu após o fantasma mover
                    
                    blinky.lastMoveTime = millis();
                }

                if (millis() - lastMouthToggleTime > MOUTH_TOGGLE_SPEED) {
                    pacmanMouthOpen = !pacmanMouthOpen;
                    drawPacman();
                    lastMouthToggleTime = millis();
                }
                break;

            case PACMAN_MENU:
                pacman_runMenu();
                break;

            case PACMAN_GAME_OVER:
                delay(500);
                while (digitalRead(BTN_UP) == HIGH && digitalRead(BTN_DOWN) == HIGH &&
                       digitalRead(BTN_LEFT) == HIGH && digitalRead(BTN_RIGHT) == HIGH
                       #ifdef BTN_SELECT
                       && digitalRead(BTN_SELECT) == HIGH
                       #endif
                      ) { delay(50); }
                pacman_exit_game_flag = true;
                break;
        }
        delay(10);
    }
}

/** @brief Lida com a entrada dos botões durante o jogo, incluindo o de pausa. */
void checkPacmanInput() {
    #ifdef BTN_SELECT
    if (digitalRead(BTN_SELECT) == LOW) {
        delay(50);
        if (digitalRead(BTN_SELECT) == LOW) {
            pacman_gameState = PACMAN_MENU;
            while (digitalRead(BTN_SELECT) == LOW) { delay(10); }
            return;
        }
    }
    #endif

    int currentGridX = (pacmanX - MAZE_OFFSET_X) / TILE_SIZE;
    int currentGridY = (pacmanY - MAZE_OFFSET_Y) / TILE_SIZE;
    int newDir = pacmanDir;

    if (digitalRead(BTN_UP) == LOW) { newDir = 0; }
    else if (digitalRead(BTN_DOWN) == LOW) { newDir = 2; }
    else if (digitalRead(BTN_LEFT) == LOW) { newDir = 3; }
    else if (digitalRead(BTN_RIGHT) == LOW) { newDir = 1; }

    if (isPathClear(currentGridX, currentGridY, newDir)) {
        pacmanDir = newDir;
    }
}

// --- FUNÇÕES DE LÓGICA E DESENHO ---

void movePacman() {
    int gridX = (pacmanX - MAZE_OFFSET_X) / TILE_SIZE;
    int gridY = (pacmanY - MAZE_OFFSET_Y) / TILE_SIZE;
    if (!isPathClear(gridX, gridY, pacmanDir)) return;

    tft.fillRect(pacmanX, pacmanY, TILE_SIZE, TILE_SIZE, BACKGROUND_COLOR);
    switch (pacmanDir) {
        case 0: pacmanY -= TILE_SIZE; break;
        case 1: pacmanX += TILE_SIZE; break;
        case 2: pacmanY += TILE_SIZE; break;
        case 3: pacmanX -= TILE_SIZE; break;
    }
    int newGridX = (pacmanX - MAZE_OFFSET_X) / TILE_SIZE;
    int newGridY = (pacmanY - MAZE_OFFSET_Y) / TILE_SIZE;
    if (maze[newGridY][newGridX] == 2) {
        maze[newGridY][newGridX] = 0;
        scorePacman += 10;
        totalPellets--;
        drawPacmanScore();
        if (totalPellets <= 0) {
            endGamePacman(true);
            return;
        }
    }
    drawPacman();
}

void moveGhost(Ghost& g) {
    int gX = (g.x - MAZE_OFFSET_X) / TILE_SIZE;
    int gY = (g.y - MAZE_OFFSET_Y) / TILE_SIZE;
    int pX = (pacmanX - MAZE_OFFSET_X) / TILE_SIZE;
    int pY = (pacmanY - MAZE_OFFSET_Y) / TILE_SIZE;

    int desiredDir = -1;
    int dx = pX - gX, dy = pY - gY;
    if (abs(dx) > abs(dy)) { desiredDir = (dx > 0) ? 1 : 3; }
    else { desiredDir = (dy > 0) ? 2 : 0; }

    int chosenDir = -1;
    if (desiredDir != -1 && isPathClear(gX, gY, desiredDir)) {
        chosenDir = desiredDir;
    } else {
        int dirs[] = {0, 1, 2, 3};
        for (int i=0; i<4; i++) { int r=random(i,4); int t=dirs[i]; dirs[i]=dirs[r]; dirs[r]=t; } // Shuffle
        for (int i=0; i<4; i++) {
            if (isPathClear(gX, gY, dirs[i]) && (dirs[i] != (g.dir + 2) % 4)) {
                chosenDir = dirs[i];
                break;
            }
        }
        if (chosenDir == -1 && isPathClear(gX, gY, (g.dir + 2) % 4)) {
             chosenDir = (g.dir + 2) % 4;
        }
    }

    if (chosenDir != -1) {
        g.dir = chosenDir;
        tft.fillRect(g.x, g.y, TILE_SIZE, TILE_SIZE, BACKGROUND_COLOR);
        if (maze[gY][gX] == 2) {
            tft.fillCircle(g.x + TILE_SIZE / 2, g.y + TILE_SIZE / 2, TILE_SIZE / 4, PELLET_COLOR);
        }
        switch (g.dir) {
            case 0: g.y -= TILE_SIZE; break;
            case 1: g.x += TILE_SIZE; break;
            case 2: g.y += TILE_SIZE; break;
            case 3: g.x -= TILE_SIZE; break;
        }
        drawGhost(g);
    }
}

void checkPacmanGhostCollision() {
    int pGridX = (pacmanX - MAZE_OFFSET_X) / TILE_SIZE;
    int pGridY = (pacmanY - MAZE_OFFSET_Y) / TILE_SIZE;
    int gGridX = (blinky.x - MAZE_OFFSET_X) / TILE_SIZE;
    int gGridY = (blinky.y - MAZE_OFFSET_Y) / TILE_SIZE;
    if (pGridX == gGridX && pGridY == gGridY) {
        endGamePacman(false);
    }
}

void drawPacman() {
    int centerX = pacmanX + TILE_SIZE / 2;
    int centerY = pacmanY + TILE_SIZE / 2;
    int radius = TILE_SIZE / 2 - 1;
    tft.fillCircle(centerX, centerY, radius, PACMAN_COLOR);
    if (pacmanMouthOpen) {
        int m = TILE_SIZE / 2;
        switch (pacmanDir) {
            case 0: tft.fillTriangle(centerX, centerY, centerX - m, centerY - radius, centerX + m, centerY - radius, BACKGROUND_COLOR); break;
            case 1: tft.fillTriangle(centerX, centerY, centerX + radius, centerY - m, centerX + radius, centerY + m, BACKGROUND_COLOR); break;
            case 2: tft.fillTriangle(centerX, centerY, centerX - m, centerY + radius, centerX + m, centerY + radius, BACKGROUND_COLOR); break;
            case 3: tft.fillTriangle(centerX, centerY, centerX - radius, centerY - m, centerX - radius, centerY + m, BACKGROUND_COLOR); break;
        }
    }
}

void drawMaze() {
    for (int y = 0; y < MAZE_HEIGHT_MAX; y++) {
        for (int x = 0; x < MAZE_WIDTH_MAX; x++) {
            int scrX = MAZE_OFFSET_X + x * TILE_SIZE;
            int scrY = MAZE_OFFSET_Y + y * TILE_SIZE;
            if (maze[y][x] == 1) { tft.fillRect(scrX, scrY, TILE_SIZE, TILE_SIZE, WALL_COLOR); }
            else if (maze[y][x] == 2) { tft.fillCircle(scrX + TILE_SIZE / 2, scrY + TILE_SIZE / 2, TILE_SIZE / 4, PELLET_COLOR); }
            else { tft.fillRect(scrX, scrY, TILE_SIZE, TILE_SIZE, BACKGROUND_COLOR); }
        }
    }
}

void drawGhost(const Ghost& g) {
    tft.fillCircle(g.x + TILE_SIZE / 2, g.y + TILE_SIZE / 2, TILE_SIZE / 3, g.color);
}

void drawPacmanScore() {
    tft.fillRect(0, 0, tft.width(), MAZE_OFFSET_Y - 1, BACKGROUND_COLOR);
    tft.setCursor(5, 5);
    tft.setTextColor(TEXT_COLOR);
    tft.setTextSize(2);
    tft.print("Pontos: ");
    tft.print(scorePacman);
}

void countAndResetPellets() {
    totalPellets = 0;
    for (int y = 0; y < MAZE_HEIGHT_MAX; y++) {
        for (int x = 0; x < MAZE_WIDTH_MAX; x++) {
            maze[y][x] = originalMaze[y][x];
            if (maze[y][x] == 2) { totalPellets++; }
        }
    }
}

bool isPathClear(int x, int y, int dir) {
    switch (dir) {
        case 0: y--; break;
        case 1: x++; break;
        case 2: y++; break;
        case 3: x--; break;
    }
    return (x >= 0 && x < MAZE_WIDTH_MAX && y >= 0 && y < MAZE_HEIGHT_MAX && maze[y][x] != 1);
}

void endGamePacman(bool won) {
    pacman_gameState = PACMAN_GAME_OVER; // Muda o estado
    tft.fillScreen(BACKGROUND_COLOR);
    int16_t x1, y1;
    uint16_t w, h;
    tft.setTextSize(3);
    tft.setTextColor(won ? ILI9341_GREEN : ILI9341_RED);
    const char* msg = won ? "VOCE VENCEU!" : "GAME OVER!";
    tft.getTextBounds(msg, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2 - 40);
    tft.println(msg);
    tft.setTextSize(2);
    tft.setTextColor(TEXT_COLOR);
    String scoreMsg = "Pontos: " + String(scorePacman);
    tft.getTextBounds(scoreMsg, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2 + 0);
    tft.println(scoreMsg);
    tft.setTextSize(1);
    const char* restartMsg = "Pressione qualquer botao para retornar";
    tft.getTextBounds(restartMsg, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2 + 40);
    tft.println(restartMsg);
}

// --- FUNÇÕES DO MENU DE PAUSA E REDRAW ---

void pacman_redrawAll() {
    drawMaze();
    drawPacman();
    drawGhost(blinky);
}

void pacman_runMenu() {
    pacman_menuSelection = 0;
    int previousSelection = -1;
    pacman_drawMenu(previousSelection);
    previousSelection = pacman_menuSelection;
    while (pacman_gameState == PACMAN_MENU) {
        bool selectionChanged = false;
        if (digitalRead(BTN_DOWN) == LOW) {
            delay(50);
            if(digitalRead(BTN_DOWN) == LOW) {
                pacman_menuSelection = (pacman_menuSelection + 1) % PACMAN_MENU_COUNT;
                selectionChanged = true;
                while(digitalRead(BTN_DOWN) == LOW) delay(10);
            }
        }
        if (digitalRead(BTN_UP) == LOW) {
            delay(50);
            if(digitalRead(BTN_UP) == LOW) {
                pacman_menuSelection = (pacman_menuSelection - 1 + PACMAN_MENU_COUNT) % PACMAN_MENU_COUNT;
                selectionChanged = true;
                while(digitalRead(BTN_UP) == LOW) delay(10);
            }
        }
        if (selectionChanged) {
            pacman_drawMenu(previousSelection);
            previousSelection = pacman_menuSelection;
        }
        #ifdef BTN_SELECT
        if (digitalRead(BTN_SELECT) == LOW) {
            delay(50);
            if(digitalRead(BTN_SELECT) == LOW) {
                switch (pacman_menuSelection) {
                    case 0: // Continuar
                        pacman_gameState = PACMAN_PLAYING;
                        tft.fillScreen(BACKGROUND_COLOR); // Limpa a tela
                        drawPacmanScore();
                        pacman_redrawAll(); // Redesenha tudo
                        lastPacmanMoveTime = millis(); // Reseta timers
                        blinky.lastMoveTime = millis();
                        lastMouthToggleTime = millis();
                        break;
                    case 1: // Reiniciar
                        setupPacmanGame(); // Reinicia o jogo (já muda o estado para PLAYING)
                        break;
                    case 2: // Sair
                        pacman_exit_game_flag = true;
                        pacman_gameState = PACMAN_PLAYING; // Apenas para quebrar o loop do menu
                        break;
                }
                while(digitalRead(BTN_SELECT) == LOW) delay(10);
            }
        }
        #endif
        delay(20);
    }
}

void pacman_drawMenu(int previousSelection) {
    int menuWidth = 150, menuHeight = 100;
    int menuX = (tft.width() - menuWidth) / 2;
    int menuY = (tft.height() - menuHeight) / 2;
    int itemHeight = 20;

    if (previousSelection == -1) { // Desenha a caixa de fundo apenas na primeira vez
        tft.fillRect(menuX, menuY, menuWidth, menuHeight, ILI9341_DARKGREY);
        tft.drawRect(menuX, menuY, menuWidth, menuHeight, ILI9341_WHITE);
    }

    tft.setTextSize(2);
    for (int i = 0; i < PACMAN_MENU_COUNT; i++) {
        int itemY = menuY + 15 + (i * (itemHeight + 5));
        uint16_t bgColor, txColor;
        
        if (i == pacman_menuSelection) {
            bgColor = ILI9341_WHITE;
            txColor = ILI9341_BLACK;
        } else {
            bgColor = ILI9341_DARKGREY;
            txColor = ILI9341_WHITE;
        }

        bool needsRedraw = false;
        if (previousSelection == -1) { // Desenha tudo na primeira vez
            needsRedraw = true;
        } else if (i == previousSelection || i == pacman_menuSelection) { // Só redesenha o que mudou
            needsRedraw = true;
        }

        if(needsRedraw) {
            tft.setTextColor(txColor, bgColor);
            // Preenche um retângulo para garantir que a área do texto antigo seja limpa
            tft.fillRect(menuX + 1, itemY - 2, menuWidth - 2, itemHeight, bgColor);
            tft.setCursor(menuX + 15, itemY);
            tft.print(pacman_menuOptions[i]);
        }
    }
}
