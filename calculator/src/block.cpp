#include "block/block.h"

// Implementação dos métodos do Block
void Block::draw() {
    float r, g, b, a;
    float originalR, originalG, originalB, originalA;

    std::tie(originalR, originalG, originalB, originalA) = getOriginalColor();
    std::tie(r, g, b, a) = this->bgColor;

    // Desenhar fundo do bloco
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
        glVertex2f(getPositionX(), getPositionY());
        glVertex2f(getPositionX() + getWidth(), getPositionY());
        glVertex2f(getPositionX() + getWidth(), getPositionY() + getHeight());
        glVertex2f(getPositionX(), getPositionY() + getHeight());
    glEnd();

    glColor4f(originalR, originalG, originalB, originalA); // Restaurar cor original
}

bool Block::isMouseOver(float mouseX, float mouseY) {
    return mouseX >= this->getPositionX() && mouseX <= this->getPositionX() + this->getWidth() &&
           mouseY >= this->getPositionY() && mouseY <= this->getPositionY() + this->getHeight();
}   

void Block::handleMouseClick(int button, int state, float mouseX, float mouseY) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            if (this->isMouseOver(mouseX, mouseY)) {
                this->setIsPressed(true);
                if (this->getOnClick()) {
                    this->getOnClick()(this, mouseX, mouseY);
                }
            }
        } else if (state == GLUT_UP) {
            if (this->getIsPressed() && this->isMouseOver(mouseX, mouseY)) {
                if (this->getOnRelease()) {
                    this->getOnRelease()(this, mouseX, mouseY);
                }
            }
            this->setIsPressed(false);
        }
    }
}

void Block::handleMouseMove(float mouseX, float mouseY) {
    if (this->isMouseOver(mouseX, mouseY)) {
        if (!this->getIsHovered()) {
            this->setIsHovered(true);
            if (this->getOnHover()) {
                this->getOnHover()(this, mouseX, mouseY);
            }
        }
    } else {
        this->setIsHovered(false);
    }
}