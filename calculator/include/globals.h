#include <tuple>
#pragma once

// Configurações da calculadora
#define BUTTON_SIZE 60        // Tamanho de cada botão
#define BUTTON_SPACING 10     // Espaçamento entre botões
#define DISPLAY_HEIGHT 60     // Altura do display
#define PADDING 20            // Padding das bordas

// Cálculo automático das dimensões da janela
#define BUTTONS_PER_ROW 4     // 4 botões por linha
#define BUTTON_ROWS 5         // 5 linhas de botões

// Largura: (4 botões × 60px) + (3 espaçamentos × 10px) + (2 paddings × 20px)
#define WINDOW_WIDTH (BUTTONS_PER_ROW * BUTTON_SIZE + (BUTTONS_PER_ROW - 1) * BUTTON_SPACING + 2 * PADDING)

// Altura: display + (5 linhas × 60px) + (4 espaçamentos × 10px) + (3 paddings × 20px)
#define WINDOW_HEIGHT (DISPLAY_HEIGHT + BUTTON_ROWS * BUTTON_SIZE + (BUTTON_ROWS - 1) * BUTTON_SPACING + 3 * PADDING)

using Color = std::tuple<float, float, float, float>; // RGBA

enum HAlign { 
    LEFT, 
    CENTER, 
    RIGHT
};

enum VAlign { 
    TOP, 
    MIDDLE, 
    BOTTOM
};

// Funções auxiliares para conversão de coordenadas
float convertMouseX(int x);
float convertMouseY(int y);