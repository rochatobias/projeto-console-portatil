// main.ino

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <SPI.h>
#include <deque> // Necessário para usar std::deque para a cauda da cobra

// --- Definições para os pinos da tela ---
#define TFT_CS    15
#define TFT_DC    2
#define TFT_RST   4 // Ou -1 se não estiver usando o pino de reset

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

// --- Definições para os pinos dos botões ---
#define BTN_UP    27
#define BTN_DOWN  26
#define BTN_LEFT  25
#define BTN_RIGHT 14
#define BTN_SELECT 33 // Adicione um botão de seleção/confirmação se tiver um disponível

// --- CONSTANTES COMUNS (TODAS AS CONSTANTES DE TAMANHO E COR AQUI) ---
#define TILE_SIZE          10 // Tamanho de cada "pixel" do jogo (para Snake e Pac-Man)
#define SNAKE_COLOR        ILI9341_GREEN
#define FOOD_COLOR         ILI9341_RED
#define BACKGROUND_COLOR ILI9341_BLACK // Usada para o fundo do jogo e menu
#define TEXT_COLOR         ILI9341_WHITE
#define PACMAN_COLOR     ILI9341_YELLOW // Cor do Pac-Man
#define WALL_COLOR       ILI9341_BLUE   // Cor das paredes do labirinto Pac-Man
#define PELLET_COLOR     ILI9341_WHITE  // Cor das pílulas Pac-Man
#define EMPTY_COLOR        BACKGROUND_COLOR // Cor do espaço vazio Pac-Man
// --- Constantes para o jogo Dino (adicionado) ---
#define DINO_COLOR         ILI9341_LIGHTGREY
#define OBSTACLE_COLOR     ILI9341_DARKGREY
// Adicione a definição de ILI9341_BROWN aqui:
#define ILI9341_BROWN      0xA145 // Exemplo de cor marrom em formato 16-bit RGB565
#define GROUND_COLOR       ILI9341_BROWN

// --- Constantes para o jogo Pong (NOVAS) ---
#define PADDLE_COLOR        ILI9341_WHITE
#define BALL_COLOR          ILI9341_RED
#define PONG_BACKGROUND_COLOR ILI9341_BLACK


// --- Constantes para o Menu ---
#define MENU_TEXT_SIZE      2
#define MENU_HIGHLIGHT_COLOR ILI9341_YELLOW
#define MENU_NORMAL_COLOR    ILI9341_WHITE
// MENU_BACKGROUND_COLOR já será BACKGROUND_COLOR

// --- Protótipos de Funções do Jogo Snake (declaradas em snake_game.ino) ---
void setupSnakeGame();
void loopSnakeGame();
void showSnakeSplashScreen();
int showGameOverMenu(int score); // Prototype for the new game over menu

// --- Protótipos de Funções do Jogo Pac-Man (declaradas em pacman_game.ino) ---
void setupPacmanGame();
void loopPacmanGame();
void showPacmanSplashScreen();

// --- Protótipos de Funções do Jogo Dino (novas, declaradas em dino_game.ino) ---
void setupDinoGame();
void loopDinoGame();
void showDinoSplashScreen();

// --- Protótipos de Funções do Jogo Pong (NOVAS, declaradas em pong_game.ino) ---
void setupPongGame();
void loopPongGame();
void showPongSplashScreen();


// --- Funções do Menu ---
void drawMenu(int selectedOption);
int handleMenuInput(int currentOption, int numOptions);
void executeMenuOption(int option);

enum MenuOptions {
  PLAY_SNAKE = 0,
  PLAY_PACMAN,
  PLAY_DINO, // Nova opção para o jogo Dino
  PLAY_PONG, // NOVA OPÇÃO PARA PONG
  // HOW_TO_PLAY, // Removido
  ABOUT,
  EXIT
};

const char* menuItems[] = {
  "1. Jogar Snake",
  "2. Jogar Pac-Man",
  "3. Jogar Dino", // Adicionado ao array de itens do menu
  "4. Jogar Pong", // ADICIONADO AO ARRAY DE ITENS DO MENU
  "5. Sobre",
  "6. Sair"
};
const int numMenuItems = sizeof(menuItems) / sizeof(menuItems[0]);
int currentMenuSelection = PLAY_SNAKE;

// --- Setup ---
void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(0)); // Inicializa o gerador de números aleatórios

  tft.begin();
  tft.setRotation(3); // Pode ajustar a rotação conforme sua tela

  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  #ifdef BTN_SELECT
    pinMode(BTN_SELECT, INPUT_PULLUP);
  #endif

  // Desenha o menu inicial
  drawMenu(currentMenuSelection);
}

// --- Loop Principal ---
void loop() {
  int newSelection = handleMenuInput(currentMenuSelection, numMenuItems);

  if (newSelection != currentMenuSelection) {
    currentMenuSelection = newSelection;
    drawMenu(currentMenuSelection); // Redesenha o menu com a nova seleção
  }

  // Verifica se o botão BTN_SELECT foi pressionado para confirmar
  #ifdef BTN_SELECT
  if (digitalRead(BTN_SELECT) == LOW) {
    executeMenuOption(currentMenuSelection);
    delay(200); // Pequeno delay para evitar múltiplas execuções
  }
  #endif
}

// --- Funções do Menu ---

/**
 * @brief Desenha o menu na tela, destacando a opção selecionada.
 * @param selectedOption O índice da opção de menu a ser destacada.
 */
