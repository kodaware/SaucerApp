#include "LogManager.h"
#include "WorldManager.h"
#include "ResourceManager.h"
#include "EventStep.h"
#include "GameManager.h"
#include "EventMouse.h"
#include "EventView.h"

// Game includes
#include "Hero.h"
#include "Bullet.h"
#include "Reticle.h"
#include "EventNuke.h"
#include "GameOver.h"

Hero::Hero() {	
	// Link to "ship" sprite
	setSprite("ship");

	// Register for events the object is interested in
	registerInterest(df::KEYBOARD_EVENT);
	registerInterest(df::MSE_EVENT);

	// Need to update rate control each step.
	registerInterest(df::STEP_EVENT);

	// Set object type
	setType("Hero");

	// Set starting location (center of window, left edge)
	df::Vector p(7, WM.getBoundary().getVertical() / 2);
	setPosition(p);

	// Set object attributes that control actions
	move_slowdown = 2;
	move_countdown = move_slowdown;
	fire_slowdown = 15;
	fire_countdown = fire_slowdown;
	nuke_count = 1;

	// Create reticle for aiming.
	p_reticle = new Reticle;
	p_reticle->draw();
}

Hero::~Hero() {
	// End game if hero is destroyed
	//GM.setGameOver();

	// Create GameOver object
	new GameOver;

	// Mark Reticle for deletion
	WM.markForDelete(p_reticle);

	// Make a big explosion with particles
	df::addParticles(df::SPARKS, getPosition(), 4, df::RED);
}

// Handle event
int Hero::eventHandler(const df::Event* p_e) {
	if (p_e->getType() == df::KEYBOARD_EVENT)
	{
		const df::EventKeyboard* p_keyboard_event = dynamic_cast <const df::EventKeyboard*> (p_e);
		kbd(p_keyboard_event);
		return 1;
	}

	if (p_e->getType() == df::STEP_EVENT) {
		step();
		return 1;
	}

	if (p_e->getType() == df::MSE_EVENT) {
		const df::EventMouse* p_mouse_event = dynamic_cast <const df::EventMouse*> (p_e);
		if (p_mouse_event->getMouseAction() == df::CLICKED) {
			mouse(p_mouse_event);
			return 1;
		}		
	}

	return 0;
}

// Take appropriate action according to key pressed
void Hero::kbd(const df::EventKeyboard *p_keyboard_event) {
	switch (p_keyboard_event->getKey())
	{		
		case df::Keyboard::W:	// up
			if (p_keyboard_event->getKeyboardAction() == df::KEY_DOWN)
			{
				move(-1);
			}
			break;
		case df::Keyboard::S:	// down
			if (p_keyboard_event->getKeyboardAction() == df::KEY_DOWN)
			{
				move(+1);
			}
			break;
		case df::Keyboard::Q:	// quit
			if (p_keyboard_event->getKeyboardAction() == df::KEY_PRESSED)
			{
				//GM.setGameOver();
				WM.markForDelete(this);
			}
			break;
		case df::Keyboard::SPACE:	// nuke
			if (p_keyboard_event->getKeyboardAction() == df::KEY_PRESSED)
			{
				nuke();
			}
			break;
	}
	return;
}

// Take appropriate action according to mouse action
void Hero::mouse(const df::EventMouse *p_mouse_event) {
	if ((p_mouse_event->getMouseAction() == df::CLICKED) && (p_mouse_event->getMouseButton() == df::Mouse::LEFT))
	{
		fire(p_mouse_event->getMousePosition());
	}
}

void Hero::move(int dy) {
	// See if time to move
	if (move_countdown > 0)
		return;
	move_countdown = move_slowdown;

	df::Vector new_pos(getPosition().getX(), getPosition().getY() + dy);
	// If stays on window, allow move
	if ((new_pos.getY() > 3) &&
		(new_pos.getY() < WM.getBoundary().getVertical() - 1))
	{
		WM.moveObject(this, new_pos);
	}
}

// Decrease rate restriction counters
void Hero::step() {
	// Move countdown
	move_countdown--;
	if (move_countdown < 0)
		move_countdown = 0;

	// Fire countdown
	fire_countdown--;
	if (fire_countdown < 0)
		fire_countdown = 0;
}

void Hero::fire(df::Vector target) {
	if (fire_countdown > 0)
		return;
	fire_countdown = fire_slowdown;

	// Fire Bullet towards target
	// Compute normalized vector to position, then scale by speed (1)
	df::Vector v = target - getPosition();
	v.normalize();
	v.scale(1);
	Bullet* p = new Bullet(getPosition());
	p->setVelocity(v);

	// Play "fire" sound
	df::Sound* p_sound = RM.getSound("fire");
	if (p_sound)
		p_sound->play();
}

void Hero::nuke() {
	if (!nuke_count)
		return;
	nuke_count--;

	// Create a nuke event and send to interested Objects
	EventNuke nuke;
	WM.onEvent(&nuke);

	// Send "view" event with nukes to interested ViewObjects
	df::EventView ev("Nukes",  -1, true);
	WM.onEvent(&ev);

	// Play "nuke" sound
	df::Sound* p_sound = RM.getSound("nuke");
	if (p_sound)
		p_sound->play();
}