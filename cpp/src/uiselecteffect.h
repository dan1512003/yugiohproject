#pragma once

#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/core/class_db.hpp>

#include "uibase.h"

using namespace godot;

class UISelectEffect : public UIBase {
    GDCLASS(UISelectEffect, CanvasLayer);

private:
    Control* list_effect = nullptr;

protected:
    static void _bind_methods();

public:
    UISelectEffect();
    ~UISelectEffect();

    void set_list_effect(Control* p_list_effect);
    Control* get_list_effect() const;

    void _ready();

    // void _on_area_input_event(
    //     Node* viewport,
    //     Ref<InputEvent> event,
    //     int32_t shape_idx,
    //     Area2D* clicked_area
    // );
};