void drawMenu(int selectedOption) {
  tft.fillScreen(BACKGROUND_COLOR); // Limpa a tela
  tft.setCursor(0, 0); // Define a posição inicial do cursor para o cabeçalho

  // Desenha o título do menu
  tft.setTextColor(MENU_HIGHLIGHT_COLOR);
  tft.setTextSize(3);
  const char* menuTitle = "MENU";
  int16_t x1, y1;
  uint16_t w, h;
  tft.getTextBounds(menuTitle, 0, 0, &x1, &y1, &w, &h);
  tft.setCursor((tft.width() - w) / 2, 10); // Center "MENU" title
  tft.println(menuTitle);
  tft.drawFastHLine(0, 30, tft.width(), MENU_HIGHLIGHT_COLOR); // Linha abaixo do título

  int startY = 50; // Posição Y para o início das opções de menu

  for (int i = 0; i < numMenuItems; i++) {
    tft.setTextSize(MENU_TEXT_SIZE);
    tft.getTextBounds(menuItems[i], 0, 0, &x1, &y1, &w, &h); // Get bounds for current item
    tft.setCursor((tft.width() - w) / 2, startY + (i * 30)); // Center each menu item
    if (i == selectedOption) {
      tft.setTextColor(MENU_HIGHLIGHT_COLOR); // Destaca a opção selecionada
    } else {
      tft.setTextColor(MENU_NORMAL_COLOR); // Cor normal para outras opções
    }
    tft.println(menuItems[i]);
  }
}

/**
 * @brief Lida com a entrada dos botões para navegar no menu.
 * @param currentOption A opção de menu atualmente selecionada.
 * @param numOptions O número total de opções no menu.
 * @return A nova opção selecionada após a entrada do usuário.
 */
int handleMenuInput(int currentOption, int numOptions) {
  if (digitalRead(BTN_UP) == LOW) {
    currentOption--;
    if (currentOption < 0) {
      currentOption = numOptions - 1; // Volta para a última opção
    }
    delay(200); // Pequeno delay para evitar múltiplas seleções
  } else if (digitalRead(BTN_DOWN) == LOW) {
    currentOption++;
    if (currentOption >= numOptions) {
      currentOption = 0; // Volta para a primeira opção
    }
    delay(200); // Pequeno delay para evitar múltiplas seleções
  }
  return currentOption;
}

/**
 * @brief Executa a ação correspondente à opção de menu selecionada.
 * @param option O índice da opção de menu a ser executada.
 */
void executeMenuOption(int option) {
  int16_t x1, y1;
  uint16_t w, h;

  // Declare all string literals at the top of the function
  // This resolves the "jump to case label crosses initialization" errors.
  // const char* howToTitle = "COMO JOGAR:"; // Removido
  const char* aboutTitle = "SOBRE:";
  const char* pressToReturn = "\nPressione um botao para voltar.";
  const char* farewellMessage = "ATE MAIS!";

  switch (option) {
    case PLAY_SNAKE:
      showSnakeSplashScreen(); // Inicia o jogo Snake
      drawMenu(currentMenuSelection); // Redesenha o menu quando o jogo retorna
      break;
    case PLAY_PACMAN:
      showPacmanSplashScreen(); // Inicia o jogo Pac-Man
      drawMenu(currentMenuSelection); // Redesenha o menu quando o jogo retorna
      break;
    case PLAY_DINO: // Nova opção para o jogo Dino
      showDinoSplashScreen(); // Inicia o jogo Dino
      drawMenu(currentMenuSelection); // Redesenha o menu quando o jogo retorna
      break;
    case PLAY_PONG: // NOVA OPÇÃO PARA O JOGO PONG
      showPongSplashScreen(); // Inicia o jogo Pong
      drawMenu(currentMenuSelection); // Redesenha o menu quando o jogo retorna
      break;
    case ABOUT:
      tft.fillScreen(BACKGROUND_COLOR);
      tft.setTextColor(TEXT_COLOR);
      tft.setTextSize(2);
      tft.getTextBounds(aboutTitle, 0, 0, &x1, &y1, &w, &h);
      tft.setCursor((tft.width() - w) / 2, 10);
      tft.println(aboutTitle);

      tft.setTextSize(1);
      tft.setCursor(10, 50); // Start text from left, not centered
      tft.println("Projeto da disciplina de circuitos digitais.");
      tft.println("Desenvolvido por:");
      tft.println("Felipe Benhuk");
      tft.println("Felipe De Brito");
      tft.println("Gabriel Henrique");
      tft.println("Tobias Rocha");

      tft.getTextBounds(pressToReturn, 0, 0, &x1, &y1, &w, &h); // Re-use pressToReturn for About
      tft.setCursor((tft.width() - w) / 2, tft.height() - 30); // Center at bottom
      tft.println(pressToReturn);

      while (digitalRead(BTN_UP) == HIGH && digitalRead(BTN_DOWN) == HIGH &&
             digitalRead(BTN_LEFT) == HIGH && digitalRead(BTN_RIGHT) == HIGH &&
             #ifdef BTN_SELECT
             digitalRead(BTN_SELECT) == HIGH &&
             #endif
             true) {
        delay(50);
      }
      drawMenu(currentMenuSelection); // Retorna ao menu
      break;
    case EXIT:
      tft.fillScreen(BACKGROUND_COLOR);
      tft.setTextColor(TEXT_COLOR);
      tft.setTextSize(2);
      tft.getTextBounds(farewellMessage, 0, 0, &x1, &y1, &w, &h);
      tft.setCursor((tft.width() - w) / 2, tft.height() / 2 - 10);
      tft.println(farewellMessage);
      delay(2000);
      tft.fillScreen(BACKGROUND_COLOR); // Limpa a tela antes de "desligar"
      while (true) { // Stay in an infinite loop
        delay(100);
      }
      break;
  }
}