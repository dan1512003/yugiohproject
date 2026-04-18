#include "gamecontroller.h"
#include "gamelogic.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include "player.h"
#include "deck.h"
using namespace godot;

void GameController::_bind_methods() {


   


// EXTRA ZONES (Array<Zone>)


ClassDB::bind_method(D_METHOD("set_extra_zones", "zones"),
                     &GameController::set_extra_zones);
ClassDB::bind_method(D_METHOD("get_extra_zones"),
                     &GameController::get_extra_zones);

ADD_PROPERTY(
    PropertyInfo(Variant::ARRAY,
                 "extra_zones",
                 PROPERTY_HINT_ARRAY_TYPE,
                 "Zone"),
    "set_extra_zones",
    "get_extra_zones"
);


//BINDMETHOD AREBP
  ClassDB::bind_method(
        D_METHOD("set_areabp", "areabp"),
        &GameController::set_areabp
    );

    ClassDB::bind_method(
        D_METHOD("get_areabp"),
        &GameController::get_areabp
    );

    ClassDB::bind_method(
        D_METHOD("_on_area_input_event",
                 "camera",
                 "event",
                 "position",
                 "normal",
                 "shape_idx"),
        &GameController::_on_area_input_event
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "areabp",
                     PROPERTY_HINT_NODE_TYPE, "Area3D"),
        "set_areabp",
        "get_areabp"
    );
//BINDMETHOD AREAEP
  ClassDB::bind_method(
        D_METHOD("set_areaep", "areaep"),
        &GameController::set_areaep
    );

    ClassDB::bind_method(
        D_METHOD("get_areaep"),
        &GameController::get_areaep
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "areaep",
                     PROPERTY_HINT_NODE_TYPE, "Area3D"),
        "set_areaep",
        "get_areaep"
    );
//BINDMEHOD AREAM2
  ClassDB::bind_method(
        D_METHOD("set_aream2", "aream2"),
        &GameController::set_aream2
    );

    ClassDB::bind_method(
        D_METHOD("get_aream2"),
        &GameController::get_aream2
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "aream2",
                     PROPERTY_HINT_NODE_TYPE, "Area3D"),
        "set_aream2",
        "get_aream2"
    );


    ClassDB::bind_method(
    D_METHOD("change_turn"),
    &GameController::change_turn
);

ClassDB::bind_method(
    D_METHOD("on_phase_changed", "new_phase"),
    &GameController::on_phase_changed
);

ClassDB::bind_method(
    D_METHOD("start_turn"),
    &GameController::start_turn
);


//Bind GameLogic

    ClassDB::bind_method(D_METHOD("set_game_logic", "logic"), &GameController::set_game_logic);
    ClassDB::bind_method(D_METHOD("get_game_logic"), &GameController::get_game_logic);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "game_logic", PROPERTY_HINT_NODE_TYPE, "GameLogic"),
        "set_game_logic",
        "get_game_logic"
    );


//Bind CardInfo
ClassDB::bind_method(D_METHOD("set_cardinfo","info"), &GameController::set_cardinfo);
ClassDB::bind_method(D_METHOD("get_cardinfo"), &GameController::get_cardinfo);

ADD_PROPERTY(
    PropertyInfo(
        Variant::OBJECT,
        "cardinfo",
        PROPERTY_HINT_NODE_TYPE,
        "CardInfo"
    ),
    "set_cardinfo",
    "get_cardinfo"
);

ClassDB::bind_method(
    D_METHOD("set_player_deck_owner", "player"),
    &GameController::set_player_deck_owner
);

ClassDB::bind_method(
    D_METHOD("get_player_deck_owner"),
    &GameController::get_player_deck_owner
);

ClassDB::bind_method(
    D_METHOD("set_enemy_field_owner", "enemy"),
    &GameController::set_enemy_field_owner
);

ClassDB::bind_method(
    D_METHOD("get_enemy_field_owner"),
    &GameController::get_enemy_field_owner
);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "player_deck_owner", PROPERTY_HINT_NODE_TYPE, "Player"),
    "set_player_deck_owner",
    "get_player_deck_owner"
);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "enemy_field_owner", PROPERTY_HINT_NODE_TYPE, "Player"),
    "set_enemy_field_owner",
    "get_enemy_field_owner"
);

