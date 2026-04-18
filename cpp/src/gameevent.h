#pragma once
#include "eventdata.h"
#include <vector>

class GameEvent
{
private:
    std::vector<EventData> events;

public:
    GameEvent();
    ~GameEvent();

    //--------------------------------
    // ADD EVENT
    //--------------------------------
    void add_event(const EventData& data);

    //--------------------------------
    // GET ALL EVENTS
    //--------------------------------
    const std::vector<EventData>& get_events() const;

    //--------------------------------
    // CLEAR
    //--------------------------------
    void clear();

    //--------------------------------
    // CHECK EMPTY
    //--------------------------------
    bool is_empty() const;
};