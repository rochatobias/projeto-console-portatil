// snake_game.ino

/**
 * =====================================================================================
 * NOTA: Este arquivo depende de definições e bibliotecas incluídas em seu arquivo principal (main.ino).
 * Certifique-se de que as seguintes bibliotecas e definições estejam presentes:
 *
 * #include <Adafruit_GFX.h>
 * #include <Adafruit_ILI9341.h>
 * #include <deque> // Para usar std::deque
 *
 * // Definições de Pinos dos Botões (ex: BTN_UP, BTN_DOWN, BTN_SELECT)
 * // Definições de Cores (ex: BACKGROUND_COLOR, SNAKE_COLOR, etc.)
 * // Definições de Constantes do Jogo (ex: TILE_SIZE, MAZE_OFFSET_Y)
 * // Objeto da Tela (ex: Adafruit_ILI9341 tft = ...)
 * =====================================================================================
 */

// --- Sprites (Bitmaps) [Mesmos da versão anterior] ---
const uint8_t snakeHeadUpBitmap[] PROGMEM = {0b00111100,0,0b01111110,0,0b11011011,0,0b11011011,0,0b11100111,0,0b11111111,0,0b01111110,0,0b00111100,0,0b00011000,0,0b00000000,0};
const uint8_t snakeHeadDownBitmap[] PROGMEM = {0b00000000,0,0b00011000,0,0b00111100,0,0b01111110,0,0b11111111,0,0b11100111,0,0b11011011,0,0b11011011,0,0b01111110,0,0b00111100,0};
const uint8_t snakeHeadLeftBitmap[] PROGMEM = {0b00111100,0,0b01111110,0,0b11001111,0,0b11011111,0,0b11111111,0,0b11111111,0,0b11011111,0,0b11001111,0,0b01111110,0,0b00111100,0};
const uint8_t snakeHeadRightBitmap[] PROGMEM = {0b00111100,0,0b01111110,0,0b11110011,0,0b11111011,0,0b11111111,0,0b11111111,0,0b11111011,0,0b11110011,0,0b01111110,0,0b00111100,0};
const uint8_t snakeBodyBitmap[] PROGMEM = {0b00111100,0,0b01111110,0,0b01111110,0,0b01111110,0,0b01111110,0,0b01111110,0,0b01111110,0,0b01111110,0,0b01111110,0,0b00111100,0};


// --- Estruturas e Variáveis do Jogo ---

struct SnakeSegment { int x; int y; };

// **NOVO**: Máquina de estados para controlar o fluxo do jogo
enum GameState { STATE_PLAYING, STATE_MENU, STATE_GAME_OVER };
GameState snake_gameState;

std::deque<SnakeSegment> snake_snake;
int snake_foodX, snake_foodY;
int snake_direction;
int snake_score;
unsigned long snake_lastMoveTime;
int snake_gameSpeed;

// Variáveis para o menu de pausa
const char* const snake_menuOptions[] = {"Continuar", "Reiniciar", "Sair"};
const int SNAKE_MENU_COUNT = 3;
int snake_menuSelection;
bool snake_exit_loop_flag; // Flag para sair do loop principal do jogo

// --- Protótipos das Funções ---
void showSnakeSplashScreen();
void snake_setupGame();
void snake_loopGame();
void snake_handleGameInput();
void snake_updateGame();
void snake_drawGame();
void snake_generateFood();
void snake_drawScore();
void snake_drawEndScreen();
void snake_runMenu();
void snake_drawMenu(int previousSelection);
void snake_redrawAll();

/**
 * @brief Tela de apresentação do jogo. Ponto de entrada.
 */
void showSnakeSplashScreen() {
    tft.fillScreen(BACKGROUND_COLOR);
    int16_t x1, y1;
    uint16_t w, h;

    tft.setTextColor(SNAKE_COLOR);
    tft.setTextSize(3);
    const char* title = "SNAKE";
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
    
    snake_setupGame();
    snake_loopGame();
}

/**
 * @brief Inicia ou reinicia as variáveis do jogo.
 */
void snake_setupGame() {
    snake_exit_loop_flag = false;
    snake_score = 0;
    snake_gameSpeed = 200;
    snake_direction = 1;

    snake_snake.clear();
    int initialX = (tft.width() / 2 / TILE_SIZE) * TILE_SIZE;
    int initialY = (tft.height() / 2 / TILE_SIZE) * TILE_SIZE;
    snake_snake.push_front({initialX, initialY});

    tft.fillScreen(BACKGROUND_COLOR);
    snake_generateFood();
    snake_drawScore();
    snake_redrawAll(); // Desenha o estado inicial completo
    
    snake_lastMoveTime = millis();
    snake_gameState = STATE_PLAYING; // Define o estado inicial como jogando
}

