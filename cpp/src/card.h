
#pragma once
#include <functional>
#include <vector>
#include <algorithm>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include "carddata.h"
#include "cardinfo.h"
#include "enums.h"
#include "gameevent.h"
#include "structs.h"
using namespace godot;



class EffectInstance;
class GameController;
class Zone; 
// class GameEvent;
class Player;


template<typename T>
struct StatLayered {
    T base{};
    T modified{};
    T current{};
};


class Card : public Node3D {
    GDCLASS(Card, Node3D)
private:

Ref<CardData> card_data_base;

 MeshInstance3D* imgselect = nullptr;
 MeshInstance3D* img = nullptr;
 MeshInstance3D* img_back_card=nullptr;
 Area3D* area = nullptr;
//  Area3D* areasummon=nullptr;
 CardInfo* cardinfor= nullptr;
//  ZoneType card_location = ZoneType::DECK;
 std::vector<Card*> materials;
 GameController* gamecontroller = nullptr;
 bool selected = false;
std::function<void(Card*,Vector3)> select_callback;
Color original_select_color = Color(1,1,1,1);
bool select_color_initialized = false;
Zone* zone= nullptr;
// GameEvent* event =nullptr;
bool material_instance_created = false;
Player* player =nullptr;
 Player* controller =nullptr;
// bool changed_position_this_turn = false;
bool has_attacked = false;
bool is_set = false;

StatLayered<CardStats> stats;




protected:
    static void _bind_methods();
public:
//  std::vector<EffectInstance*> effect_list;
   Card();
   ~Card();

void set_selected(bool value);
bool is_selected() const;
void set_select_callback(std::function<void(Card*,Vector3)> cb);
void trigger_select(Vector3 position);
 void set_card_data_base(const Ref<CardData>& p_data) ;

    Ref<CardData> get_card_data_base() const ;
// void set_card_data(const Ref<CardData>& data);
// Ref<CardData> get_card_data() const;
void set_img(MeshInstance3D* p_img);
MeshInstance3D* get_img() ;
void set_img_back_card(MeshInstance3D* p_img);
MeshInstance3D* get_img_back_card() const;
// void set_event(GameEvent* p_event);
// GameEvent* get_event() const;

// change position limit
// void set_changed_position_this_turn(bool v);
// bool get_changed_position_this_turn() const;
void set_area(Area3D* p_area);
Area3D* get_area() const;
     //cardinfo
void set_cardinfo(CardInfo* info);
CardInfo* get_cardinfo() const;


 void _ready();                 
	
    // void _on_area_input_event(
    // Node* camera,
    // Ref<InputEvent> event,
    // Vector3 position,
    // Vector3 normal,
    // int32_t shape_idx,
    // Area3D* clicked_area) ;

//     void set_card_location(int location);
// int get_card_location() const;

// ZoneType get_card_location_enum() const;
// void set_card_location_enum(ZoneType location);

// void set_areasummon(Area3D* p_area);
// Area3D* get_areasummon() const;
    void _on_area_mouse_entered(Area3D* sender);
void _on_area_mouse_exited(Area3D* sender);
void _on_area_input_event(
    Node* camera,
    Ref<InputEvent> event,
    Vector3 position,
    Vector3 normal,
    int32_t shape_idx,
    Area3D* clicked_area);
void set_game_controller(GameController* controller);
GameController* get_game_controller() const;

void set_imgselect(MeshInstance3D* p_imgselect);
MeshInstance3D* get_imgselect() const;
void set_zone(Zone* p_zone);
Zone* get_zone() const;
void set_player(Player* p_player);
Player* get_player() const;
// Setter
void set_controller(Player* p_controller);

// Getter
Player* get_controller() const ;
//vector card
//--------------------------------
    bool add_material(Card* card);
    void remove_material(Card* card);

    const std::vector<Card*>& get_materials() const;

    Card* get_material(int index);
    int get_material_count() const;
// // position
// void set_card_position(int p);
// int get_card_position() const;
// void set_card_position_enum(CardPosition p);
// CardPosition get_card_position_enum() const;

// // face
// void set_face(int f);
// int get_face() const;
// void set_face_enum(CardFace f);
// CardFace get_face_enum() const;

// attack state
void set_has_attacked(bool v);
bool get_has_attacked() const;

// set
void set_is_set(bool v);
bool get_is_set() const;

 void set_stast_base();

 void reset_stats_modified();
void  apply_current_from_modified();

// ===== FULL STATS =====
StatLayered<CardStats>& get_stats();
const StatLayered<CardStats>& get_stats() const;
};

