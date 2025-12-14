#pragma once
#include <Arduino.h>
#include "Block.h"
#include "Buzzer.h"

// Forward declaration allows compiling without circular dependency
class LedControl; 

class Field
{
private:
    static const int WIDTH = 8;
    static const int HEIGHT = 32;
    static const int MODULES = 4;
    static const int PIXELS_PER_FIGURE = 4;

    uint8_t *field;
    Buzzer buzzer;

public:
    // Constructor
    Field();
    
    // Destructor
    ~Field();

    // Getters
    int getWidth() const { return WIDTH; }
    int getHeight() const { return HEIGHT; }
    int getModules() const { return MODULES; }
    int getPixelsPerPiece() const { return PIXELS_PER_FIGURE; }

    uint8_t *getField() { return field; }
    void setField(uint8_t *newField) { field = newField; }

    // --- LOGIC ---
    void checkForFullRows();
    void addPieceToField(Block &block);
    bool checkCollision(Block &block, int newX, int newY);
    bool isCollisionAtTop(Block &block, int newX, int newY);
    void placeBlock(Block &block);
    
    // Returns TRUE if Game Over, FALSE if safe
    bool dropPiece(Block &block);

    // Render function
    void writeBuffer(Block &block, LedControl &lc);
};