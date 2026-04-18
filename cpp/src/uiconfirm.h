#pragma once



#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include "uibase.h"
using namespace godot;

class Card;
class UIConfirm : public UIBase {
    GDCLASS(UIConfirm , CanvasLayer);

private:

    Area2D* area_true = nullptr;
    Area2D* area_false = nullptr;
    bool value_confirm = false;
protected:
    static void _bind_methods();

public:
    UIConfirm ();
    ~UIConfirm ();



    void set_area_true(Area2D* p_area);
    Area2D* get_area_true() const;

       void set_area_false(Area2D* p_area);
    Area2D* get_area_false() const;

    void set_value_confirm(bool value);
    bool  get_value_confirm() const;
    void _ready();

    void _on_area_input_event(
        Node* viewport,
        Ref<InputEvent> event,
        int32_t shape_idx,
        Area2D* clicked_area
    );
};