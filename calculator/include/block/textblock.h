#pragma once

#include <string>
#include <tuple>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include "globals.h"
#include "ui.h"

// Classe de blocos de texto
class TextBlock : public UiElement {
private:
    std::string label;
    void* font;
    VAlign verticalAlign;
    HAlign horizontalAlign;
    Color bgColor;
    Color textColor;

    // Callbacks
    void (*onClick)(const TextBlock* self, float mouseX, float mouseY);
    void (*onHover)(const TextBlock* self, float mouseX, float mouseY);
    void (*onRelease)(const TextBlock* self, float mouseX, float mouseY);
    void (*onLongClick)(const TextBlock* self, float mouseX, float mouseY);

public:
    // Construtor
    TextBlock(std::string elementId, float x, float y, float width, float height,
           std::string label, void* font, 
           VAlign verticalAlign, HAlign horizontalAlign,
           Color textColor,
           Color bgColor, 
           void (*onClick)(const TextBlock* self, float mouseX, float mouseY) = nullptr,
           void (*onHover)(const TextBlock* self, float mouseX, float mouseY) = nullptr,
           void (*onRelease)(const TextBlock* self, float mouseX, float mouseY) = nullptr,
           void (*onLongClick)(const TextBlock* self, float mouseX, float mouseY) = nullptr) : UiElement(elementId, x, y, width, height) {
        this->label = label;
        this->font = font;
        this->verticalAlign = verticalAlign;
        this->horizontalAlign = horizontalAlign;
        this->textColor = textColor;
        this->bgColor = bgColor;
        this->onClick = onClick;
        this->onHover = onHover;
        this->onRelease = onRelease;
        this->onLongClick = onLongClick;
    }

    const std::string& getLabel() const { return this->label; }
    void* getFont() const { return this->font; }
    VAlign getVerticalTextAlign() const { return this->verticalAlign; }
    HAlign getHorizontalTextAlign() const { return this->horizontalAlign; }
    Color getBgColor() const { return this->bgColor; }
    Color getTextColor() const { return this->textColor; }
    void (*getOnClick() const)(const TextBlock* self, float mouseX, float mouseY) { return this->onClick; }
    void (*getOnHover() const)(const TextBlock* self, float mouseX, float mouseY) { return this->onHover; }
    void (*getOnRelease() const)(const TextBlock* self, float mouseX, float mouseY) { return this->onRelease; }
    void (*getOnLongClick() const)(const TextBlock* self, float mouseX, float mouseY) { return this->onLongClick; }

    void setLabel(const std::string& newLabel) { this->label = newLabel; }
    void setLabel(const char* newLabel) { this->label = std::string(newLabel); }
    void setFont(void* newFont) { this->font = newFont; }
    void setVerticalTextAlign(VAlign newAlign) { this->verticalAlign = newAlign; }
    void setHorizontalTextAlign(HAlign newAlign) { this->horizontalAlign = newAlign; }
    void setBgColor(Color newColor) { this->bgColor = newColor; }
    void setTextColor(Color newColor) { this->textColor = newColor; }
    void setOnClick(void (*callback)(const TextBlock* self, float mouseX, float mouseY)) { this->onClick = callback; }
    void setOnHover(void (*callback)(const TextBlock* self, float mouseX, float mouseY)) { this->onHover = callback; }
    void setOnRelease(void (*callback)(const TextBlock* self, float mouseX, float mouseY)) { this->onRelease = callback; }
    void setOnLongClick(void (*callback)(const TextBlock* self, float mouseX, float mouseY)) { this->onLongClick = callback; }


    // Métodos
    void draw();
    bool isMouseOver(float mouseX, float mouseY);
    void handleMouseClick(int button, int state, float mouseX, float mouseY);
    void handleMouseMove(float mouseX, float mouseY);
};