ClassDB::bind_method(D_METHOD("set_action","action"), &GameController::set_action);
ClassDB::bind_method(D_METHOD("get_action"), &GameController::get_action);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "action", PROPERTY_HINT_NODE_TYPE, "Node3D"),
    "set_action",
    "get_action"
);

ClassDB::bind_method(D_METHOD("set_action_prefab","prefab"), &GameController::set_action_prefab);
ClassDB::bind_method(D_METHOD("get_action_prefab"), &GameController::get_action_prefab);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "action_prefab", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"),
    "set_action_prefab",
    "get_action_prefab"
);

ClassDB::bind_method(
    D_METHOD("set_dice", "dice"),
    &GameController::set_dice
);

ClassDB::bind_method(
    D_METHOD("get_dice"),
    &GameController::get_dice
);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "dice", PROPERTY_HINT_NODE_TYPE, "Node3D"),
    "set_dice",
    "get_dice"
);

//bind method coin

    ClassDB::bind_method(
        D_METHOD("set_coin", "coin"),
        &GameController::set_coin
    );

    ClassDB::bind_method(
        D_METHOD("get_coin"),
        &GameController::get_coin
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "coin", PROPERTY_HINT_NODE_TYPE, "Node3D"),
        "set_coin",
        "get_coin"
    );
}



// bool GameController::is_effect_used_this_turn(const StringName& key) const {
//     return used_effect_this_turn.count(key) > 0;
// }
// bool GameController::is_card_activated_this_turn(int card_id) const {
//     return activce_this_turn.count(card_id) > 0;
// }

bool GameController::is_card_changed_position_this_turn(Card* card) const
{
    if (!card) return false;

    // so sánh pointer trực tiếp
    return changed_position_this_turn.find(card) == changed_position_this_turn.end();
}
      std::unordered_set<Card*>& GameController::get_changed_position_this_turn() {
    return changed_position_this_turn;
}

     bool GameController::is_card_attacked_this_turn(Card* card) const{

           if (!card) return false;

    // so sánh pointer trực tiếp
    return attacked_this_turn.find(card) == attacked_this_turn.end();
     };
      std::unordered_set<Card*>& GameController::get_attacked_this_turn(){
       return attacked_this_turn;

      };
std::unordered_map<Card*, std::vector<Card*>>& GameController::get_attacked_targets_map(){
return attacked_targets_map;
}
// EXTRA ZONES


void GameController::set_extra_zones(const TypedArray<Zone>& zones) {
    extra_zones = zones;
}

TypedArray<Zone> GameController::get_extra_zones() const {
    return extra_zones;
}

//PHase turn
void GameController::set_areabp(Area3D* a) {
    areabp = a;
}

Area3D* GameController::get_areabp() const {
    return areabp;
}
void GameController::set_areaep(Area3D* a) {
    areaep = a;
}

Area3D* GameController::get_areaep() const {
    return areaep;
}
void GameController::set_aream2(Area3D* a) {
    aream2 = a;
}

Area3D* GameController::get_aream2() const {
    return aream2;
}



//gamelogic
void GameController::set_game_logic(GameLogic* logic) {
    game_logic = logic;
}

GameLogic* GameController::get_game_logic() const {
    return game_logic;
}

//card info
void GameController::set_cardinfo(CardInfo* info) {
    cardinfor = info;
}

CardInfo* GameController::get_cardinfo() const {
    return cardinfor;
}
GameController::GameController() {

}

GameController::~GameController() {
}

