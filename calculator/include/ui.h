#pragma once

#include <string>
#include <tuple>
#include "globals.h"

class UiElement {
private:
    std::string elementId;
    bool isHovered;
    bool isPressed;
    float x, y;
    float width, height;

    // Callbacks
    void (*onClick)();
    void (*onHover)();
    void (*onRelease)();
    void (*onLongClick)();

public:
    // Construtor
    UiElement(std::string elementId, float x, float y, float width, float height) {
        this->elementId = elementId;
        this->x = x;
        this->y = y;
        this->width = width;
        this->height = height;
        isHovered = false;
        isPressed = false;
        onClick = nullptr;
        onHover = nullptr;
        onRelease = nullptr;
        onLongClick = nullptr;
    }

    // Getters
    const std::string& getId() const { return elementId; }
    bool getIsHovered() const { return isHovered; }
    bool getIsPressed() const { return isPressed; }
    float getPositionX() const { return x; }
    float getPositionY() const { return y; }
    float getWidth() const { return width; }
    float getHeight() const { return height; }
    void (*getOnClick() const)() { return onClick; }
    void (*getOnHover() const)() { return onHover; }
    void (*getOnRelease() const)() { return onRelease; }
    void (*getOnLongClick() const)() { return onLongClick; }

    // Setters
    void setIsHovered(bool hovered) { isHovered = hovered; }
    void setIsPressed(bool pressed) { isPressed = pressed; }
    void setPositionX(float newX) { x = newX; }
    void setPositionY(float newY) { y = newY; }
    void setWidth(float newWidth) { width = newWidth; }
    void setHeight(float newHeight) { height = newHeight; }
    void setOnClick(void (*callback)()) { onClick = callback; }
    void setOnHover(void (*callback)()) { onHover = callback; }
    void setOnRelease(void (*callback)()) { onRelease = callback; }
    void setOnLongClick(void (*callback)()) { onLongClick = callback; }

    // Métodos de interface
    virtual void draw();
    virtual bool isMouseOver(float mouseX, float mouseY);
    virtual void handleMouseClick(int button, int state, float mouseX, float mouseY);
    virtual void handleMouseMove(float mouseX, float mouseY);
};

std::tuple<float, float> positionTextOnAlignment(const std::string& text, void* font, VAlign vAlign, HAlign hAlign, float elementX, float elementY, float elementWidth, float elementHeight);

void renderText(const std::string& text, void* font, float x, float y, Color color);

std::tuple<float, float, float, float> getOriginalColor();