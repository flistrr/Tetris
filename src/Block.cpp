#include "Block.h"
#include "Field.h" // <--- Crucial include!

void Block::chose(int r, int startX)
{
    this->x = startX;
    this->y = 0;
    this->rotation = 0;

    switch (r)
    {
    case 0: this->shape = I_SHAPE[0]; this->type = 'I'; break;
    case 1: this->shape = O_SHAPE[0]; this->type = 'O'; break;
    case 2: this->shape = T_SHAPE[0]; this->type = 'T'; break;
    case 3: this->shape = L_SHAPE[0]; this->type = 'L'; break;
    case 4: this->shape = J_SHAPE[0]; this->type = 'J'; break;
    case 5: this->shape = S_SHAPE[0]; this->type = 'S'; break;
    case 6: this->shape = Z_SHAPE[0]; this->type = 'Z'; break;
    }
}

void Block::spawnBlock(Field &field)
{
    int figureHalfSize = 2;
    // Now valid because Field.h is included in this .cpp file
    int centerX = field.getWidth() / 2 - figureHalfSize; 
    
    const int figuresAmount = 7;
    int r = random(figuresAmount);
    chose(r, centerX);
}

void Block::rotatePiece(Field &field)
{
    int rotationLimit;
    switch (type) {
        case 'I': case 'S': case 'Z': rotationLimit = 2; break;
        case 'O': rotationLimit = 1; break;
        default: rotationLimit = 4; break;
    }

    int nextRotation = rotation + 1;
    if (nextRotation >= rotationLimit) nextRotation = 0;

    const int (*nextShape)[2] = nullptr;
    switch (type) {
        case 'I': nextShape = I_SHAPE[nextRotation]; break;
        case 'O': nextShape = O_SHAPE[0]; break;
        case 'T': nextShape = T_SHAPE[nextRotation]; break;
        case 'L': nextShape = L_SHAPE[nextRotation]; break;
        case 'J': nextShape = J_SHAPE[nextRotation]; break;
        case 'S': nextShape = S_SHAPE[nextRotation]; break;
        case 'Z': nextShape = Z_SHAPE[nextRotation]; break;
    }

    Block backup = *this;

    this->rotation = nextRotation;
    this->shape = nextShape;

    // Now valid
    if (field.checkCollision(*this, this->x, this->y)) 
    {
        *this = backup;
    }
}

// Added missing implementation
void Block::movePiece(int dir, Field &field)
{
    int newX = x + dir;
    
    // Check collision before moving
    if (!field.checkCollision(*this, newX, y))
    {
        x = newX;
    }
}