void GameController::_ready() {

    if (!game_logic) {
        UtilityFunctions::print("GameLogic not assigned!");
        return;
    }

    game_logic->set_controller(this);

    if (!player || !enemy) {
        UtilityFunctions::printerr("Player or Enemy not assigned!");
        return;
    }

    player->set_is_turn_player(true);
    enemy->set_is_turn_player(false);

    //========================
    // PLAYER DECK
    //========================

    Field* player_field = player->get_player_field();

    if (!player_field) {
        UtilityFunctions::printerr("Player field not found!");
        return;
    }

    Zone* player_deck_zone = player_field->get_deck_zone();
    Zone* player_extra_deck_zone=player_field->get_extra_deck_zone();
    if (!player_deck_zone) {
        UtilityFunctions::printerr("Player deck zone not found!");
        return;
    }

    std::vector<Card*> player_cards =
        game_logic->create_cards_from_deck(
            player->get_player_deck(),
            cardinfor,
            player   // ⭐ owner player
        );

    game_logic->shuffle_cards(player_cards);
    game_logic->load_cards_to_deck(player_deck_zone, player_cards);
    game_logic->load_cards_to_extra_deck(player_extra_deck_zone,player_cards);

    //========================
    // ENEMY DECK
    //========================

    Field* enemy_field = enemy->get_player_field();

    if (!enemy_field) {
        UtilityFunctions::printerr("Enemy field not found!");
        return;
    }

    Zone* enemy_deck_zone = enemy_field->get_deck_zone();
     Zone* enemy_extra_deck_zone=enemy_field->get_extra_deck_zone();
    if (!enemy_deck_zone) {
        UtilityFunctions::printerr("Enemy deck zone not found!");
        return;
    }

    std::vector<Card*> enemy_cards =
        game_logic->create_cards_from_deck(
            enemy->get_player_deck(),
            cardinfor,
            enemy   // ⭐ owner enemy
        );

    game_logic->shuffle_cards(enemy_cards);
    game_logic->load_cards_to_deck(enemy_deck_zone, enemy_cards);
    game_logic->load_cards_to_extra_deck(enemy_extra_deck_zone,enemy_cards);
std::vector<Card*> all_cards;

all_cards.insert(all_cards.end(), player_cards.begin(), player_cards.end());
all_cards.insert(all_cards.end(), enemy_cards.begin(), enemy_cards.end());

set_all_cards(all_cards);
    //========================
    // DRAW STARTING HAND
    //========================

    game_logic->draw_starting_hand(player_field, 5);
    game_logic->draw_starting_hand(enemy_field, 5);


    //========================
    // CONNECT AREAS
    //========================

    if (!areabp || !areaep || !aream2) {
        UtilityFunctions::print("Area not assigned!");
        return;
    }

    areabp->connect(
        "input_event",
        Callable(this, "_on_area_input_event").bind(areabp)
    );

    aream2->connect(
        "input_event",
        Callable(this, "_on_area_input_event").bind(aream2)
    );

    areaep->connect(
        "input_event",
        Callable(this, "_on_area_input_event").bind(areaep)
    );

    UtilityFunctions::print("Area connected!");

    TurnPhaseController::get_singleton()->connect(
        "phase_changed",
        Callable(this, "on_phase_changed")
    );

    call_deferred("start_turn");
}

void GameController::set_action_prefab(const Ref<PackedScene>& prefab){
    action_prefab = prefab;
}

Ref<PackedScene> GameController::get_action_prefab() const{
    return action_prefab;
}
void GameController::set_action(Node3D* a){
    action = a;
}
//set get dice
void GameController::set_dice(Node3D* p_dice) {
    dice = p_dice;
}

Node3D* GameController::get_dice() const {
    return dice;
}
// set get coin
void GameController::set_coin(Node3D* p_coin) {
    coin = p_coin;
}

Node3D* GameController::get_coin() const {
    return coin;
}
Node3D* GameController::get_action() const{
    return action;
}
void GameController::set_player_deck_owner(Player* player){
    this->player = player;
}

Player* GameController::get_player_deck_owner() const{
    return this->player;
}

void GameController::set_enemy_field_owner(Player* player){
    enemy = player;
}

Player* GameController::get_enemy_field_owner() const{
    return enemy;
}
//--------------------------------
// SET
//--------------------------------
void GameController::set_all_cards(const std::vector<Card*>& cards)
{
    all_cards = cards;
}

//--------------------------------
// GET
//--------------------------------
std::vector<Card*>& GameController::get_all_cards() 
{
    return all_cards;
}

//--------------------------------
// ADD (merge)
//--------------------------------
void GameController::add_cards(const std::vector<Card*>& cards)
{
    all_cards.insert(all_cards.end(), cards.begin(), cards.end());
}

void GameController::set_selecting(bool value)
{
    selecting = value;
}

bool GameController::is_selecting() const
{
    return selecting;
}
void GameController::on_phase_changed(int new_phase) {
    phase = static_cast<Phase>(new_phase);
    phase_timer = 0.0;
    phase_initialized = false;
}

void GameController::set_state(TurnPhase new_state) {
    state = new_state;
}

TurnPhase GameController::get_state() const {
    return state;
}

