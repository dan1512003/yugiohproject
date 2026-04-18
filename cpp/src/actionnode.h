#pragma once
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/area3d.hpp>
#include <functional>
#include "card.h"

using namespace godot;
class GameController;
enum ActionType {
    SET = 0,
    TOATK,
    TODEF,
    ATK,
    SUMMONNORMAL,
    SUMMONSPECIAL,
    ACTIVE,
    FLIP,
    VIEW
};

class ActionNode : public Node3D {
    GDCLASS(ActionNode, Node3D);

private:
    ActionType action_type = ActionType::SET;
    Area3D* area = nullptr;

    std::function<void()> select_callback;

protected:
    static void _bind_methods();

public:
  

    void set_area(Area3D* a);
    Area3D* get_area() const;
    void set_action_type(int type);
    int get_action_type() const;
    // callback
    void set_select_callback(std::function<void()> cb);
    void trigger_select();

    void _ready();

    void _on_area_input_event(
        Node* camera,
        Ref<InputEvent> event,
        Vector3 position,
        Vector3 normal,
        int32_t shape_idx,
        Area3D* clicked_area
    );
};