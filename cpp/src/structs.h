#ifndef STRUCTS_H
#define STRUCTS_H
#include "enums.h"
#include <godot_cpp/variant/packed_string_array.hpp>
#include <functional>
#include <vector>
#include <algorithm>
#include "carddata.h"
using namespace godot;
class Card;
class GameEvent;
class Effect;
class GameLogic;
class GameController;
struct CardStats {
  //Cần set lại khi set carddatabase
   
    Ref<CardData> card_data ;
    PackedStringArray archetypes;

//if là monters
     int atk = 0;
    int def = 0;
    int level = 0;
    MonsterRace race =MonsterRace::NONE;
    Attribute  attribute =Attribute::NONE;
   //ko cần set khi set carddatabase
   std::function<int(Card*)> number_tribute = [](Card*) {
        return 1;
    };
    int  can_tribute=true;
    bool canot_negate_activate_card =false;
    bool canot_neagate_activate_effect =false;
    bool can_activate_card= true;
    bool can_activate_effect= true;
    bool is_negated = false;
    bool is_attack = true;
    bool special = true;
    bool normal = true;
    bool immune_to_battle = false;
    bool immune_to_effect = false;
    bool cannot_be_targeted = false;
    bool unaffected_by_effects = false;
    bool cannot_be_targeted_by_effects = false;
    bool cannot_be_attack_target = false; 
    bool can_attack=true;
    bool can_direct_attack =true;
    CardPosition position = CardPosition::NONE;
    CardFace face_state = CardFace::NONE;
};



struct ChainLink
{
    std::vector<GameEvent*> events;
    Effect* effect = nullptr;
    Card* owner = nullptr;
    bool can_activation = true;
    
    std::function<void(
        const std::vector<GameEvent*>&,
        Card*,
        GameController*,
        GameLogic*
    )> operation;
};
struct ChainEntry
{
    Card* card;
    Effect* effect;
    std::vector<GameEvent*> event ;
    // GameEvent* event;
    bool valid = true;
};
struct ChainContext
{
    // Event hiện tại
    std::vector<GameEvent *> event_queue;

    // Chain hiện tại
    std::vector<ChainLink> chain;

    //  Trạng thái
    bool is_resolving = false;
    bool is_trigger= false;
    int pass = 0 ;
    bool is_response_window = false;
    bool is_trigger_optional_turn_player = false;
    int count=0;
};
#endif