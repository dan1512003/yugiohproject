#pragma once
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <functional>
using namespace godot;
class Card;
class CardInfo;
class CardData;

class CardSelect : public Node2D {
    GDCLASS(CardSelect, Node2D);

private:
    Sprite2D* sprite = nullptr;
    Ref<CardData> card_data;
    CardInfo* cardinfor = nullptr;
    Card* card = nullptr;
    // SET TEXT LÀ ZONE NÀO
    Label* label = nullptr;
    String id;
    String index;
    String zone;

    
    Area2D* area = nullptr;
       // ===== CALLBACK =====
   std::function<void(CardSelect*)> select_callback;
protected:
    static void _bind_methods();

public:
    CardSelect();
    ~CardSelect();

    // sprite
    void set_sprite(Sprite2D* p_sprite);
    Sprite2D* get_sprite() const;

   // card_data
void set_card_data(const Ref<CardData>& p_card_data);
Ref<CardData> get_card_data() const;

    // cardinfo
    void set_cardinfo(CardInfo* p_cardinfo);
    CardInfo* get_cardinfo() const;

    // id
    void set_id(const String& p_id);
    String get_id() const;

    // index
    void set_index(const String& p_index);
    String get_index() const;

    // zone
    void set_zone(const String& p_zone);
    String get_zone() const;

    // label
    void set_label(Label* p_label);
    Label* get_label() const;

    // area
    void set_area(Area2D* p_area);
    Area2D* get_area() const;
void set_select_callback(std::function<void(CardSelect*)> cb);
void trigger_select();
    void _ready();
// card
void set_card(Card* p_card);
Card* get_card() const;
void _on_area_mouse_entered();
void _on_area_mouse_exited();
    void _on_area_input_event(
        Node* viewport,
        Ref<InputEvent> event,
        int32_t shape_idx,
        Area2D* clicked_area
    );

};