#pragma once

#include <functional>

#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include <godot_cpp/core/class_db.hpp>
#include "enums.h"

#include "uibase.h"

using namespace godot;

class UISelectPosition : public UIBase {
    GDCLASS(UISelectPosition, CanvasLayer);

private:
    Area2D* areaatk = nullptr;
    Area2D* areadef = nullptr;
     SelectPositionType current_selection = SelectPositionType::NONE;
  

protected:
    static void _bind_methods();

public:
    UISelectPosition();
    ~UISelectPosition();

    // ===== SET GET =====
    void set_areaatk(Area2D* p_area);
    Area2D* get_areaatk() const;

    void set_areadef(Area2D* p_area);
    Area2D* get_areadef() const;


void set_selection(SelectPositionType type);

SelectPositionType get_selection() const ;
    // ===== GODOT =====
    void _ready();

    void _on_area_input_event(
        Node* viewport,
        Ref<InputEvent> event,
        int32_t shape_idx,
        Area2D* clicked_area
    );
};