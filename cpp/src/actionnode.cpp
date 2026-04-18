#include "actionnode.h"
#include "gamecontroller.h"
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void ActionNode::_bind_methods() {
ClassDB::bind_method(
    D_METHOD(
        "_on_area_input_event",
        "camera",
        "event",
        "position",
        "normal",
        "shape_idx",
        "clicked_area"
    ),
    &ActionNode::_on_area_input_event
);
    ClassDB::bind_method(D_METHOD("set_action_type","type"), &ActionNode::set_action_type);
    ClassDB::bind_method(D_METHOD("get_action_type"), &ActionNode::get_action_type);

     ADD_PROPERTY(
        PropertyInfo(Variant::INT, "action_type"),
        "set_action_type",
        "get_action_type"
    );
    ClassDB::bind_method(D_METHOD("set_area","area"), &ActionNode::set_area);
    ClassDB::bind_method(D_METHOD("get_area"), &ActionNode::get_area);
       ADD_PROPERTY(
        PropertyInfo(
            Variant::OBJECT,
            "area",
            PROPERTY_HINT_NODE_TYPE,
            "Area3D"
        ),
        "set_area",
        "get_area"
    );
    ClassDB::bind_method(D_METHOD("trigger_select"), &ActionNode::trigger_select);
}

void ActionNode::set_area(Area3D* a){
    area = a;
}

Area3D* ActionNode::get_area() const{
    return area;
}
void ActionNode::trigger_select() {
     if (select_callback)
        select_callback();
}
void ActionNode::set_select_callback(std::function<void()> cb){
    select_callback = cb;
}
void ActionNode::_ready(){

    if(area){
        area->connect(
            "input_event",
            Callable(this,"_on_area_input_event").bind(area)
        );
    }
}
void ActionNode::set_action_type(int type){
    action_type = static_cast<ActionType>(type);
}

int ActionNode::get_action_type() const{
    return static_cast<int>(action_type);
}
void ActionNode::_on_area_input_event(
    Node* camera,
    Ref<InputEvent> event,
    Vector3 position,
    Vector3 normal,
    int32_t shape_idx,
    Area3D* clicked_area){
 UtilityFunctions::print("EVENT TRIGGERED");

    Ref<InputEventMouseButton> mouse = event;

    if (!mouse.is_valid()) {
        UtilityFunctions::print("NOT MOUSE EVENT");
        return;
    }

    if (!mouse->is_pressed()) {
        UtilityFunctions::print("MOUSE NOT PRESSED");
        return;
    }

  

    if (mouse->get_button_index() != MouseButton::MOUSE_BUTTON_LEFT) {
        UtilityFunctions::print("NOT LEFT CLICK");
        return;
    }

    UtilityFunctions::print("CLICK BUTTON LEFT");

     if (clicked_area == area) {
UtilityFunctions::print("CLICKED CARD AREA");
  trigger_select();

     }

    }