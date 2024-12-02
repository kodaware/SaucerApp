// Engine includes.
#include "EventMouse.h"
#include "WorldManager.h"
#include "DisplayManager.h"

// Game includes
#include "Reticle.h"

Reticle::Reticle() {
	// Set object type
	setType("Reticle");

	// Set solidness to SOFT, so can pass through Hero
	setSolidness(df::SPECTRAL);

	// Set Reticle to be in the foreground
	setAltitude(df::MAX_ALTITUDE);

	// Set starting location to center of window
	df::Vector p(WM.getView().getHorizontal() / 2, WM.getView().getVertical() / 2);
	setPosition(p);

	// Register for events
	registerInterest(df::MSE_EVENT);
}

int Reticle::eventHandler(const df::Event *p_e) {
	if (p_e->getType() == df::MSE_EVENT)
	{
		const df::EventMouse* p_mouse_event = dynamic_cast <const df::EventMouse*> (p_e);
		// Change location to new mouse position
		setPosition(p_mouse_event->getMousePosition());
		return 1;
	}
	return 0;
}

int Reticle::draw() {
	return DM.drawCh(getPosition(), RETICLE_CHAR, df::RED);
}