void GameController::set_phase(Phase new_phase) {
    phase = new_phase;
}

Phase GameController::get_phase() const {
    return phase;
}
void GameController::start_turn() {
    
    TurnPhaseController::get_singleton()->standby_phase();
}
void GameController::change_turn(){

    if(state == TurnPhase::PLAYERPHASE){

        state = TurnPhase::ENEMYPHASE;

        player->set_is_turn_player(false);
        enemy->set_is_turn_player(true);

        UtilityFunctions::print("Turn enemyphase");

    }else{

        state = TurnPhase::PLAYERPHASE;

        player->set_is_turn_player(true);
        enemy->set_is_turn_player(false);

        UtilityFunctions::print("Turn playerphase");
    }
}
void GameController::_process(double delta) {

    phase_timer += delta;

    switch (phase) {

        case Phase::DRAW:

            if (!phase_initialized) {

                UtilityFunctions::print("DRAW");

                Player* turn_player = nullptr;

                if(state == TurnPhase::PLAYERPHASE){
                    turn_player = player;
                }else{
                    turn_player = enemy;
                }

                Field* turn_field = turn_player->get_player_field();

               
                game_logic->draw_starting_hand(turn_field, 1);
                
             if (turn_field && dice) {
    game_logic->roll_dice(
        dice,
        1.5f ,
        turn_player
    );

    
}
                areabp->set_visible(false);
                aream2->set_visible(false);

                phase_initialized = true;
            }
            if (phase_timer >= 3.0) {
                TurnPhaseController::get_singleton()->standby_phase();
            }

        break;


        case Phase::STANDBY:

            if (!phase_initialized) {

                UtilityFunctions::print("STANDBY");
                     areabp->set_visible(false);
                aream2->set_visible(false);

                phase_initialized = true;
            }

            if (phase_timer >= 3.0) {
                TurnPhaseController::get_singleton()->main1_phase();
            }

        break;


        case Phase::MAIN1:

            if (!phase_initialized) {

                UtilityFunctions::print("MAIN1");
              if(!(state == TurnPhase::PLAYERPHASE && player->get_turn_count() == 0)){
                areabp->set_visible(true);
                aream2->set_visible(false);
            }else{
                 areabp->set_visible(false);
                aream2->set_visible(false);
            }
               

                phase_initialized = true;
            }

        break;


        case Phase::BATTLE:

            if (!phase_initialized) {

                UtilityFunctions::print("BATTLE");

                areabp->set_visible(false);
                aream2->set_visible(true);

                phase_initialized = true;
            }

        break;


        case Phase::MAIN2:

            if (!phase_initialized) {

                UtilityFunctions::print("MAIN2");

                phase_initialized = true;
            }

        break;


        case Phase::END:

            if (!phase_initialized) {

                UtilityFunctions::print("END");

                Player* turn_player = nullptr;

                if(state == TurnPhase::PLAYERPHASE){
                    turn_player = player;
                }else{
                    turn_player = enemy;
                }

                // tăng turn
                turn_player->set_turn_count(
                    turn_player->get_turn_count() + 1
                );

                // reset summon
                turn_player->set_normal_summon_used(false);
                changed_position_this_turn.clear();
                attacked_this_turn.clear();
                change_turn();

                phase_initialized = true;
            }

            if (phase_timer >= 1.0) {
                TurnPhaseController::get_singleton()->draw_phase();
            }

        break;
    }
}
void GameController::_on_area_input_event(
    Node* camera,
    Ref<InputEvent> event,
    Vector3 position,
    Vector3 normal,
    int32_t shape_idx,
    Area3D* clicked_area) {

    Ref<InputEventMouseButton> mouse = event;

    if (!mouse.is_valid()) return;
    if (!mouse->is_pressed()) return;
    if (mouse->get_button_index() != MouseButton::MOUSE_BUTTON_LEFT) return;

    UtilityFunctions::print("CLICK BUTTON LEFT");

    if (clicked_area == areabp && phase == Phase::MAIN1) {
        TurnPhaseController::get_singleton()->battle_phase();
    }
    else if (clicked_area == aream2 && phase == Phase::BATTLE) {
        TurnPhaseController::get_singleton()->main2_phase();
    }
    else if (clicked_area == areaep) {
        TurnPhaseController::get_singleton()->end_phase();
    }
}