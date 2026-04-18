#include "effectselect.h"
#include "card.h"
#include "effect.h"
void EffectSelect::_bind_methods() {
      //--------------------------------
    // INPUT EVENT
    //--------------------------------
    ClassDB::bind_method(
        D_METHOD("_on_area_input_event",
                 "viewport",
                 "event",
                 "shape_idx",
                 "clicked_area"),
        &EffectSelect::_on_area_input_event
    );

    //--------------------------------
    // SET / GET LABEL
    //--------------------------------
    ClassDB::bind_method(D_METHOD("set_label", "label"), &EffectSelect::set_label);
    ClassDB::bind_method(D_METHOD("get_label"), &EffectSelect::get_label);

       ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "label", PROPERTY_HINT_NODE_TYPE, "Label"),
        "set_label",
        "get_label"
    );
    //--------------------------------
    // SET / GET AREA
    //--------------------------------
    ClassDB::bind_method(D_METHOD("set_area", "area"), &EffectSelect::set_area);
    ClassDB::bind_method(D_METHOD("get_area"), &EffectSelect::get_area);
 ADD_PROPERTY(
       PropertyInfo(Variant::OBJECT, "area", PROPERTY_HINT_NODE_TYPE, "Area2D"),
        "set_area",
        "get_area"
    );
    //--------------------------------
    // SET / GET CARD
    //--------------------------------
    ClassDB::bind_method(D_METHOD("set_card", "card"), &EffectSelect::set_card);
    ClassDB::bind_method(D_METHOD("get_card"), &EffectSelect::get_card);
    


}

EffectSelect::EffectSelect() {
}

EffectSelect::~EffectSelect() {
}

//---------------------
// LABEL
//---------------------
void EffectSelect::set_label(Label* p_label) {
    name_effect = p_label;
}

Label* EffectSelect::get_label() const {
    return name_effect;
}

//---------------------
// AREA
//---------------------
void EffectSelect::set_area(Area2D* p_area) {
    area = p_area;
}

Area2D* EffectSelect::get_area() const {
    return area;
}

  void EffectSelect::set_effect(Effect* p_effect){
    effect= p_effect;
  }
    Effect* EffectSelect::get_effect() const{
    return effect;
    }
//---------------------
// CALLBACK
//---------------------
void EffectSelect::set_select_callback(std::function<void(EffectSelect*)> cb) {
    select_callback = cb;
}

void EffectSelect::trigger_select() {
    if (select_callback) {
        select_callback(this);
    }
}

//---------------------
// READY
//---------------------
void EffectSelect::_ready() {
       area->connect(
            "input_event",
            Callable(this, "_on_area_input_event").bind(area)
        );


}

//---------------------
// CARD
//---------------------
void EffectSelect::set_card(Card* p_card) {
    card = p_card;
}

Card* EffectSelect::get_card() const {
    return card;
}

//---------------------
// EVENTS
//---------------------
// void EffectSelect::_on_area_mouse_entered() {
//     UtilityFunctions::print("Hover effect");
// }

// void EffectSelect::_on_area_mouse_exited() {
//     UtilityFunctions::print("Exit hover");
// }

void EffectSelect::_on_area_input_event(
    Node* viewport,
    Ref<InputEvent> event,
    int32_t shape_idx,
    Area2D* clicked_area
) {
      UtilityFunctions::print("INPUT EVENT TRIGGERED");
  Ref<InputEventMouseButton> mouse = event;

    if (!mouse.is_valid()) return;
    if (!mouse->is_pressed()) return;
    if (mouse->get_button_index() != MouseButton::MOUSE_BUTTON_LEFT) return;

    UtilityFunctions::print("CLICK CARD SELECT ");

    if (clicked_area == area) {
        trigger_select();
    }
   
}