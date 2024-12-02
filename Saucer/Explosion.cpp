// Engine includes.
#include "EventStep.h"
#include "GameManager.h"
#include "LogManager.h"
#include "ResourceManager.h"
#include "WorldManager.h"

// Game includes
#include "Explosion.h"

Explosion::Explosion() {
	// Link to "explosion" sprite
	if (setSprite("explosion") == 0)
	{
		// Set time to live as long as sprite length
		time_to_live = getAnimation().getSprite()->getFrameCount();
	}
	else
	{
		time_to_live = 0;
	}

	// Set object type
	setType("Explosion");	

	registerInterest(df::STEP_EVENT);

	setSolidness(df::SPECTRAL);
}

// Handle event.
// Return 0 if ignored, else 1.
int Explosion::eventHandler(const df::Event * p_e) {
	if (p_e->getType() == df::STEP_EVENT) {
		step();
		return 1;
	}

	// If get here, have ignored this event.
	return 0;
}

void Explosion::step() {
	time_to_live--;
	if (time_to_live <= 0) {
		WM.markForDelete(this);
	}
}