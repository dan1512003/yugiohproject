#pragma once



#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include "uibase.h"
using namespace godot;

class Card;
class UISelect : public UIBase {
    GDCLASS(UISelect, CanvasLayer);

private:
    Control* listcard = nullptr;
    Area2D* area = nullptr;
    
protected:
    static void _bind_methods();

public:
    UISelect();
    ~UISelect();

    void set_listcard(Control* p_listcard);
    Control* get_listcard() const;

    void set_area(Area2D* p_area);
    Area2D* get_area() const;

    void _ready();

    void _on_area_input_event(
        Node* viewport,
        Ref<InputEvent> event,
        int32_t shape_idx,
        Area2D* clicked_area
    );
};