/**
 * @brief O loop principal do jogo, agora baseado em estados.
 */
void snake_loopGame() {
    while (!snake_exit_loop_flag) {
        switch (snake_gameState) {
            case STATE_PLAYING:
                snake_handleGameInput();
                if (millis() - snake_lastMoveTime > snake_gameSpeed) {
                    snake_updateGame();
                    if (snake_gameState == STATE_PLAYING) { // Verifica se o estado não mudou para GAME_OVER
                        snake_drawGame();
                    }
                    snake_lastMoveTime = millis();
                }
                break;

            case STATE_MENU:
                snake_runMenu(); // A função de menu agora controla o fluxo
                break;

            case STATE_GAME_OVER:
                snake_drawEndScreen();
                delay(500); // Debounce para não sair da tela instantaneamente
                // Espera qualquer botão para sair
                while (digitalRead(BTN_UP) == HIGH && digitalRead(BTN_DOWN) == HIGH &&
                       digitalRead(BTN_LEFT) == HIGH && digitalRead(BTN_RIGHT) == HIGH
                       #ifdef BTN_SELECT
                       && digitalRead(BTN_SELECT) == HIGH
                       #endif
                      ) { delay(50); }
                snake_exit_loop_flag = true; // Seta a flag para sair do jogo
                break;
        }
        delay(10);
    }
}

/**
 * @brief Lida com a entrada dos botões DURANTE O JOGO.
 */
void snake_handleGameInput() {
    #ifdef BTN_SELECT
    if (digitalRead(BTN_SELECT) == LOW) {
        delay(50);
        if (digitalRead(BTN_SELECT) == LOW) {
            snake_gameState = STATE_MENU; // Muda para o estado de menu
            while (digitalRead(BTN_SELECT) == LOW) { delay(10); }
            return; // Sai da função para processar o menu no próximo loop
        }
    }
    #endif

    bool directionChanged = false;
    if (digitalRead(BTN_UP) == LOW && snake_direction != 2) { snake_direction = 0; directionChanged = true; }
    else if (digitalRead(BTN_DOWN) == LOW && snake_direction != 0) { snake_direction = 2; directionChanged = true; }
    else if (digitalRead(BTN_LEFT) == LOW && snake_direction != 1) { snake_direction = 3; directionChanged = true; }
    else if (digitalRead(BTN_RIGHT) == LOW && snake_direction != 3) { snake_direction = 1; directionChanged = true; }
    
    if (directionChanged) { delay(50); }
}

/**
 * @brief Atualiza a lógica do jogo (movimento, colisões).
 */
void snake_updateGame() {
    int newHeadX = snake_snake.front().x;
    int newHeadY = snake_snake.front().y;

    switch (snake_direction) {
        case 0: newHeadY -= TILE_SIZE; break;
        case 1: newHeadX += TILE_SIZE; break;
        case 2: newHeadY += TILE_SIZE; break;
        case 3: newHeadX -= TILE_SIZE; break;
    }
    
    if (newHeadX < 0 || newHeadX >= tft.width() || newHeadY < MAZE_OFFSET_Y || newHeadY >= tft.height()) {
        snake_gameState = STATE_GAME_OVER; return;
    }

    for (size_t i = 1; i < snake_snake.size(); ++i) {
        if (newHeadX == snake_snake[i].x && newHeadY == snake_snake[i].y) {
            snake_gameState = STATE_GAME_OVER; return;
        }
    }

    snake_snake.push_front({newHeadX, newHeadY});

    if (newHeadX == snake_foodX && newHeadY == snake_foodY) {
        snake_score++;
        snake_gameSpeed = max(50, snake_gameSpeed - 5);
        snake_generateFood();
        snake_drawScore();
    } else {
        tft.fillRect(snake_snake.back().x, snake_snake.back().y, TILE_SIZE, TILE_SIZE, BACKGROUND_COLOR);
        snake_snake.pop_back();
    }
}

/**
 * @brief Desenha a cobra na tela (otimizado para desenhar apenas o que mudou).
 */
void snake_drawGame() {
    const uint8_t* currentHeadBitmap;
    switch (snake_direction) {
        case 0: currentHeadBitmap = snakeHeadUpBitmap; break;
        case 1: currentHeadBitmap = snakeHeadRightBitmap; break;
        case 2: currentHeadBitmap = snakeHeadDownBitmap; break;
        default: currentHeadBitmap = snakeHeadLeftBitmap; break;
    }
    tft.drawBitmap(snake_snake.front().x, snake_snake.front().y, currentHeadBitmap, TILE_SIZE, TILE_SIZE, SNAKE_COLOR);

    if (snake_snake.size() > 1) {
        tft.drawBitmap(snake_snake[1].x, snake_snake[1].y, snakeBodyBitmap, TILE_SIZE, TILE_SIZE, SNAKE_COLOR);
    }
}

