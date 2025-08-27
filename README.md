# projeto-console-portatil
🎮 Sobre o Projeto

Este repositório contém todos os arquivos e o código-fonte para a construção de um console de videogame portátil baseado na placa de desenvolvimento ESP32. O objetivo deste projeto, desenvolvido para a disciplina de Circuitos Digitais.

✨ Funcionalidades

O console vem com uma seleção de jogos clássicos pré-carregados:

    Dino Game: O famoso jogo do dinossauro que pula cactos.

    Pac-Man: Uma versão do clássico come-come.

    Pong: O lendário jogo de tênis de mesa para dois jogadores (ou um jogador contra a IA).

    Snake Game: O icônico jogo da cobrinha que cresce ao comer.

🛠️ Hardware Utilizado

O microcontrolador ESP32, escolhido por sua versatilidade, poder de processamento dual-core e conectividade Wi-Fi/Bluetooth (embora as funcionalidades de rede não tenham sido o foco principal para os jogos implementados).

Além do ESP32, o projeto utiliza:

    Um display (LCD/OLED) para a visualização dos jogos.

    Botões/joystick para a entrada do jogador.
  
    Uma bateria para alimentação portátil.

(Você pode adicionar mais detalhes sobre os componentes específicos aqui, como o modelo do display, etc.)

📁 Estrutura do Repositório

    main.ino: O arquivo principal que inicializa o sistema e o menu de jogos.

    dino_game.ino: Código-fonte do jogo do Dinossauro.

    pacman_game.ino: Código-fonte do jogo Pac-Man.

    pong_game.ino: Código-fonte do jogo Pong.

    snake_game.ino: Código-fonte do jogo da Cobrinha.

    libraries.txt: Lista de bibliotecas necessárias para compilar o projeto.

    diagram.json: Possivelmente o arquivo de diagrama do circuito ou simulação.

    wokwi-project.txt: Arquivo de configuração para simulação no Wokwi.

🚀 Como Compilar e Usar

    Clone o repositório:
    Bash

    git clone https://github.com/benhuk/projeto-console-portatil.git

    Abra na IDE Arduino ou PlatformIO:

        Certifique-se de ter o suporte para a placa ESP32 instalado.

    Instale as bibliotecas:

        Consulte o arquivo libraries.txt e instale todas as dependências listadas através do Gerenciador de Bibliotecas.

    Conecte o seu ESP32:

        Selecione a placa e a porta COM correta na sua IDE.

    Compile e envie:

        Faça o upload do código para a placa e divirta-se!

👨‍💻 Autores

Este projeto foi desenvolvido pela seguinte equipe:

    Tobias - @rochabias

    Felipe B - @Benhuk

    Felipe S - @Felipe353

    Gabriel
