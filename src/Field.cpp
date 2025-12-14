#include "Field.h"
#include <LedControl.h> 

// Constructor
Field::Field() : buzzer(8) 
{
    field = new uint8_t[HEIGHT]{0};
}

// Destructor
Field::~Field() {
    delete[] field;
}

// --- LOGIC ---

void Field::checkForFullRows()
{
    for (int y = 0; y < HEIGHT; y++)
    {
        if (field[y] == 0xFF) // Row is full
        { 
            // Shift rows down
            for (int j = y; j > 0; j--)
            {
                field[j] = field[j - 1];
            }
            field[0] = 0; // Clear top row
            buzzer.sfxTetris(); 
        }
    }
}

void Field::addPieceToField(Block &block)
{
    for (int i = 0; i < PIXELS_PER_FIGURE; i++)
    {
        int xx = block.getX() + block.getShape()[i][0];
        int yy = block.getY() + block.getShape()[i][1];

        if (yy >= 0 && yy < HEIGHT)
        {
            bitSet(field[yy], xx);
        }
    }
}

bool Field::checkCollision(Block &block, int newX, int newY)
{
    for (int i = 0; i < PIXELS_PER_FIGURE; i++)
    {
        int fieldX = newX + block.getShape()[i][0];
        int fieldY = newY + block.getShape()[i][1];

        // 1. WALLS: Check if we are outside the width (0 to 7)
        if (fieldX < 0 || fieldX >= WIDTH) 
        {
            return true;
        }

        // 2. FLOOR: Check if we hit the bottom
        if (fieldY >= HEIGHT) 
        {
            return true;
        }

        // 3. STACK: Check collision with existing blocks
        // We only check if Y is positive (inside the visible field)
        if (fieldY >= 0) 
        {
            if (bit_is_set(field[fieldY], fieldX)) 
            {
                return true;
            }
        }
    }
    return false;
}

bool Field::isCollisionAtTop(Block &block, int newX, int newY)
{
    for (int i = 0; i < PIXELS_PER_FIGURE; i++)
    {
        int fieldX = newX + block.getShape()[i][0];
        int fieldY = newY + block.getShape()[i][1];

        if (fieldY < 0 && (fieldX < 0 || fieldX >= WIDTH)) return true;
        if (fieldY < 0 && fieldY >= 0 && bit_is_set(field[fieldY], fieldX)) return true;
    }
    return false;
}

void Field::placeBlock(Block &block)
{
    addPieceToField(block);
    checkForFullRows();
}

// THIS IS THE FIXED FUNCTION
bool Field::dropPiece(Block &block)
{
    if (!checkCollision(block, block.getX(), block.getY() + 1))
    {
        block.setY(block.getY() + 1);
        return false; // Game continues
    }
    else
    {
        // Collision detected
        bool hitTop = false;
        for (int i = 0; i < PIXELS_PER_FIGURE; i++)
        {
            int landY = block.getY() + block.getShape()[i][1];
            if (landY < 0)
            {
                hitTop = true;
                break;
            }
        }
        if (block.getY() <= 0)
        {
            hitTop = true;
        }

        if (hitTop)
        {
            return true; // SIGNAL GAME OVER
        }
        else
        {
            placeBlock(block);
            block.spawnBlock(*this); 
            return false; // Game continues
        }
    }
}

void Field::writeBuffer(Block &block, LedControl &lc) 
{
    uint8_t buf[MODULES][8] = {}; 

    // A. Draw Fixed Blocks
    for (int y = 0; y < HEIGHT; y++)
    {
        uint8_t row = field[y];
        if (!row) continue;

        int mod = MODULES - 1 - (y / WIDTH);
        int verticalOffsetINModule = (y % WIDTH);
        int bitPos = (7 - verticalOffsetINModule);

        for (int col = 0; col < WIDTH; col++)
        {
            if (bit_is_set(row, col))
            {
                bitSet(buf[mod][col], bitPos);
            }
        }
    }

    // B. Draw Active Block
    for (int i = 0; i < PIXELS_PER_FIGURE; i++)
    {
        int fieldX = block.getX() + block.getShape()[i][0];
        int fieldY = block.getY() + block.getShape()[i][1];

        if (fieldX < 0 || fieldX >= WIDTH || fieldY < 0 || fieldY >= HEIGHT)
            continue;

        int mod = MODULES - 1 - (fieldY / WIDTH);
        int bitPos = (7 - (fieldY % WIDTH));

        if(mod >= 0 && mod < MODULES) {
            bitSet(buf[mod][fieldX], bitPos);
        }
    }

    // C. Draw to MAX7219
    for (int module = 0; module < MODULES; module++)
    {
        for (int row = 0; row < 8; row++)
        {
            lc.setRow(module, row, buf[module][row]);
        }
    }
}