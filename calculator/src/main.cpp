#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <cmath>       // para std::floor
#include <cctype>      // para std::isdigit
#include <iostream>
#include <string>
#include <stack>
#include <sstream>     // para isstringstream
#include <stdexcept>   // para std::runtime_error
#include <vector>
#include "button.h"
#include "block/textblock.h"
#include "block/block.h"

bool justCalculated = false;

Color buttonColor = Color(0.65f, 0.65f, 0.65f, 1.0f); // Cinza claro
Color buttonTextColor = Color(0.3f, 0.3f, 0.3f, 1.0f); // Cinza escuro

Color operatorButtonColor = Color(0.2f, 0.6f, 0.86f, 1.0f); // Azul
Color operatorButtonTextColor = Color(1.0f, 1.0f, 1.0f, 1.0f); // Branco

Color frameColor = Color(0.75f, 0.75f, 0.75f, 1.0f); // Cinza escuro
Color displayBgColor = Color(0.9f, 0.9f, 0.9f, 1.0f); // Cinza claro
Color displayTextColor = Color(0.0f, 0.0f, 0.0f, 1.0f); // Preto

// Frame properties
int frameWidth = WINDOW_WIDTH; // Largura do frame
int frameHeight = WINDOW_HEIGHT; // Altura do frame
int frameX = -frameWidth / 2; // X do frame (esquerda)
int frameY = -frameHeight / 2; // Y do frame (embaixo)

// Display properties
int displayHeight = DISPLAY_HEIGHT; // Altura do display
int displayWidth = frameWidth - PADDING * 2; // Largura do display
int displayX = frameX + PADDING; // X do display (centralizado no frame)
int displayY = frameY + frameHeight - displayHeight - PADDING; // Y do display (20px abaixo do topo do frame)

// Button properties
int buttonSize = BUTTON_SIZE; // Tamanho dos botões (largura e altura)
int buttonSpacing = BUTTON_SPACING; // Espaçamento entre botões
int firstButtonY = displayY - 20 - buttonSize; // Y do primeiro botão (linha de 1, 2, 3)

// Defining UI callbacks headers

const UiElement& findElementById(const std::string& id);

void handleButtonClick(Button* self, float mouseX, float mouseY);

void handleOperatorClick(Button* self, float mouseX, float mouseY);

void handleEqualClick(Button* self, float mouseX, float mouseY);

void handleClearClick(Button* self, float mouseX, float mouseY);

Block calculatorFrame = Block(
    "calculatorFrame",               // ID do elemento
    frameX, frameY, frameWidth, frameHeight,            // Posição e tamanho
    frameColor,                      // Cor de fundo (cinza escuro)
    nullptr, // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr  // onLongClick
);

