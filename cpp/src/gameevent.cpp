#include "gameevent.h"

//--------------------------------
// CONSTRUCTOR / DESTRUCTOR
//--------------------------------
GameEvent::GameEvent() = default;
GameEvent::~GameEvent() = default;

//--------------------------------
// ADD EVENT
//--------------------------------
void GameEvent::add_event(const EventData& data) {
    events.push_back(data);
}

//--------------------------------
// GET ALL EVENTS
//--------------------------------
const std::vector<EventData>& GameEvent::get_events() const {
    return events;
}

//--------------------------------
// CLEAR
//--------------------------------
void GameEvent::clear() {
    events.clear();
}

//--------------------------------
// CHECK EMPTY
//--------------------------------
bool GameEvent::is_empty() const {
    return events.empty();
}