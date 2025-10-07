#include "globals.h"

float convertMouseX(int x) {
    return (float)x - WINDOW_WIDTH/2;
}

float convertMouseY(int y) {
    return WINDOW_HEIGHT/2 - (float)y; // Y invertido
}