//
// game.cpp
// 

// Engine includes.
#include "GameManager.h"
#include "LogManager.h"
#include "ResourceManager.h"
#include "Color.h"
#include "Pause.h"

#include "Saucer.h"
#include "Hero.h"
#include "Points.h"
#include "Star.h"
#include "GameStart.h"

// Declare Prototypes
void loadResources(void);
void populateWorld(void);
void loadSounds(void);

int main(int argc, char* argv[]) {

    // Start up game manager.
    if (GM.startUp()) {
        LM.writeLog("Error starting game manager!");
        GM.shutDown();
        return 1;
    }

    // Set flush of logfile during development (when done, make false).
    LM.setFlush(true);

    // Show splash screen.
    df::splash();

    // Load game resources.
    loadResources();

    // Populate game world with some objects.
    populateWorld();

    // Enable player to pause game.
    new df::Pause(df::Keyboard::F10);

    // Run game (this blocks until game loop is over).
    GM.run();

    // Shut everything down.
    GM.shutDown();

    return 0;
}

void loadResources(void) {
    // Load saucer sprite.
    RM.loadSprite("sprites/saucer-spr.txt", "saucer");
	// Load hero sprite.
	RM.loadSprite("sprites/ship-spr.txt", "ship");
	// Load bullet sprite.
	RM.loadSprite("sprites/bullet-spr.txt", "bullet");
	// Load explosion sprite.
	RM.loadSprite("sprites/explosion-spr.txt", "explosion");
	// Load gameover sprite.
	RM.loadSprite("sprites/gameover-spr.txt", "gameover");
    // Load gamestart sprite
	RM.loadSprite("sprites/gamestart-spr.txt", "gamestart");
    // Load start music
	RM.loadMusic("sounds/start-music.wav", "start music");
}

// Most stuff moved to GameStart object.
//void populateWorld(void) {
//    new Hero;
//    //new Saucer;
//     
//    // Setup heads-up display
//	new Points; // Points display
//
//    // Count of nukes
//	df::ViewObject* p_vo = new df::ViewObject;
//	p_vo->setLocation(df::TOP_LEFT);
//	p_vo->setViewString("Nukes");
//	p_vo->setValue(1);
//	p_vo->setColor(df::YELLOW);
//
//	// Spawn a bunch of saucers
//	for (int i = 0; i < 16; i++) {
//		new Saucer;
//	}
//
//    // Create some stars
//    for (int i = 0; i < 16; i++)
//        new Star;
//}

void populateWorld(void) {
    // Load sounds
	loadSounds();
    
    // Spawn some Stars.
    for (int i = 0; i < 16; i++)
        new Star;

    // Create GameStart object.
    new GameStart();
}

void loadSounds(void) {
	// Load sounds.
	RM.loadSound("sounds/fire.wav", "fire");
	RM.loadSound("sounds/explode.wav", "explode");
	RM.loadSound("sounds/game-over.wav", "game over");
	RM.loadSound("sounds/nuke.wav", "nuke");
}