TextBlock calculatorDisplay = TextBlock(
    "calculatorDisplay",                   // ID do elemento
    displayX, displayY, displayWidth, displayHeight,              // Posição e tamanho
    "",                              // Texto do bloco
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    HAlign::RIGHT,                   // Alinhamento do texto
    displayTextColor,                // Cor do texto (preto)
    displayBgColor,                  // Cor de fundo (cinza claro)
    nullptr, // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button button1 = Button(
    "button1",                       // ID do elemento
    -130, firstButtonY, buttonSize, buttonSize,              // Posição e tamanho
    "1",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    buttonTextColor,                 // Cor do texto (branco)
    buttonColor,                     // Cor de fundo (cinza claro)
    handleButtonClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button button2 = Button(
    "button2",                       // ID do elemento
    button1.getPositionX() + buttonSpacing + buttonSize, // Posição X (ao lado do botão 1)
    firstButtonY,                    // Posição Y igual ao botão 1
    buttonSize, buttonSize,          // Tamanho (Largura e Altura)
    "2",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    buttonTextColor,                 // Cor do texto (branco)
    buttonColor,                     // Cor de fundo (cinza claro)
    handleButtonClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button button3 = Button(
    "button3",                       // ID do elemento
    button2.getPositionX() + buttonSpacing + buttonSize, // Posição X (ao lado do botão 2)
    firstButtonY,                    // Posição Y igual ao botão 1
    buttonSize, buttonSize,          // Tamanho (Largura e Altura)
    "3",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    buttonTextColor,                 // Cor do texto (branco)
    buttonColor,                     // Cor de fundo (cinza claro)
    handleButtonClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button button4 = Button(
    "button4",                       // ID do elemento
    button1.getPositionX(), 
    button1.getPositionY() - buttonSpacing - buttonSize, 
    buttonSize, buttonSize,              // Posição e tamanho
    "4",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    buttonTextColor,                 // Cor do texto (branco)
    buttonColor,                     // Cor de fundo (cinza claro)
    handleButtonClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button button5 = Button(
    "button5",                       // ID do elemento
    button4.getPositionX() + buttonSpacing + buttonSize, 
    button4.getPositionY(), 
    buttonSize, buttonSize,              // Posição e tamanho
    "5",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    buttonTextColor,                 // Cor do texto (branco)
    buttonColor,                     // Cor de fundo (cinza claro)
    handleButtonClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button button6 = Button(
    "button6",                       // ID do elemento
    button5.getPositionX() + buttonSpacing + buttonSize, 
    button5.getPositionY(), 
    buttonSize, buttonSize,              // Posição e tamanho
    "6",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    buttonTextColor,                 // Cor do texto (branco)
    buttonColor,                     // Cor de fundo (cinza claro)
    handleButtonClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button button7 = Button(
    "button7",                       // ID do elemento
    button1.getPositionX(), 
    button4.getPositionY() - buttonSpacing - buttonSize, 
    buttonSize, buttonSize,              // Posição e tamanho
    "7",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    buttonTextColor,                 // Cor do texto (branco)
    buttonColor,                     // Cor de fundo (cinza claro)
    handleButtonClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button button8 = Button(
    "button8",                       // ID do elemento
    button7.getPositionX() + buttonSpacing + buttonSize, 
    button7.getPositionY(), 
    buttonSize, buttonSize,              // Posição e tamanho
    "8",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    buttonTextColor,                 // Cor do texto (branco)
    buttonColor,                     // Cor de fundo (cinza claro)
    handleButtonClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button button9 = Button(
    "button9",                       // ID do elemento
    button8.getPositionX() + buttonSpacing + buttonSize, 
    button7.getPositionY(), 
    buttonSize, buttonSize,              // Posição e tamanho
    "9",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    buttonTextColor,                 // Cor do texto (branco)
    buttonColor,                     // Cor de fundo (cinza claro)
    handleButtonClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button button0 = Button(
    "button0",                       // ID do elemento
    button8.getPositionX(), 
    button7.getPositionY() - buttonSpacing - buttonSize, 
    buttonSize, buttonSize,              // Posição e tamanho
    "0",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    buttonTextColor,                 // Cor do texto (branco)
    buttonColor,                     // Cor de fundo (cinza claro)
    handleButtonClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

// Operator Buttons

Button buttonAdd = Button(
    "buttonAdd",                       // ID do elemento
    button3.getPositionX() + buttonSpacing + buttonSize, 
    button3.getPositionY(), 
    buttonSize, buttonSize,              // Posição e tamanho
    "+",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    operatorButtonTextColor,         // Cor do texto (branco)
    operatorButtonColor,             // Cor de fundo (azul)
    handleOperatorClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button buttonSub = Button(
    "buttonSub",                       // ID do elemento
    button6.getPositionX() + buttonSpacing + buttonSize, 
    button6.getPositionY(), 
    buttonSize, buttonSize,              // Posição e tamanho
    "-",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    operatorButtonTextColor,         // Cor do texto (branco)
    operatorButtonColor,             // Cor de fundo (azul)
    handleOperatorClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button buttonMul = Button(
    "buttonMul",                       // ID do elemento
    button9.getPositionX() + buttonSpacing + buttonSize, 
    button9.getPositionY(), 
    buttonSize, buttonSize,              // Posição e tamanho
    "x",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    operatorButtonTextColor,         // Cor do texto (branco)
    operatorButtonColor,             // Cor de fundo (azul)
    handleOperatorClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button buttonDiv = Button(
    "buttonDiv",                       // ID do elemento
    button9.getPositionX() + buttonSpacing + buttonSize, 
    button0.getPositionY(), 
    buttonSize, buttonSize,              // Posição e tamanho
    "/",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    operatorButtonTextColor,         // Cor do texto (branco)
    operatorButtonColor,             // Cor de fundo (azul)
    handleOperatorClick,             // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

Button buttonEqu = Button(
    "buttonEqu",                       // ID do elemento
    button0.getPositionX() + buttonSpacing + buttonSize, 
    button0.getPositionY(), 
    buttonSize, buttonSize,              // Posição e tamanho
    "=",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    operatorButtonTextColor,         // Cor do texto (branco)
    operatorButtonColor,             // Cor de fundo (azul)
    handleEqualClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

// Utility Button

Button buttonClear = Button(
    "buttonClear",                       // ID do elemento
    button0.getPositionX() - buttonSpacing - buttonSize, 
    button0.getPositionY(), 
    buttonSize, buttonSize,              // Posição e tamanho
    "C",                             // Texto do botão
    GLUT_BITMAP_HELVETICA_18,        // Fonte
    HAlign::CENTER,                  // Alinhamento do texto
    VAlign::MIDDLE,                  // Alinhamento vertical do texto
    operatorButtonTextColor,         // Cor do texto (branco)
    operatorButtonColor,             // Cor de fundo (azul)
    handleClearClick,               // onClick
    nullptr, // onHover
    nullptr, // onRelease
    nullptr                          // onLongClick
);

std::vector<std::pair<std::string, UiElement*>> uiElements = {
    {calculatorFrame.getId(), &calculatorFrame}, 
    {calculatorDisplay.getId(), &calculatorDisplay}, 
    {button1.getId(), &button1},
    {button2.getId(), &button2},
    {button3.getId(), &button3},
    {button4.getId(), &button4},
    {button5.getId(), &button5},
    {button6.getId(), &button6},
    {button7.getId(), &button7},
    {button8.getId(), &button8},
    {button9.getId(), &button9},
    {button0.getId(), &button0},
    {buttonAdd.getId(), &buttonAdd},
    {buttonSub.getId(), &buttonSub},
    {buttonMul.getId(), &buttonMul},
    {buttonDiv.getId(), &buttonDiv},
    {buttonEqu.getId(), &buttonEqu},
    {buttonClear.getId(), &buttonClear}
};

void mouseCallback(int button, int state, int x, int y) {
    float mouseX = convertMouseX(x);
    float mouseY = convertMouseY(y);
    for (const auto& pair : uiElements) {
        pair.second->handleMouseClick(button, state, mouseX, mouseY);
    }
}

void motionCallback(int x, int y) {
    float mouseX = convertMouseX(x);
    float mouseY = convertMouseY(y);
    for (const auto& pair : uiElements) {
        pair.second->handleMouseMove(mouseX, mouseY);
    }
}

void passiveMotionCallback(int x, int y) {
    float mouseX = convertMouseX(x);
    float mouseY = convertMouseY(y);
    for (const auto& pair : uiElements) {
        pair.second->handleMouseMove(mouseX, mouseY);
    }
}

void display() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // Define cor de fundo como branco
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    for (const auto& pair : uiElements) {
        glPushMatrix();
        glLoadIdentity();
        pair.second->draw();
        glPopMatrix();
    }
    
    // Reset da cor para branco após desenhar
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    
    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    // Implementar se necessário
    switch (key) {
        case 27: // ESC key
            exit(0);
            break;
        default:
            break;
    }
}

void defineProjection() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-WINDOW_WIDTH/2, WINDOW_WIDTH/2, -WINDOW_HEIGHT/2, WINDOW_HEIGHT/2);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void initGlut(int argc, char const *argv[]) {
    glutInit(&argc, (char **)argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("Basic Calculator");
    
    // Configurar projeção após criar a janela
    defineProjection();
    
    // Registrar callbacks
    glutDisplayFunc(display);
    glutMouseFunc(mouseCallback);              // Cliques do mouse
    glutKeyboardFunc(keyboard);                // Teclado
    glutMotionFunc(motionCallback);            // Movimento com botão pressionado
    glutPassiveMotionFunc(passiveMotionCallback); // Movimento sem botão pressionado
    
    glutMainLoop();
}

int main(int argc, char const *argv[])
{
    initGlut(argc, argv);
    return 0;
}

// Implementig UI callbacks

template<typename T>
T* findElementById(const std::string& id) {
    for (const auto& pair : uiElements) {
        if (pair.first == id) {
            return dynamic_cast<T*>(pair.second);
        }
    }
    return nullptr;
}

// Função para determinar precedência dos operadores
int getOperatorPrecedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case 'x':
        case '/':
            return 2;
        default:
            return 0;
    }
}

// Função para verificar se é operador
bool isOperator(char c) {
    return c == '+' || c == '-' || c == 'x' || c == '/';
}

// Função para aplicar operação
double applyOperation(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case 'x': return a * b;
        case '/': 
            if (b != 0) return a / b;
            throw std::runtime_error("Divisão por zero");
        default:
            throw std::runtime_error("Operador inválido");
    }
}

// Função para avaliar expressão com precedência
double evaluateExpression(const std::string& expression) {
    if (expression.empty()) return 0.0;
    
    std::stack<double> values;      // Pilha de números
    std::stack<char> operators;     // Pilha de operadores
    
    std::istringstream iss(expression);
    std::string token;
    
    // Processar cada token da expressão
    while (iss >> token) {
        // Se é um número
        if (std::isdigit(token[0]) || (token[0] == '-' && token.length() > 1)) {
            values.push(std::stod(token));
        }
        // Se é um operador
        else if (token.length() == 1 && isOperator(token[0])) {
            char currentOp = token[0];
            
            // Processar operadores com precedência maior ou igual
            while (!operators.empty() && 
                   getOperatorPrecedence(operators.top()) >= getOperatorPrecedence(currentOp)) {
                
                if (values.size() < 2) {
                    throw std::runtime_error("Expressão inválida");
                }
                
                double b = values.top(); values.pop();
                double a = values.top(); values.pop();
                char op = operators.top(); operators.pop();
                
                values.push(applyOperation(a, b, op));
            }
            
            operators.push(currentOp);
        }
    }
    
    // Processar operadores restantes
    while (!operators.empty()) {
        if (values.size() < 2) {
            throw std::runtime_error("Expressão inválida");
        }
        
        double b = values.top(); values.pop();
        double a = values.top(); values.pop();
        char op = operators.top(); operators.pop();
        
        values.push(applyOperation(a, b, op));
    }
    
    if (values.size() != 1) {
        throw std::runtime_error("Expressão inválida");
    }
    
    return values.top();
}

// Função para formatar resultado removendo zeros desnecessários
std::string formatResult(double result) {
    // Verificar se é um número inteiro
    if (result == std::floor(result)) {
        return std::to_string(static_cast<long long>(result));
    } else {
        std::string str = std::to_string(result);
        // Remover zeros trailing após o ponto decimal
        str.erase(str.find_last_not_of('0') + 1, std::string::npos);
        str.erase(str.find_last_not_of('.') + 1, std::string::npos);
        return str;
    }
}

// Refatorar os callbacks para suportar o novo sistema:

void handleButtonClick(Button* self, float mouseX, float mouseY) {
    TextBlock* display = findElementById<TextBlock>("calculatorDisplay");

    if (display == nullptr) {
        std::cerr << "Elemento de display não encontrado!" << std::endl;
        return;
    }

    // Se acabou de calcular, limpar para nova entrada
    if (justCalculated) {
        handleClearClick(nullptr, 0, 0);
        justCalculated = false;
    }

    std::string currentDisplay = display->getLabel();
    std::string newLabel = currentDisplay + self->getLabel();
    display->setLabel(newLabel);
    
    glutPostRedisplay();
}

void handleOperatorClick(Button* self, float mouseX, float mouseY) {
    TextBlock* display = findElementById<TextBlock>("calculatorDisplay");

    if (display == nullptr) {
        std::cerr << "Elemento de display não encontrado!" << std::endl;
        return;
    }

    std::string currentDisplay = display->getLabel();
    
    // Se acabou de calcular, usar o resultado como base
    if (justCalculated) {
        justCalculated = false;
    }
    
    // Evitar operadores consecutivos
    if (!currentDisplay.empty()) {
        // Verificar se o último caractere não é um espaço (indicando operador)
        if (currentDisplay.back() != ' ') {
            std::string newLabel = currentDisplay + " " + self->getLabel() + " ";
            display->setLabel(newLabel);
        }
    }
    
    glutPostRedisplay();
}

void handleEqualClick(Button* self, float mouseX, float mouseY) {
    TextBlock* display = findElementById<TextBlock>("calculatorDisplay");

    if (display == nullptr) {
        std::cerr << "Elemento de display não encontrado!" << std::endl;
        return;
    }

    std::string expression = display->getLabel();
    
    if (expression.empty()) {
        return;
    }

    try {
        // Avaliar a expressão com precedência correta
        double result = evaluateExpression(expression);
        
        // Formatar e mostrar resultado
        std::string resultStr = formatResult(result);
        display->setLabel(resultStr);
        
        // Marcar que acabou de calcular
        justCalculated = true;
    } catch (const std::exception& e) {
        std::cerr << "Erro na avaliação: " << e.what() << std::endl;
        display->setLabel("Erro");
        justCalculated = true;
    }

    glutPostRedisplay();
}

void handleClearClick(Button* self, float mouseX, float mouseY) {
    TextBlock* display = findElementById<TextBlock>("calculatorDisplay");

    if (display == nullptr) {
        std::cerr << "Elemento de display não encontrado!" << std::endl;
        return;
    }

    // Limpar tudo
    display->setLabel("");
    justCalculated = false;

    glutPostRedisplay();
}