/**
 * @brief Redesenha todos os elementos do jogo na tela. Usado para restaurar a tela.
 */
void snake_redrawAll() {
    // Limpa a área de jogo, mas preserva a pontuação
    tft.fillRect(0, MAZE_OFFSET_Y, tft.width(), tft.height() - MAZE_OFFSET_Y, BACKGROUND_COLOR);
    
    // Redesenha a comida
    tft.fillCircle(snake_foodX + (TILE_SIZE / 2), snake_foodY + (TILE_SIZE / 2), TILE_SIZE / 2, FOOD_COLOR);
    
    // Redesenha a cobra inteira
    const uint8_t* headBitmap;
    switch(snake_direction) {
        case 0: headBitmap = snakeHeadUpBitmap; break;
        case 1: headBitmap = snakeHeadRightBitmap; break;
        case 2: headBitmap = snakeHeadDownBitmap; break;
        default: headBitmap = snakeHeadLeftBitmap; break;
    }
    tft.drawBitmap(snake_snake.front().x, snake_snake.front().y, headBitmap, TILE_SIZE, TILE_SIZE, SNAKE_COLOR);
    for (size_t i = 1; i < snake_snake.size(); ++i) {
        tft.drawBitmap(snake_snake[i].x, snake_snake[i].y, snakeBodyBitmap, TILE_SIZE, TILE_SIZE, SNAKE_COLOR);
    }
}


/**
 * @brief Lida com a lógica e o loop do menu de pausa.
 */
void snake_runMenu() {
    snake_menuSelection = 0; // Começa na primeira opção
    int previousSelection = -1;
    
    // Desenha o menu pela primeira vez
    snake_drawMenu(previousSelection);
    previousSelection = snake_menuSelection;

    while (snake_gameState == STATE_MENU) {
        bool selectionChanged = false;
        // Navegação para baixo
        if (digitalRead(BTN_DOWN) == LOW) {
            delay(50);
            if(digitalRead(BTN_DOWN) == LOW) {
                snake_menuSelection = (snake_menuSelection + 1) % SNAKE_MENU_COUNT;
                selectionChanged = true;
                while(digitalRead(BTN_DOWN) == LOW) delay(10);
            }
        }
        // Navegação para cima
        if (digitalRead(BTN_UP) == LOW) {
            delay(50);
            if(digitalRead(BTN_UP) == LOW) {
                snake_menuSelection = (snake_menuSelection - 1 + SNAKE_MENU_COUNT) % SNAKE_MENU_COUNT;
                selectionChanged = true;
                while(digitalRead(BTN_UP) == LOW) delay(10);
            }
        }

        if (selectionChanged) {
            snake_drawMenu(previousSelection); // Redesenha o menu se a seleção mudou
            previousSelection = snake_menuSelection;
        }

        // Confirmação da seleção
        #ifdef BTN_SELECT
        if (digitalRead(BTN_SELECT) == LOW) {
            delay(50);
            if(digitalRead(BTN_SELECT) == LOW) {
                switch (snake_menuSelection) {
                    case 0: // Continuar
                        snake_gameState = STATE_PLAYING;
                        snake_redrawAll(); // Limpa o menu e redesenha o jogo
                        snake_drawScore(); // Garante que o score está visível
                        snake_lastMoveTime = millis(); // Evita salto no tempo
                        break;
                    case 1: // Reiniciar
                        snake_setupGame(); // Reinicia o jogo
                        break;
                    case 2: // Sair
                        snake_exit_loop_flag = true; // Seta a flag para sair
                        snake_gameState = STATE_PLAYING; // Apenas para quebrar o loop do menu
                        break;
                }
                while(digitalRead(BTN_SELECT) == LOW) delay(10);
            }
        }
        #endif
        delay(20);
    }
}


/**
 * @brief Desenha o menu de pausa na tela.
 */
