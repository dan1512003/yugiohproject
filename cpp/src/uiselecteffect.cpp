#include "uiselecteffect.h"

void UISelectEffect::_bind_methods() {
     ClassDB::bind_method(D_METHOD("set_list_effect", "list_effect"), &UISelectEffect::set_list_effect);
    ClassDB::bind_method(D_METHOD("get_list_effect"), &UISelectEffect::get_list_effect);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "list_effect", PROPERTY_HINT_NODE_TYPE, "Control"),
        "set_list_effect",
        "get_list_effect"
    );

}

UISelectEffect::UISelectEffect() {
}

UISelectEffect::~UISelectEffect() {
}

void UISelectEffect::_ready() {
}

void UISelectEffect::set_list_effect(Control* p_list_effect) {
    list_effect = p_list_effect;
}

Control* UISelectEffect::get_list_effect() const {
    return list_effect;
}

// void UISelectEffect::_on_area_input_event(
//     Node* viewport,
//     Ref<InputEvent> event,
//     int32_t shape_idx,
//     Area2D* clicked_area
// ) {
//     Ref<InputEventMouseButton> mb = event;
//     if (mb.is_valid() && mb->is_pressed()) {
//         UtilityFunctions::print("UISelectEffect clicked");
//     }
// }