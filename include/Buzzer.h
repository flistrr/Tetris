#pragma once
#include <Arduino.h>

class Buzzer
{
private:
    const int buzzerPin;

public:
    Buzzer(int pin) : buzzerPin(pin)
    {
    }

    

    // ==========================================
    // SOUND EFFECT FUNCTIONS
    // Copy these into your own game project!
    // ==========================================

    // 1. Piece Move (Short, sharp blip)
    void sfxMove()
    {
        tone(buzzerPin, 600, 10); // 600Hz for 10ms
    }

    // 2. Piece Rotate (Slightly longer, higher pitch)
    void sfxRotate()
    {
        tone(buzzerPin, 1200, 20);
        // Small delay to prevent sounds from overlapping too fast
        delay(20);
    }

    // 3. Hard Drop (Fast falling sweep to simulate a "thud")
    void sfxHardDrop()
    {
        // Quickly slide from 300Hz down to 60Hz
        for (int f = 300; f > 60; f -= 20)
        {
            tone(buzzerPin, f);
            delay(2);
        }
        noTone(buzzerPin);
    }

    // 4. Line Clear (Classic "Zing!" rising sweep)
    void sfxLineClear()
    {
        // Rapid rising tone
        for (int f = 800; f < 2000; f += 100)
        {
            tone(buzzerPin, f);
            delay(15);
        }
        noTone(buzzerPin);
    }

    // 5. TETRIS! (Clear 4 lines - More celebratory)
    void sfxTetris()
    {
        // A two-part fast arpeggio
        // Part 1: Rising
        for (int f = 800; f < 2500; f += 200)
        {
            tone(buzzerPin, f);
            delay(30);
        }
        // Part 2: High trill
        tone(buzzerPin, 2000, 100);
        delay(100);
        tone(buzzerPin, 2500, 150);
        delay(150);
        noTone(buzzerPin);
    }

    // 6. Game Over (Descending sad scale)
    void sfxGameOver()
    {
        int melody[] = {1000, 800, 600, 400, 300, 200};
        int duration = 150;

        for (int i = 0; i < 6; i++)
        {
            tone(buzzerPin, melody[i], duration);
            delay(duration);
        }

        // Final long low note
        tone(buzzerPin, 100, 1000);
        delay(1000);
        noTone(buzzerPin);
    }

    void clearLines()
    {
    }
};
