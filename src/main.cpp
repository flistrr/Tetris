#include <Arduino.h>
#include "Game.h"

// Create the global game instance
Game game;

void setup()
{
    // Initialize hardware (Pins, Serґial, Display, RandomSeed)
    // This MUST be called here, not in the constructor.
    game.init();
}

void loop()
{
    // Run the main game logic (Input -> Physics -> Draw)
    game.update();
}