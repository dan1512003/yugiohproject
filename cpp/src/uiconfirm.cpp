#include "uiconfirm.h"

UIConfirm::UIConfirm() {}
UIConfirm::~UIConfirm() {}


// =====================
// BIND METHODS
// =====================
void UIConfirm::_bind_methods() {

    ClassDB::bind_method(
        D_METHOD("set_area_true", "area"),
        &UIConfirm::set_area_true
    );
    ClassDB::bind_method(
        D_METHOD("get_area_true"),
        &UIConfirm::get_area_true
    );

    ClassDB::bind_method(
        D_METHOD("set_area_false", "area"),
        &UIConfirm::set_area_false
    );
    ClassDB::bind_method(
        D_METHOD("get_area_false"),
        &UIConfirm::get_area_false
    );

    ClassDB::bind_method(
        D_METHOD("_on_area_input_event",
                 "viewport",
                 "event",
                 "shape_idx",
                 "clicked_area"),
        &UIConfirm::_on_area_input_event
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "area_true", PROPERTY_HINT_NODE_TYPE, "Area2D"),
        "set_area_true",
        "get_area_true"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "area_false", PROPERTY_HINT_NODE_TYPE, "Area2D"),
        "set_area_false",
        "get_area_false"
    );
}


// =====================
// SET GET
// =====================
void UIConfirm::set_area_true(Area2D* p_area) {
    area_true = p_area;
}

Area2D* UIConfirm::get_area_true() const {
    return area_true;
}

void UIConfirm::set_area_false(Area2D* p_area) {
    area_false = p_area;
}

Area2D* UIConfirm::get_area_false() const {
    return area_false;
}


void UIConfirm::set_value_confirm(bool value)
    {
        value_confirm = value;
    }
bool  UIConfirm::get_value_confirm() const
    {
        return value_confirm;
    }

// =====================
// READY
// =====================
void UIConfirm::_ready() {

    if (area_true) {
        area_true->connect(
            "input_event",
            Callable(this, "_on_area_input_event").bind(area_true)
        );
    }

    if (area_false) {
        area_false->connect(
            "input_event",
            Callable(this, "_on_area_input_event").bind(area_false)
        );
    }
}


// =====================
// INPUT EVENT
// =====================
void UIConfirm::_on_area_input_event(
    Node* viewport,
    Ref<InputEvent> event,
    int32_t shape_idx,
    Area2D* clicked_area
) {
  Ref<InputEventMouseButton> mouse = event;

if (!mouse.is_valid()) return;
if (!mouse->is_pressed()) return;
if (mouse->get_button_index() != MouseButton::MOUSE_BUTTON_LEFT) return;

UtilityFunctions::print("CLICK UI SELECT POSITION");

if (clicked_area == area_true) {
    UtilityFunctions::print("ATK SELECTED");

    set_value_confirm(true);
     trigger_select();
}

if (clicked_area == area_false) {
    UtilityFunctions::print("DEF SELECTED");

    set_value_confirm(false);
     trigger_select();
}
}