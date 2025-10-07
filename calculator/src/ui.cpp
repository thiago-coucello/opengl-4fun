#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <GL/freeglut.h>

#include "globals.h"
#include "ui.h"

// Implementações padrão dos métodos virtuais de UiElement

void UiElement::draw() {
    // Implementação base vazia - classes filhas devem sobrescrever
    // Ou implementação básica comum a todos elementos UI
}

bool UiElement::isMouseOver(float mouseX, float mouseY) {
    // Implementação padrão de detecção de mouse
    return mouseX >= x && mouseX <= x + width &&
           mouseY >= y && mouseY <= y + height;
}

void UiElement::handleMouseClick(int button, int state, float mouseX, float mouseY) {
    // Implementação base de clique
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            if (isMouseOver(mouseX, mouseY)) {
                setIsPressed(true);
                if (getOnClick()) {
                    getOnClick()();
                }
            }
        } else if (state == GLUT_UP) {
            if (getIsPressed() && isMouseOver(mouseX, mouseY)) {
                if (getOnRelease()) {
                    getOnRelease()();
                }
            }
            setIsPressed(false);
        }
    }
}

void UiElement::handleMouseMove(float mouseX, float mouseY) {
    // Implementação base de movimento do mouse
    if (isMouseOver(mouseX, mouseY)) {
        if (!getIsHovered()) {
            setIsHovered(true);
            if (getOnHover()) {
                getOnHover()();
            }
        }
    } else {
        setIsHovered(false);
    }
    glutPostRedisplay(); // Força redesenho quando hover muda
}

std::tuple<float, float> positionTextOnAlignment(const std::string& text, void* font, VAlign vAlign, HAlign hAlign, float elementX, float elementY, float elementWidth, float elementHeight) {
    // Função auxiliar para posicionar texto baseado em alinhamento
    // Implementação depende do contexto de renderização
    float x = 0.0f;
    float y = 0.0f;

    // Calcular largura e altura do texto
    int textWidth = 0;
    for (const char* c = text.c_str(); *c != '\0'; c++) {
        textWidth += glutBitmapWidth(font, *c);
    }

    int textHeight = glutBitmapHeight(font);
    // Calcular posição com base no alinhamento
    switch (hAlign) {
        case HAlign::LEFT:
            x = 0;
            break;
        case HAlign::CENTER:
            x = (elementWidth - textWidth) / 2;
            break;
        case HAlign::RIGHT:
            x = elementWidth - textWidth;
            break;
    }

    switch (vAlign) {
        case VAlign::BOTTOM:
            y = 0;
            break;
        case VAlign::MIDDLE:
            y = (elementHeight - textHeight) / 2;
            break;
        case VAlign::TOP:
            y = elementHeight - textHeight;
            break;
    }

    x += elementX;
    y += elementY;

    return std::make_tuple(x, y);
}

void renderText(const std::string& text, void* font, float x, float y, Color color) {
    float r, g, b, a;
    std::tie(r, g, b, a) = color;
    glColor4f(r, g, b, a);
    glRasterPos2f(x, y);
    for (const char* c = text.c_str(); *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

std::tuple<float, float, float, float> getOriginalColor() {
    float color[4];
    glGetFloatv(GL_CURRENT_COLOR, color);
    return std::make_tuple(color[0], color[1], color[2], color[3]);
}