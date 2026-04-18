#include "uiselect.h"
#include "field.h"
#include "cardselect.h"
#include "card.h"
#include "uiselect.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/input_event_mouse_button.hpp>


using namespace godot;

UISelect::UISelect() {}
UISelect::~UISelect() {}

void UISelect::_bind_methods() {

    ClassDB::bind_method(D_METHOD("set_listcard", "listcard"), &UISelect::set_listcard);
    ClassDB::bind_method(D_METHOD("get_listcard"), &UISelect::get_listcard);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "listcard", PROPERTY_HINT_NODE_TYPE, "Control"),
        "set_listcard",
        "get_listcard"
    );

    ClassDB::bind_method(D_METHOD("set_area", "area"), &UISelect::set_area);
    ClassDB::bind_method(D_METHOD("get_area"), &UISelect::get_area);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "area", PROPERTY_HINT_NODE_TYPE, "Area2D"),
        "set_area",
        "get_area"
    );

    ClassDB::bind_method(
        D_METHOD("_on_area_input_event",
            "viewport",
            "event",
            "shape_idx",
            "clicked_area"),
        &UISelect::_on_area_input_event
    );
}

void UISelect::set_listcard(Control* p_listcard) {
    listcard = p_listcard;
}

Control* UISelect::get_listcard() const {
    return listcard;
}

void UISelect::set_area(Area2D* p_area) {
    area = p_area;
}

Area2D* UISelect::get_area() const {
    return area;
}

void UISelect::_ready() {
    if (area) {
        area->connect(
            "input_event",
            Callable(this, "_on_area_input_event").bind(area)
        );
    }
}

void UISelect::_on_area_input_event(
    Node* viewport,
    Ref<InputEvent> event,
    int32_t shape_idx,
    Area2D* clicked_area
) {
    Ref<InputEventMouseButton> mouse = event;

    if (!mouse.is_valid()) return;
    if (!mouse->is_pressed()) return;
    if (mouse->get_button_index() != MouseButton::MOUSE_BUTTON_LEFT) return;

    UtilityFunctions::print("CLICK UI AREA");

    if (clicked_area == area) {
        set_visible(false);

    }
}