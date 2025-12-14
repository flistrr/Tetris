#pragma once
#include "Shapes.h"
#include <Arduino.h>

class Field; // Forward declaration

class Block
{
private:
    const int (*shape)[2]; 
    int x, y;              
    int rotation;          
    char type;             

public:
    // Constructor
    Block(const int (*shape)[2], int x, int y, int rotation, char type)
        : shape(shape), x(x), y(y), rotation(rotation), type(type) {};

    // Default Constructor
    Block() : shape(nullptr), x(0), y(0), rotation(0), type(' ') {};

    // Getters/Setters
    int getX() { return x; };
    int getY() { return y; };
    void setX(int newX) { x = newX; };
    void setY(int newY) { y = newY; };
    const int (*getShape())[2] { return shape; };
    void setShape(const int (*newShape)[2]) { shape = newShape; };
    int getRotation() { return rotation; };
    void setRotation(int newRotation) { rotation = newRotation; };
    char getType() { return type; };
    void setType(char newType) { type = newType; };

    // --- LOGIC DECLARATIONS ONLY ---
    // We moved the implementation to Block.cpp
    
    void chose(int r, int startX);
    
    void spawnBlock(Field &field);
    
    void rotatePiece(Field &field);
    
    // Updated signature to accept direction
    void movePiece(int dir, Field &field); 
};