#pragma once
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include "enums.h"
using namespace godot;
 
class TurnPhaseController: public Node {
   GDCLASS(TurnPhaseController, Node)
private:
 static TurnPhaseController *singleton;
protected:
    static void _bind_methods();

public:
    TurnPhaseController();
    ~TurnPhaseController();
    static TurnPhaseController *get_singleton() { return singleton; }
    //emit signgal
    void draw_phase();
    void standby_phase();
    void main1_phase();
    void battle_phase();
    void main2_phase();
    void end_phase();

    
 
    void _ready(); 

};