void snake_drawMenu(int previousSelection) {
    int menuWidth = 150;
    int menuHeight = 100;
    int menuX = (tft.width() - menuWidth) / 2;
    int menuY = (tft.height() - menuHeight) / 2;
    int itemHeight = 20;

    // Desenha a caixa de fundo apenas na primeira vez
    if (previousSelection == -1) {
        tft.fillRect(menuX, menuY, menuWidth, menuHeight, ILI9341_DARKGREY);
        tft.drawRect(menuX, menuY, menuWidth, menuHeight, ILI9341_WHITE);
    }

    tft.setTextSize(2);

    for (int i = 0; i < SNAKE_MENU_COUNT; i++) {
        int itemY = menuY + 15 + (i * (itemHeight + 5));
        // Se a seleção mudou, apaga o item anterior
        if (previousSelection != -1 && i == previousSelection) {
            tft.setTextColor(ILI9341_WHITE, ILI9341_DARKGREY);
            tft.setCursor(menuX + 15, itemY);
            tft.print(snake_menuOptions[i]);
        }
        // Desenha o item selecionado com destaque
        if (i == snake_menuSelection) {
            tft.setTextColor(ILI9341_BLACK, ILI9341_WHITE); // Invertido
            tft.setCursor(menuX + 15, itemY);
            tft.print(snake_menuOptions[i]);
        } else if (previousSelection == -1) { // Desenha os não selecionados na primeira vez
             tft.setTextColor(ILI9341_WHITE, ILI9341_DARKGREY);
             tft.setCursor(menuX + 15, itemY);
             tft.print(snake_menuOptions[i]);
        }
    }
}

// --- Funções Auxiliares (CORRIGIDAS) ---

void snake_generateFood() {
  // *** ADIÇÃO AQUI: Limpa a comida antiga antes de gerar uma nova ***
  // Só limpa se já existe uma comida gerada (ou seja, não na primeira vez que setupSnakeGame chama)
  if (snake_foodX != 0 || snake_foodY != 0) { // Uma forma simples de verificar se já foi gerada alguma vez
    tft.fillCircle(snake_foodX + (TILE_SIZE / 2), snake_foodY + (TILE_SIZE / 2), TILE_SIZE / 2, BACKGROUND_COLOR);
  }

  bool validPosition = false;
  while (!validPosition) {
    // Gera coordenadas aleatórias alinhadas à grade
    snake_foodX = (random(tft.width() / TILE_SIZE)) * TILE_SIZE; // Usando TILE_SIZE
    // Garante que a comida não apareça na área da pontuação (MAZE_OFFSET_Y)
    snake_foodY = (random((tft.height() - MAZE_OFFSET_Y) / TILE_SIZE)) * TILE_SIZE + MAZE_OFFSET_Y; // Usando TILE_SIZE e MAZE_OFFSET_Y

    validPosition = true;
    // Verifica se a nova posição da comida colide com qualquer segmento da cobrinha
    for (const auto& segment : snake_snake) {
      if (snake_foodX == segment.x && snake_foodY == segment.y) {
        validPosition = false; // Colidiu, precisa gerar nova posição
        break;
      }
    }
    // As linhas de depuração podem ser removidas ou comentadas se já funcionam.
    // Serial.print("Generating Food: (");
    // Serial.print(snake_foodX);
    // Serial.print(", ");
    // Serial.print(snake_foodY);
    // Serial.print(") Valid: ");
    // Serial.println(validPosition ? "true" : "false");
  }
  // Desenha a nova comida como um círculo
  tft.fillCircle(snake_foodX + (TILE_SIZE / 2), snake_foodY + (TILE_SIZE / 2), TILE_SIZE / 2, FOOD_COLOR);
}

void snake_drawScore() {
    tft.fillRect(0, 0, tft.width(), MAZE_OFFSET_Y - 1, BACKGROUND_COLOR);
    tft.setCursor(5, 5);
    tft.setTextColor(TEXT_COLOR);
    tft.setTextSize(2);
    tft.print("Pontos: ");
    tft.print(snake_score);
}

void snake_drawEndScreen() {
    tft.fillScreen(BACKGROUND_COLOR);
    int16_t x1, y1;
    uint16_t w, h;
    
    tft.setTextColor(ILI9341_RED);
    tft.setTextSize(3);
    const char* gameOverText = "GAME OVER!";
    tft.getTextBounds(gameOverText, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2 - 40);
    tft.println(gameOverText);

    tft.setTextColor(TEXT_COLOR);
    tft.setTextSize(2);
    String scoreText = "Pontos: " + String(snake_score);
    tft.getTextBounds(scoreText, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2);
    tft.println(scoreText);

    tft.setTextSize(1);
    const char* returnMessage = "Pressione qualquer botao para retornar";
    tft.getTextBounds(returnMessage, 0, 0, &x1, &y1, &w, &h);
    tft.setCursor((tft.width() - w) / 2, tft.height() / 2 + 40);
    tft.println(returnMessage);
}
