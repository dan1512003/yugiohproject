#pragma once
#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include "field.h"
#include "zone.h"
#include "turnphasecontroller.h"
#include "card.h"
#include <godot_cpp/classes/input_event_mouse_button.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <unordered_set>
#include <unordered_map>
#include "cardinfo.h"
#include "enums.h"
using namespace godot ;
  // TURN PHASE (Duel level)

class GameLogic;
class Player;
class GameController : public Node {
	GDCLASS(GameController, Node)

private:
double phase_timer = 0.0;
bool phase_initialized = false;
    Area3D* areabp = nullptr;
    Area3D* aream2 = nullptr;
    Area3D* areaep = nullptr;
     GameLogic* game_logic = nullptr;
     CardInfo* cardinfor= nullptr;
     Player* player =nullptr;
     Player*  enemy =nullptr;
     Node3D* dice = nullptr;
     Node3D* coin = nullptr;
    void _on_area_input_event(
        Node* camera,
    Ref<InputEvent> event,
    Vector3 position,
    Vector3 normal,
    int32_t shape_idx,
    Area3D* clicked_area
    );
    bool selecting = false;
    TypedArray<Zone> extra_zones;
    TurnPhase state = TurnPhase::PLAYERPHASE;
    Phase phase = Phase::DRAW;
    Node3D* action= nullptr;
    Ref<PackedScene> action_prefab;
    std::vector<Card*> all_cards;
    // std::unordered_set<StringName> used_effect_this_turn;
    // std::unordered_set<int> activce_this_turn;
     std::unordered_set<Card*> changed_position_this_turn;
     std::vector<Card*> activated_cards;
     std::unordered_map<Card*, Effect*> active_effects;
     std::vector<Card*> set_cards_this_turn;
     std::vector<std::pair<Card*, Effect*>> used_effects;
     std::unordered_set<Card*> attacked_this_turn;
      std::unordered_map<Card*, std::vector<Card*>> attacked_targets_map;
protected:
	static void _bind_methods();

public:
	GameController();
	~GameController();
    //  bool is_effect_used_this_turn(const StringName& key) const ;
    //  bool is_card_activated_this_turn(int card_id) const ;
     
      bool is_card_changed_position_this_turn(Card* card) const;
      bool is_card_attacked_this_turn(Card* card) const;
      std::unordered_set<Card*>& get_attacked_this_turn();
      std::unordered_set<Card*>& get_changed_position_this_turn() ;
       std::unordered_map<Card*, std::vector<Card*>>& get_attacked_targets_map() ;
	void _ready();                 
	void _process(double delta) override;

	//Extra zone
	void set_extra_zones(const TypedArray<Zone>& zones);
    TypedArray<Zone> get_extra_zones() const;


    //phase
    void set_areabp(Area3D* a);
    Area3D* get_areabp() const;
    void set_areaep(Area3D* a);
    Area3D* get_areaep()const;
    void set_aream2(Area3D* a);
    Area3D* get_aream2()const;
    void set_action_prefab(const Ref<PackedScene>& prefab);
Ref<PackedScene> get_action_prefab() const;
    void change_turn();
    void on_phase_changed(int new_phase);
    void start_turn();
 //gamelogic
   void set_game_logic(GameLogic* logic);
    GameLogic* get_game_logic() const;

    //cardinfo

    void set_cardinfo(CardInfo* info);
    CardInfo* get_cardinfo() const;

    //action
void set_action(Node3D* a);
Node3D* get_action() const;
    // turn state
void set_state(TurnPhase new_state);
TurnPhase get_state() const;

// phase
void set_phase(Phase new_phase);
Phase get_phase() const;

// selecting
void set_selecting(bool value);
bool is_selecting() const;

// player deck owner
void set_player_deck_owner(Player* player);
Player* get_player_deck_owner() const;

// enemy field owner
void set_enemy_field_owner(Player* player);
Player* get_enemy_field_owner() const;

//  dice 
void set_dice(Node3D* p_dice);
Node3D* get_dice() const;
//coin
void set_coin(Node3D* p_coin);
Node3D* get_coin() const;
void set_all_cards(const std::vector<Card*>& cards);

//--------------------------------
// GET ALL CARDS
//--------------------------------
std::vector<Card*>& get_all_cards();

//--------------------------------
// ADD (optional tiện dùng)
//--------------------------------
void add_cards(const std::vector<Card*>& cards);
};

