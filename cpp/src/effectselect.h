#pragma once
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/core/class_db.hpp>

#include <functional>

using namespace godot;

class Card;
class Effect;
class EffectSelect : public Node2D {
    GDCLASS(EffectSelect, Node2D);

private:
    Label* name_effect = nullptr;
    Area2D* area = nullptr;

    Card* card = nullptr;
    Effect* effect =nullptr;
    std::function<void(EffectSelect*)> select_callback;

protected:
    static void _bind_methods();

public:
    EffectSelect();
    ~EffectSelect();

    // label
    void set_label(Label* p_label);
    Label* get_label() const;

    // area
    void set_area(Area2D* p_area);
    Area2D* get_area() const;

    // callback
    void set_select_callback(std::function<void(EffectSelect*)> cb);
    void trigger_select();

    void _ready();

    // card
    void set_card(Card* p_card);
    Card* get_card() const;

    //efffect
     void set_effect(Effect* p_effect);
    Effect* get_effect() const;
    // void _on_area_mouse_entered();
    // void _on_area_mouse_exited();

    void _on_area_input_event(
        Node* viewport,
        Ref<InputEvent> event,
        int32_t shape_idx,
        Area2D* clicked_area
    );
};