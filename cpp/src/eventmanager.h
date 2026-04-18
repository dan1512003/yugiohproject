#pragma once
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <vector>
#include <unordered_map>
#include <functional>
#include "gameevent.h"
#include "structs.h"
using namespace godot;


class GameController;
class GameLogic;
class Card;
class Effect;
class Player;
class UIConfirm;




enum class ChainStartType{
    START_FROM_EVENT,
    START_FROM_ACTIVATE
};



//--------------------------------
// EVENT MANAGER
//--------------------------------
class EventManager : public Node {
    GDCLASS(EventManager, Node);

private:
  std::unordered_map<Card*, Effect* > listeners;
 //--------------------------------
    // CARD → EFFECT LIST
    //--------------------------------

    //--------------------------------
    // CHAIN
    //--------------------------------
 ChainContext* chaincontex;
 static EventManager* singleton;
 Ref<PackedScene> node_chain;
 Player* priority=nullptr;
protected:
    static void _bind_methods();

public:


  

    // std::vector<GameEvent*>   current_events ;
    // std::vector<GameEvent*> next_events;     
    std::vector<GameEvent*> trigger_events; 
    std::vector<ChainEntry> optional_turn_player;
    std::vector<ChainEntry> optional_opponent;
    std::vector<ChainEntry> all_responses;
    std::vector<Card*> activated_cards_chain;
     std::unordered_map<Card*, Effect*> active_effects_chain;
    EventManager();
    ~EventManager();
    ChainContext* get_chaincontext();
    static EventManager* get_singleton();
    //--------------------------------
    // ADD / REMOVE
    //--------------------------------
    void add_listener(Card* card, Effect* effect);
    void remove_listener(Card* card, Effect* effect);
    std::vector<std::function<void()>> pending_listener;
    //--------------------------------
    // EVENT
    //--------------------------------
    void dispatch_trigger(
        std::vector<GameEvent*> event_queue,
        GameController* gamecontroller,
        GameLogic* gamelogic
    );
   void dispatch_update(
        
        std::vector<GameEvent*> event_queue,
        GameController* gamecontroller,
        GameLogic* gamelogic

   );
   void dispatch_responses(
    ChainStartType type,
      std::vector<GameEvent*> event_queue,
        GameController* gamecontroller,
        GameLogic* gamelogic

   );
   void filter_optional_triggers(
    std::vector<ChainEntry>& source,
    GameController* controller
);
   void process_optional(
     ChainStartType type,
          const std::vector<GameEvent*> event_queue,
    GameLogic* logic,
    GameController* controller
);
void handle_one_side(
    std::vector<ChainEntry>& triggers,
    UIConfirm* ui,
    GameController* controller,
    std::function<void()> on_no // 👈 callback khi bấm NO
);
    std::vector<ChainEntry> collect_triggers(
    const std::vector<GameEvent*> event_queue,
    GameController* controller,
    GameLogic* logic);
void build_chain_triggers(

    std::vector<ChainEntry> trigger,
    GameController* controller,
    GameLogic* logic);
 void collect_responses(
    const std::vector<GameEvent*> event_queue,
    GameController* controller,
    GameLogic* logic);
void build_chain_responses(
        ChainStartType type,
          const std::vector<GameEvent*> event_queue,
    std::vector<ChainEntry> trigger,
    GameController* controller,
    GameLogic* logic);
void resolve_chain(
        GameController* controller,
        GameLogic* logic);
void register_continuous_static(
    std::vector<GameEvent*> event_queue,
    GameController* gamecontroller,
    GameLogic* gamelogic);
 void  apply_continuous_action(
 std::vector<GameEvent*> event_queue,
    GameController* gamecontroller,
    GameLogic* gamelogic

     );

 void _ready();
 void register_card_effects_track();
 void set_node_chain(const Ref<PackedScene>& p_scene);
Ref<PackedScene> get_node_chain() const;
};