#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/tween.hpp>
#include <godot_cpp/classes/method_tweener.hpp>
#include <godot_cpp/classes/property_tweener.hpp>
#include <godot_cpp/classes/callback_tweener.hpp>
#include <godot_cpp/classes/interval_tweener.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/property_tweener.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/box_shape3d.hpp>
#include "enums.h"
#include <random>
using namespace godot;
class GameController;
class Card;
class CardData;
class Zone;
class Field ;
class CardInfo;
class Player;
class DeckEntry;
class UIController;
// enum class SelectType
// {
//     NONE,
//     CARD,
//     ZONE
// };
class GameLogic : public Node {
    GDCLASS(GameLogic, Node);

private:
// SelectType select_type = SelectType::NONE;

// bool selecting = false;

// int select_min = 1;
// int select_max = 1;


    // GameEvent* gameevent= nullptr;
    GameController* controller = nullptr;
    Ref<PackedScene> card_prefab;
    UIController* ui_controller = nullptr;
protected:
    static void _bind_methods();

public:
    GameLogic();
    ~GameLogic();
// void select_cards(int min, int max,SelectType select_type);
    // SET / GET controller
    void set_controller(GameController* gc);
    GameController* get_controller() const;

    // Logic
    int calculate_damage(int attacker_id, int target_id);
    void play_animation(const String& anim_name, int entity_id);
   

    //UiController
    // UIController
void set_ui_controller(UIController* ui);
UIController* get_ui_controller() const;
    void set_card_prefab(const Ref<PackedScene>& scene);

    Ref<PackedScene> get_card_prefab() const ;

std::vector<Card*> create_cards_from_deck(
    const TypedArray<DeckEntry>& deck_entries, 
    CardInfo* cardinfo,
    Player* owner_player);

//    void set_gameevent(GameEvent* p_event);
//    GameEvent* get_gameevent() const;
    void shuffle_cards(std::vector<Card*>& cards);
void load_cards_to_extra_deck(Zone* extra_zone, std::vector<Card*>& cards);
    void load_cards_to_deck(Zone* deck_zone, std::vector<Card*>& cards) ;
void arrange_hand_cards(Zone* hand_zone, float max_width);
    void draw_starting_hand(Field* field, int count) ;

void roll_dice(  Node3D* dice,
    float duration,
    Player* turn_player) ;

    void roll_coin(
    Node3D* dice,
    float duration,
    Player* turn_player
);

void _on_coin_finished(Node3D* coin, Vector3 target_rot, int result);
// void _on_coin_spin(Quaternion q, Node3D* coin) ;
// void _on_coin_snap(Quaternion q, Node3D* coin) ;

    void _on_dice_finished(Node3D* dice, Vector3 target_rot, int result);
    void _on_tween_quaternion(Quaternion q,Node3D* dice);
    //--------------------------------
    // SUMMON HELPERS (NEW)
    //--------------------------------
     void move_card_to_zone(Card* card, Zone* target_zone);

    void send_card_to_grave(Card* card, Zone* grave);

    void send_cards_to_grave(const std::vector<Card*>& cards, Zone* grave);

    void play_xyz_summon_animation(Zone* zone, Card* card, SelectPositionType pos_type);
    void play_summon_animation(Card* card, Zone* zone);
   void play_set_animation(Card* card, Zone* zone);
   void play_set_spell_trap_animation(Card* card, Zone* zone);
    float get_zone_width(Zone* zone);
  
     void reset_card_selection(const Array& zones, Field* field);
    void reset_zone_selection(const Array& zones, Field* field);

void tween_rotation_smart(Card* card, const Vector3& target, float duration);
     
    /// Chuyển bài sang DEFENSE và xoay (180,90,0)
    void toDef(Card* card);

    /// Chuyển bài sang ATTACK và xoay (180,0,0)
    void toAtk(Card* card);

    /// Lật bài FACE_UP, nếu Monster thì xoay 180,0,0
    void flipCard(Card* card);

    /// Xử lý summon card (level/tribute/zone)
    void set(Card* card);
    void setspelltrap(Card* card);
    void attack(Card* card);
    bool can_special_summon(Card* c);
};