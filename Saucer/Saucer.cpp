#include "LogManager.h"
#include "WorldManager.h"
#include "ResourceManager.h"
#include "EventOut.h"
#include "EventView.h"
#include <stdlib.h>

#include "Saucer.h"
#include "Explosion.h"
#include "EventNuke.h"
#include "Points.h"

Saucer::Saucer() {
	// Setup "saucer" sprite
	setSprite("saucer");

	// Register for events the object is interested in
	registerInterest(NUKE_EVENT);

	// Set object type.
	setType("Saucer");

	// Set speed in horizontal direction.
	setVelocity(df::Vector(-0.25, 0)); // 1 space left every 4 frames

	// Set starting location (middle of window, right edge).
	/*int world_horiz = WM.getBoundary().getHorizontal();
	int world_vert = WM.getBoundary().getVertical();
	df::Vector p(world_horiz / 2, world_vert / 2);
	setPosition(p);*/

	// Move Saucer to start location.
	moveToStart();
}

Saucer::~Saucer() {
	// Send "view" event with points to interested ViewObjects. Add 10 points.
	df::EventView ev(POINTS_STRING, 10, true);
	WM.onEvent(&ev);
}

int Saucer::eventHandler(const df::Event* p_e) {
	if (p_e->getType() == df::OUT_EVENT) {
		out();
		return 1;
	}

	if (p_e->getType() == df::COLLISION_EVENT) {
		const df::EventCollision* p_collision_event = dynamic_cast <df::EventCollision const*> (p_e);
		hit(p_collision_event);
		return 1;
	}

	if (p_e->getType() == NUKE_EVENT) {
		// Create an explosion.
		Explosion* p_explosion = new Explosion;
		p_explosion->setPosition(this->getPosition());

		// Delete self
		WM.markForDelete(this);

		// Saucers appear stay around perpetually.
		new Saucer;

		return 1;
	}

	return 0;
}

// If moved off left edge, move back to far right.
void Saucer::out() {
	// If haven't moved off left edge, then nothing to do.
	if (getPosition().getX() >= 0)
		return;

	// Otherwise, move back to far right.
	moveToStart();

	// Spawn new Saucer to make the game get harder.
	new Saucer;
}

// Move Saucer to starting location on right side of window.
void Saucer::moveToStart() {
	df::Vector temp_pos;

	// Get world boundaries.
	float world_horiz = WM.getBoundary().getHorizontal();
	float world_vert = WM.getBoundary().getVertical();

	// Pick random horizontal location on right side of window.
	temp_pos.setX(world_horiz + rand() % (int) world_horiz + 3.0f);

	// Pick random vertical location on right side of window.
	temp_pos.setY(rand() % (int) (world_vert-4) + 4.0f);

	// If collision, move right slightly until empty space.
	df::ObjectList collision_list = WM.getCollisions(this, temp_pos);
	while (!collision_list.isEmpty()) {
		temp_pos.setX(temp_pos.getX() + 1);
		collision_list = WM.getCollisions(this, temp_pos);
	}

	// Move saucer to new location.
	WM.moveObject(this, temp_pos);
}

// Called with Saucer collides.
void Saucer::hit(const df::EventCollision* p_collision_event) {

	// If Saucer on Saucer, ignore.
	if ((p_collision_event->getObject1()->getType() == "Saucer") &&
		(p_collision_event->getObject2()->getType() == "Saucer"))
		return;

	// If Bullet, create explosion and make new Saucer.
	if ((p_collision_event->getObject1()->getType() == "Bullet") ||
		(p_collision_event->getObject2()->getType() == "Bullet")) {

		// Create an explosion.
		Explosion* p_explosion = new Explosion;
		p_explosion->setPosition(this->getPosition());

		// Saucers appear stay around perpetually.
		new Saucer;
	}

	// If the saucer hit the Hero, mark both objects for deletion.
	if (((p_collision_event->getObject1()->getType()) == "Hero") ||
		((p_collision_event->getObject2()->getType()) == "Hero")) {
		WM.markForDelete(p_collision_event -> getObject1());
		WM.markForDelete(p_collision_event->getObject2());
	}

	// Play "explode" sound
	df::Sound* p_sound = RM.getSound("explode");
	if (p_sound)
		p_sound->play();
}