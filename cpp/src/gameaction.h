

#pragma once
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <vector>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/box_shape3d.hpp>
#include <unordered_map>
#include <functional>
#include <map>          
#include "enums.h"
#include "structs.h"
using namespace godot;
class GameController;
class ActionNode;
class GameEvent;
class CardSelect;
class UISelect;
class Card;
class Zone;
class ActionSystem : public Node {
    GDCLASS(ActionSystem, Node);



private:
  
    static ActionSystem* singleton;
    Ref<PackedScene> effect_select;
   
protected:
    static void _bind_methods();

public:
    ActionSystem();
    ~ActionSystem();

    static ActionSystem* get_singleton();
// SET
void set_effect_select(const Ref<PackedScene>& p_scene);

// GET
Ref<PackedScene> get_effect_select() const;
  
void execute(GameController* gamecontroller, Node3D* node, Vector3 click_pos);
   
//các logic
std::vector<ChainEntry>& get_current_trigger_vector();
std::vector<ChainEntry> collect_entries(Card* card);
void  execute_entry_trigger(
    const ChainEntry& entry,
    GameController* gamecontroller
);
void  execute_entry_response(
    const ChainEntry& entry,
    GameController* gamecontroller
);
void show_effect_select_ui(
    const std::vector<ChainEntry>& entries,
    GameController* gamecontroller
);
void handle_active_trigger(Card* card, GameController* gamecontroller);
void handle_active_resolve(Card* card, GameController* gamecontroller);

std::vector<Card*> collect_cards_from_chain(
    const std::vector<ChainEntry>& vec,
    Zone* zone
);

void open_card_select_ui(
    UISelect* ui,
    const std::vector<Card*>& cards,
    Ref<PackedScene> prefab,
    GameController* gamecontroller,
    GameLogic* gamelogic,
    std::function<void(CardSelect*)> on_card_selected
);
};

