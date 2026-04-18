#include "uiselectposition.h"

UISelectPosition::UISelectPosition() {}
UISelectPosition::~UISelectPosition() {}


// =====================
// BIND METHODS
// =====================
void UISelectPosition::_bind_methods() {

    ClassDB::bind_method(
        D_METHOD("set_areaatk", "area"),
        &UISelectPosition::set_areaatk
    );
    ClassDB::bind_method(
        D_METHOD("get_areaatk"),
        &UISelectPosition::get_areaatk
    );

    ClassDB::bind_method(
        D_METHOD("set_areadef", "area"),
        &UISelectPosition::set_areadef
    );
    ClassDB::bind_method(
        D_METHOD("get_areadef"),
        &UISelectPosition::get_areadef
    );

    ClassDB::bind_method(
        D_METHOD("_on_area_input_event",
                 "viewport",
                 "event",
                 "shape_idx",
                 "clicked_area"),
        &UISelectPosition::_on_area_input_event
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "areaatk", PROPERTY_HINT_NODE_TYPE, "Area2D"),
        "set_areaatk",
        "get_areaatk"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "areadef", PROPERTY_HINT_NODE_TYPE, "Area2D"),
        "set_areadef",
        "get_areadef"
    );
}


// =====================
// SET GET
// =====================
void UISelectPosition::set_areaatk(Area2D* p_area) {
    areaatk = p_area;
}

Area2D* UISelectPosition::get_areaatk() const {
    return areaatk;
}

void UISelectPosition::set_areadef(Area2D* p_area) {
    areadef = p_area;
}

Area2D* UISelectPosition::get_areadef() const {
    return areadef;
}


void UISelectPosition::set_selection(SelectPositionType type)
    {
        current_selection = type;
    }

SelectPositionType UISelectPosition::get_selection() const
    {
        return current_selection;
    }

// =====================
// READY
// =====================
void UISelectPosition::_ready() {

    if (areaatk) {
        areaatk->connect(
            "input_event",
            Callable(this, "_on_area_input_event").bind(areaatk)
        );
    }

    if (areadef) {
        areadef->connect(
            "input_event",
            Callable(this, "_on_area_input_event").bind(areadef)
        );
    }
}


// =====================
// INPUT EVENT
// =====================
void UISelectPosition::_on_area_input_event(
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

if (clicked_area == areaatk) {
    UtilityFunctions::print("ATK SELECTED");

    set_selection(SelectPositionType::ATTACK);
    trigger_select();
}

if (clicked_area == areadef) {
    UtilityFunctions::print("DEF SELECTED");

    set_selection(SelectPositionType::DEFENSE);
    trigger_select();
}
}