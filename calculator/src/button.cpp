#include <iostream>

#include "button.h"
#include "ui.h"

// Implementação dos métodos do Button

void Button::draw() {
    float r, g, b, a;
    float originalR, originalG, originalB, originalA;
    float textX, textY;

    std::tie(originalR, originalG, originalB, originalA) = getOriginalColor();
    std::tie(r, g, b, a) = bgColor;

    // Desenhar fundo do botão
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
        glVertex2f(getPositionX(), getPositionY());
        glVertex2f(getPositionX() + getWidth(), getPositionY());
        glVertex2f(getPositionX() + getWidth(), getPositionY() + getHeight());
        glVertex2f(getPositionX(), getPositionY() + getHeight());
    glEnd();
    
    // Renderizar texto
    if (this->getFont() && !this->getLabel().empty()) {
        std::tie(r, g, b, a) = textColor;
        glColor4f(r, g, b, a);
        
        std::tie(textX, textY) = positionTextOnAlignment(
            this->getLabel(), 
            this->getFont(), 
            this->getTextVerticalAlign(), 
            this->getTextHorizontalAlign(),
            this->getPositionX(),
            this->getPositionY(),
            this->getWidth(), 
            this->getHeight()
        );
        
        // Posicionar e renderizar o texto
        renderText(this->getLabel(), this->getFont(), textX, textY, this->getTextColor());
    }

    glColor4f(originalR, originalG, originalB, originalA); // Restaurar cor original
}

bool Button::isMouseOver(float mouseX, float mouseY) {
    return mouseX >= this->getPositionX() && mouseX <= this->getPositionX() + this->getWidth() &&
           mouseY >= this->getPositionY() && mouseY <= this->getPositionY() + this->getHeight();
}

void Button::handleMouseClick(int button, int state, float mouseX, float mouseY) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            if (isMouseOver(mouseX, mouseY)) {
                this->setIsPressed(true);
                if (this->getOnClick()) this->getOnClick()(this, mouseX, mouseY);
            }
        } else if (state == GLUT_UP) {
            if (this->getIsPressed() && isMouseOver(mouseX, mouseY)) {
                if (this->getOnRelease()) this->getOnRelease()(this, mouseX, mouseY);
            }
            this->setIsPressed(false);
        }
    }
}

void Button::handleMouseMove(float mouseX, float mouseY) {
    if (isMouseOver(mouseX, mouseY)) {
        if (!this->getIsHovered()) {
            this->setIsHovered(true);
            if (this->getOnHover()) this->getOnHover()(this, mouseX, mouseY);
        }
    } else {
        this->setIsHovered(false);
    }
    glutPostRedisplay(); // Força redesenho quando hover muda
}