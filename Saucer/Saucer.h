#pragma once

#include "Object.h"
#include "EventCollision.h"

class Saucer : public df::Object {
	private:
		void out();
		void moveToStart();
		void hit(const df::EventCollision* p_collision_event);

	public:
		Saucer();
		~Saucer();
		int eventHandler(const df::Event* p_e) override;		
};