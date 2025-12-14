#pragma once
#include <Arduino.h>
#include <LedControl.h>
#include "Display.h"
#include "DebButton.h"
#include "Field.h"
#include "Block.h"
#include "Buzzer.h"

// Define direction constants if not defined elsewhere
#define LEFT 1
#define RIGHT -1

class Game
{
private:
	// --- Hardware Constants ---
	const int DIN_PIN = 6;
	const int CLK_PIN = 5;
	const int CS_PIN = 3;
	const int SW_PIN = 7;
	const int VRX_PIN = A0;
	const int VRY_PIN = A1;
	const int BUZZER_PIN = 8;

	// --- Game Constants ---
	const int MODULES = 4;
	const int SCREEN_W = 8;
	const int SCREEN_H = SCREEN_W * MODULES; // 32

	// --- Timing ---
	const unsigned long moveInterval = 200;
	const unsigned long refreshInterval = 33;
	unsigned long dropInterval = 500;
	unsigned long lastDrop = 0;
	unsigned long lastMove = 0;
	unsigned long lastRefresh = 0;

	// --- Objects ---
	// Note: Objects are initialized in the initialization list or setup()
	LedControl lc;
	Display display;
	DebButton btnRotate;

	// The Game owns the Logic Objects
	Field gameField;
	Block currentBlock;
	Buzzer buzzer;

public:
	// Constructor initializes the objects
	Game() : lc(DIN_PIN, CLK_PIN, CS_PIN, MODULES),
		 display(lc, MODULES, SCREEN_W),
		 btnRotate(SW_PIN),
		 gameField(),	    // Default constructor of Field
		 currentBlock(),    // Default constructor of Block
		 buzzer(BUZZER_PIN) // Initialize Buzzer with pin
	{
	}

	void init();
	void resetGame();
	void update();
	void refreshScreen();
	void handleInput();
	void handleGravity(); // Renamed from dropingPiece for clarity

	// Getters if needed
	LedControl &getLedControl() { return lc; }
	Display &getDisplay() { return display; }
	Buzzer &getBuzzer() { return buzzer; }
};

// --- IMPLEMENTATION ---

void Game::init()
{
	Serial.begin(9600);
	btnRotate.attach(); // Ensure DebButton has this method, or use begin()

	// Random seed based on unconnected analog pin
	randomSeed(analogRead(A5));

	display.setup(); // Ensure Display class has setup/init

	// Initialize display hardware
	for (int i = 0; i < MODULES; i++)
	{
		lc.shutdown(i, false);
		lc.setIntensity(i, 3);
		lc.clearDisplay(i);
	}
}

void Game::resetGame()
{
	memset(gameField.getField(), 0, gameField.getHeight());
	display.clearDisplay();
	currentBlock.spawnBlock(gameField);
	buzzer.sfxGameOver(); 
	lastDrop = millis();
	lastRefresh = millis();
}

void Game::refreshScreen()
{
	unsigned long now = millis();
	if (now - lastRefresh >= refreshInterval)
	{
		// Pass the block and the ledControl to the field to draw
		gameField.writeBuffer(currentBlock, lc);
		lastRefresh = now;
	}
}

void Game::handleInput()
{
	unsigned long now = millis();
	int ax = analogRead(VRX_PIN);
	int ay = analogRead(VRY_PIN); // Read Y for drop speed if needed

	// -- Horizontal Movement --
	if (now - lastMove > moveInterval)
	{
		if (ax < 400)
		{
			// Assuming Block has movePiece(int dir, Field &field)
			// You must pass gameField so the block can check collisions
			currentBlock.movePiece(RIGHT, gameField);
			buzzer.sfxMove(); // Play move sound
			lastMove = now;
		}
		else if (ax > 600)
		{
			currentBlock.movePiece(LEFT, gameField);
			buzzer.sfxMove(); // Play move sound
			lastMove = now;
		}
	}

	// -- Rotation --
	btnRotate.update();	   // Update button state
	if (btnRotate.isClicked()) // Assuming isClicked() or isClickedOnce()
	{
		currentBlock.rotatePiece(gameField);
		buzzer.sfxRotate(); // Play rotate sound
	}

	// -- Fast Drop (Optional) --
	if (ay > 600)
		dropInterval = 40; // Fast
	else
		dropInterval = 500; // Normal
}

void Game::handleGravity()
{
	unsigned long now = millis();
	if (now - lastDrop > dropInterval)
	{
		// Field::dropPiece handles the logic:
		// 1. Checks if it can move down.
		// 2. If not, it locks the piece and spawns a new one.
		// 3. If it hits the top, it triggers Game Over.

		// Note: Field::dropPiece might need to signal Game Over.
		// Ideally, it should return a bool or status.
		// For now, based on your previous code, we pass the block.
		if (gameField.dropPiece(currentBlock))
		{
			display.gameOverAnimation();
			delay(500);		   // Pause before reset
			display.PrintText("PLAY");
			
			btnRotate.waitForButtonPress(); // Wait for user to press button
			resetGame();			// WE call reset here, where it is allowed!
		} // If Game Over, reset
		buzzer.sfxHardDrop(); // Play drop sound
		lastDrop = millis();
	}
}

void Game::update()
{
	handleInput();
	handleGravity();
	refreshScreen();
}
