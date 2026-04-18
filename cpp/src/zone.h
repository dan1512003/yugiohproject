#pragma once
#include <vector>
#include <algorithm>
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <functional>
#include "enums.h"

using namespace godot;
class UISelect;
class Card;
class GameEvent;
class Player;
class GameController;
class Zone : public Node3D {
    GDCLASS(Zone, Node3D)

private:
    int max_size = -1;
    std::vector<Card*> cards;
     MeshInstance3D* img = nullptr;
    Area3D* area = nullptr;
    // Area3D* areview = nullptr;
    Ref<PackedScene> prefab;
    UISelect* uiselect = nullptr;
     bool selected = false;
     std::function<void(Zone*)> select_callback;
      Color original_color = Color(1,1,1,1);
       bool color_initialized = false;
      GameController* gamecontroller = nullptr;
    //   GameEvent* event =nullptr;
       ZoneType zone_type = ZoneType::NONE;
       Player* player =nullptr;
protected:
    static void _bind_methods();

public:
    Zone();
    ~Zone();
  	void _ready();  
    void set_selected(bool value);
bool is_selected() const;
void set_select_callback(std::function<void(Zone*)> cb);
void trigger_select();
void set_game_controller(GameController* controller);
GameController* get_game_controller() const;
    void set_max_size(int size);
    int get_max_size() const;
void set_img(MeshInstance3D* p_img);
MeshInstance3D* get_img() ;
    bool add_card(Card* card);
    void remove_card(Card* card);

    Card* get_card(int index);
    int get_card_count() const;
        void set_zone_type(int p_type);
    int get_zone_type() const;
void set_player(Player* p_player);
Player* get_player() const;
    ZoneType get_zone_type_enum() const;
    void set_zone_type_enum(ZoneType p_type);
    const std::vector<Card*>& get_cards() const;

    // area
    void set_area(Area3D* p_area);
    Area3D* get_area() const;

    // areview
    // void set_areview(Area3D* p_areview);
    // Area3D* get_areview() const;
   // prefab
    void set_prefab(const Ref<PackedScene>& p_prefab);
    Ref<PackedScene> get_prefab() const;
// game event
// void set_event(GameEvent* p_event);
// GameEvent* get_event() const;
    // uiselect
    void set_uiselect(UISelect* p_uiselect);
    UISelect* get_uiselect() const;
    void _on_area_input_event(
    Node* camera,
    Ref<InputEvent> event,
    Vector3 position,
    Vector3 normal,
    int32_t shape_idx,
    Area3D* clicked_area);

    void _on_area_mouse_entered(Area3D* sender);
void _on_area_mouse_exited(Area3D* sender);
};