#pragma once

#include <string>
#include <tuple>

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <GL/freeglut.h>

#include "globals.h"
#include "ui.h"

// Classe de botão
class Button : public UiElement {
private:
    std::string label;
    void* font;
    HAlign textHorizontalAlign;
    VAlign textVerticalAlign;
    Color textColor;
    Color bgColor;

    // Callbacks
    void (*onClick)(Button* self, float mouseX, float mouseY);
    void (*onHover)(Button* self, float mouseX, float mouseY);
    void (*onRelease)(Button* self, float mouseX, float mouseY);
    void (*onLongClick)(Button* self, float mouseX, float mouseY);

public:
    // Construtor
    Button(std::string elementId, float x, float y, float width, float height,
           const std::string& label, void* font, HAlign textHorizontalAlign, VAlign textVerticalAlign,
           Color textColor, Color bgColor,
           void (*onClick)(Button* self, float mouseX, float mouseY) = nullptr,
           void (*onHover)(Button* self, float mouseX, float mouseY) = nullptr,
           void (*onRelease)(Button* self, float mouseX, float mouseY) = nullptr,
           void (*onLongClick)(Button* self, float mouseX, float mouseY) = nullptr) : UiElement(elementId, x, y, width, height) {
        this->label = label;
        this->font = font;
        this->textHorizontalAlign = textHorizontalAlign;
        this->textVerticalAlign = textVerticalAlign;
        this->bgColor = bgColor;
        this->textColor = textColor;
        this->onClick = onClick;
        this->onHover = onHover;
        this->onRelease = onRelease;
        this->onLongClick = onLongClick;
    }

    const std::string& getLabel() const { return this->label; }
    void* getFont() const { return this->font; }
    HAlign getTextHorizontalAlign() const { return this->textHorizontalAlign; }
    VAlign getTextVerticalAlign() const { return this->textVerticalAlign; }
    Color getBgColor() const { return this->bgColor; }
    Color getTextColor() const { return this->textColor; }
    void (*getOnClick() const)(Button* self, float mouseX, float mouseY) { return this->onClick; }
    void (*getOnHover() const)(Button* self, float mouseX, float mouseY) { return this->onHover; }
    void (*getOnRelease() const)(Button* self, float mouseX, float mouseY) { return this->onRelease; }
    void (*getOnLongClick() const)(Button* self, float mouseX, float mouseY) { return this->onLongClick; }

    void setLabel(const std::string& newLabel) { this->label = newLabel; }
    void setLabel(const char* newLabel) { this->label = std::string(newLabel); }
    void setFont(void* newFont) { this->font = newFont; }
    void setTextHorizontalAlign(HAlign newAlign) { this->textHorizontalAlign = newAlign; }
    void setTextVerticalAlign(VAlign newAlign) { this->textVerticalAlign = newAlign; }
    void setBgColor(Color newColor) { this->bgColor = newColor; }
    void setTextColor(Color newColor) { this->textColor = newColor; }
    void setOnClick(void (*callback)(Button* self, float mouseX, float mouseY)) { this->onClick = callback; }
    void setOnHover(void (*callback)(Button* self, float mouseX, float mouseY)) { this->onHover = callback; }
    void setOnRelease(void (*callback)(Button* self, float mouseX, float mouseY)) { this->onRelease = callback; }
    void setOnLongClick(void (*callback)(Button* self, float mouseX, float mouseY)) { this->onLongClick = callback; }


    // Métodos de Interface
    void draw();
    bool isMouseOver(float mouseX, float mouseY);
    void handleMouseClick(int button, int state, float mouseX, float mouseY);
    void handleMouseMove(float mouseX, float mouseY);
};