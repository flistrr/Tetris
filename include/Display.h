#pragma once
#include <Arduino.h>
#include <LedControl.h>

// Font Definitions (8x8 bitmaps)
static const uint8_t LETTER_G[8] = {0x3C, 0x42, 0x40, 0x4E, 0x42, 0x42, 0x3C, 0x00};
static const uint8_t LETTER_A[8] = {0x18, 0x24, 0x42, 0x7E, 0x42, 0x42, 0x42, 0x00};
static const uint8_t LETTER_M[8] = {0x42, 0x66, 0x5A, 0x5A, 0x42, 0x42, 0x42, 0x00};
static const uint8_t LETTER_E[8] = {0x7E, 0x40, 0x5C, 0x40, 0x40, 0x40, 0x7E, 0x00};
static const uint8_t LETTER_O[8] = {0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x00};
static const uint8_t LETTER_V[8] = {0x42, 0x42, 0x42, 0x42, 0x42, 0x24, 0x18, 0x00};
static const uint8_t LETTER_R[8] = {0x7C, 0x42, 0x42, 0x7C, 0x48, 0x44, 0x42, 0x00};
static const uint8_t LETTER_EMPTY[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
static const uint8_t LETTER_P[8] = {0x7C, 0x42, 0x42, 0x7C, 0x40, 0x40, 0x40, 0x00};
static const uint8_t LETTER_L[8] = {0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7E, 0x00};
static const uint8_t LETTER_Y[8] = {0x42, 0x42, 0x24, 0x18, 0x18, 0x18, 0x18, 0x00};

class Display
{
private:
    LedControl &lc;
    int numModules;
    static const int MATRIX_SIZE = 8; // MAX7219 is always 8x8

    const uint8_t *charToLedLetter(char c)
    {
        switch (c)
        {
        case 'G':
            return LETTER_G;
        case 'A':
            return LETTER_A;
        case 'M':
            return LETTER_M;
        case 'E':
            return LETTER_E;
        case 'O':
            return LETTER_O;
        case 'V':
            return LETTER_V;
        case 'R':
            return LETTER_R;
        case 'P':
            return LETTER_P;
        case 'L':
            return LETTER_L;
        case 'Y':
            return LETTER_Y;
        default:
            return LETTER_EMPTY;
        }
    }

    const uint64_t images[12] = {
        0x00006192920c0000,
        0x000041a2120c0000,
        0x000001c23c000000,
        0x0000003ec1000000,
        0x0000182443800000,
        0x0000182424c30000,
        0x00000c9292610000,
        0x00000c12a2410000,
        0x0000003cc2010000,
        0x000000c33c000000,
        0x0000804324180000,
        0x0000c32424180000};

    const int imagesLength = sizeof(images) / 8;

public:
    Display(LedControl &lc, int numModules, int screenWidth)
        : lc(lc), numModules(numModules)
    {
        // screenWidth is not strictly needed for 8x8 char generation
        // but kept to match your constructor signature.
    }

    ~Display() {}

    void setup()
    {
        for (int i = 0; i < numModules; i++)
        {
            lc.shutdown(i, false);
            lc.setIntensity(i, 5); // Set brightness (0-15)
            lc.clearDisplay(i);
        }
    }

    void clearDisplay()
    {
        for (int i = 0; i < numModules; i++)
        {
            lc.clearDisplay(i);
        }
    }

    void PrintText(const char *text)
    {
        for (int m = 0; m < numModules; m++)
        {
            // Stop if string ends before filling all modules
            if (text[m] == '\0')
                break;

            const uint8_t *letter = charToLedLetter(text[m]);

            // Buffer for the rotated letter
            uint8_t rotatedLetter[MATRIX_SIZE] = {0};

            // Rotate 90° CW Logic: (x,y) -> (7-y, x)
            rotateMatrixSymbol(letter, rotatedLetter);

            // Map character to physical module
            // Assuming Module 3 is Top, Module 0 is Bottom
            int module = numModules - 1 - m;

            for (int row = 0; row < MATRIX_SIZE; row++)
            {
                lc.setRow(module, row, rotatedLetter[row]);
            }
        }
    }

    void rotateMatrixSymbol(const uint8_t *letter, uint8_t *rotatedLetter)
    {
        for (int y = 0; y < MATRIX_SIZE; y++)
        {
            for (int x = 0; x < MATRIX_SIZE; x++)
            {
                // Check if pixel is ON in original font
                if (bitRead(letter[y], x))
                {
                    int newX = 7 - y;
                    int newY = x;
                    bitSet(rotatedLetter[newY], newX);
                }
            }
        }
    }

    void gameOverAnimation()
    {
        // 1. Calculate how many frames are in the animation
        int animationFrames = sizeof(images) / sizeof(images[0]);

        // 2. Loop through every frame in the array
        for (int i = 0; i < animationFrames; i++)
        {
            uint64_t currentFrame = images[i];

            // 3. Apply this frame to all modules (screens)
            for (int m = 0; m < numModules; m++)
            {

                // 4. Update all 8 rows for the current module
                for (int i = 0; i < 4; i++)
                {
                    for (int r = 0; r < 8; r++)
                    {
                        // Extract the specific byte for this row using bit shifting
                        // (r * 8) shifts the data to reach the correct byte position
                        byte rowData = (currentFrame >> (r * 8)) & 0xFF;

                        lc.setRow(m, r, rowData);
                    }
                }
            }

            // Control the speed of the animation here (e.g., 100ms per frame)
            delay(100);
        }

        // Optional: Pause on the final image before clearing
        delay(1000);
        clearDisplay();
        PrintText("GAME");
        delay(1000);
        PrintText("OVER");
        delay(1000);
        clearDisplay();
    }
};