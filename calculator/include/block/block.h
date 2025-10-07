#pragma once

#include <tuple>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include "globals.h"
#include "ui.h"

// Classe de bloco genérico
class Block : public UiElement {
private:
    Color bgColor;

    // Callbacks
    void (*onClick)(const Block* self, float mouseX, float mouseY);
    void (*onHover)(const Block* self, float mouseX, float mouseY);
    void (*onRelease)(const Block* self, float mouseX, float mouseY);
    void (*onLongClick)(const Block* self, float mouseX, float mouseY);

public:
    // Construtor
    Block(std::string elementId, float x, float y, float width, float height,
           Color bgColor, 
           void (*onClick)(const Block* self, float mouseX, float mouseY) = nullptr,
           void (*onHover)(const Block* self, float mouseX, float mouseY) = nullptr,
           void (*onRelease)(const Block* self, float mouseX, float mouseY) = nullptr,
           void (*onLongClick)(const Block* self, float mouseX, float mouseY) = nullptr) : UiElement(elementId, x, y, width, height) {
        this->bgColor = bgColor;
        this->onClick = onClick;
        this->onHover = onHover;
        this->onRelease = onRelease;
        this->onLongClick = onLongClick;
    }

    Color getBgColor() const { return bgColor; }
    void (*getOnClick() const)(const Block* self, float mouseX, float mouseY) { return onClick; }
    void (*getOnHover() const)(const Block* self, float mouseX, float mouseY) { return onHover; }
    void (*getOnRelease() const)(const Block* self, float mouseX, float mouseY) { return onRelease; }
    void (*getOnLongClick() const)(const Block* self, float mouseX, float mouseY) { return onLongClick; }

    void setBgColor(Color newColor) { bgColor = newColor; }
    void setOnClick(void (*callback)(const Block* self, float mouseX, float mouseY)) { onClick = callback; }
    void setOnHover(void (*callback)(const Block* self, float mouseX, float mouseY)) { onHover = callback; }
    void setOnRelease(void (*callback)(const Block* self, float mouseX, float mouseY)) { onRelease = callback; }
    void setOnLongClick(void (*callback)(const Block* self, float mouseX, float mouseY)) { onLongClick = callback; }


    // Métodos
    void draw();
    bool isMouseOver(float mouseX, float mouseY);
    void handleMouseClick(int button, int state, float mouseX, float mouseY);
    void handleMouseMove(float mouseX, float mouseY);
};