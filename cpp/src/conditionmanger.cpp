#include "conditionmanager.h"
#include "gameevent.h"
#include "card.h"
#include "gamecontroller.h"
#include "monstercarddata.h"
#include "player.h"
ConditionManager* ConditionManager::singleton = nullptr;

void ConditionManager::_bind_methods()
{
}

ConditionManager::ConditionManager()
{
    singleton = this;

register_condition("summon_xyz_red_eyes_flare_metal_dragon",
[](std::vector<GameEvent*>  event, Card* card, GameController* controller)
{
    if (!card || !controller)
        return false;

    //--------------------------------
    // OWNER
    //--------------------------------
    Player* owner = card->get_player();
    if (!owner) return false;

    if (!owner->get_is_turn_player())
        return false;

    //--------------------------------
    // PHASE
    //--------------------------------
    Phase phase = controller->get_phase();
    if (phase != Phase::MAIN1 && phase != Phase::MAIN2)
        return false;

const CardStats& stats = card->get_stats().current;
    //--------------------------------
    // CARD DATA
    //--------------------------------
    Ref<CardData> data =stats.card_data;
    if (data.is_null()) return false;

    //--------------------------------
    // FIELD
    //--------------------------------
    Field* field = owner->get_player_field();
    if (!field) return false;

    //--------------------------------
    // MATERIALS
    //--------------------------------
    std::vector<Card*> materials;

    Array zones = field->get_main_monster_zones();

    for (int i = 0; i < zones.size(); i++)
    {
        Node* node = field->get_node_or_null(NodePath(zones[i]));
        if (!node) continue;

        Zone* zone = Object::cast_to<Zone>(node);
        if (!zone) continue;

        const std::vector<Card*>& cards = zone->get_cards();

        for (Card* c : cards)
        {
            if (!c) continue;

            //--------------------------------
            // ❗ PHẢI NGỬA
            //--------------------------------
            if (c->get_stats().current.face_state != CardFace::FACE_UP)
                continue;

            //--------------------------------
            // ❗ PHẢI CHO PHÉP SPECIAL
            //--------------------------------
            if (!c->get_stats().current.special)
                continue;

            //--------------------------------
            // MONSTER CHECK
            //--------------------------------
           const CardStats& stats = card->get_stats().current;
    //--------------------------------
    // CARD DATA
    //--------------------------------
    Ref<CardData> d =stats.card_data;
            if (d.is_null()) continue;

            MonsterCard* m = Object::cast_to<MonsterCard>(d.ptr());
            if (!m) continue;

            //--------------------------------
            // LEVEL 7
            //--------------------------------
            if (m->get_level() == 4)
            {
                materials.push_back(c);
            }
        }
    }

    //--------------------------------
    // CHECK COUNT (2 MATERIAL)
    //--------------------------------
    if (materials.size() < 2)
        return false;

    return true;
});  
register_condition("summon_normal",
[](std::vector<GameEvent*>  event, Card* card, GameController* controller) {

    if (!card || !controller)
        return false;

    //--------------------------------
    // check owner player
    //--------------------------------

    Player* owner = card->get_player();
    if (!owner)
        return false;

    if (!owner->get_is_turn_player())
        return false;

    //--------------------------------
    // phase check
    //--------------------------------

    Phase phase = controller->get_phase();

    if (phase != Phase::MAIN1 && phase != Phase::MAIN2)
        return false;

    //--------------------------------
    // card must be in hand
    //--------------------------------

    if (card->get_zone()->get_zone_type_enum()!= ZoneType::HAND)
        return false;

    //--------------------------------
    // card must be monster
    //--------------------------------

    const CardStats& stats = card->get_stats().current;
    //--------------------------------
    // CARD DATA
    //--------------------------------
    Ref<CardData> data =stats.card_data;
    if (data.is_null())
        return false;

    MonsterCard* monster = Object::cast_to<MonsterCard>(data.ptr());
    if (!monster)
        return false;

    //--------------------------------
    // tribute requirement
    //--------------------------------

    int level = monster->get_level();

    int tribute = 0;

    if (level >= 5 && level <= 6)
        tribute = 1;
    else if (level >= 7)
        tribute = 2;

    //--------------------------------
    // get owner field
    //--------------------------------

    Field* field = owner->get_player_field();
    if (!field)
        return false;

    //--------------------------------
    // count monsters on field
    //--------------------------------

    int monster_on_field = 0;

    Array zones = field->get_main_monster_zones();

    for (int i = 0; i < zones.size(); i++)
    {
        NodePath path = zones[i];

        Node* node = field->get_node_or_null(path);
        Zone* zone = Object::cast_to<Zone>(node);

        if (!zone)
            continue;

        const std::vector<Card*>& cards = zone->get_cards();

        for (Card* c : cards)
        {
            if (!c)
                continue;

           const CardStats& stats = card->get_stats().current;
    //--------------------------------
    // CARD DATA
    //--------------------------------
    Ref<CardData> d =stats.card_data;
            if (d.is_null())
                continue;

            MonsterCard* m = Object::cast_to<MonsterCard>(d.ptr());

            if (m)
                monster_on_field++;
        }
    }

    //--------------------------------
    // tribute check
    //--------------------------------

    if (monster_on_field < tribute)
        return false;

    //--------------------------------
    // normal summon used check
    //--------------------------------

    if (owner->get_normal_summon_used())
        return false;

    return true;
});
   

register_condition("set",
[](std::vector<GameEvent*>  event, Card* card, GameController* controller){

    if (!card || !controller)
        return false;

    //--------------------------------
    // check owner player
    //--------------------------------

    Player* owner = card->get_player();
    if (!owner)
        return false;

    if (!owner->get_is_turn_player())
        return false;

    //--------------------------------
    // phase check
    //--------------------------------

    Phase phase = controller->get_phase();

    if (phase != Phase::MAIN1 && phase != Phase::MAIN2)
        return false;

    //--------------------------------
    // card must be in hand
    //--------------------------------

    if (card->get_zone()->get_zone_type_enum() != ZoneType::HAND)
        return false;

    //--------------------------------
    // card must be monster
    //--------------------------------

  const CardStats& stats = card->get_stats().current;
    //--------------------------------
    // CARD DATA
    //--------------------------------
    Ref<CardData> data =stats.card_data;
    if (data.is_null())
        return false;

    MonsterCard* monster = Object::cast_to<MonsterCard>(data.ptr());
    if (monster){
//--------------------------------
    // tribute requirement (GIỐNG SUMMON)
    //--------------------------------

    int level = monster->get_level();

    int tribute = 0;

    if (level >= 5 && level <= 6)
        tribute = 1;
    else if (level >= 7)
        tribute = 2;

    //--------------------------------
    // get owner field
    //--------------------------------

    Field* field = owner->get_player_field();
    if (!field)
        return false;

    //--------------------------------
    // count monsters on field
    //--------------------------------

    int monster_on_field = 0;

    Array zones = field->get_main_monster_zones();

    for (int i = 0; i < zones.size(); i++)
    {
        NodePath path = zones[i];

        Node* node = field->get_node_or_null(path);
        Zone* zone = Object::cast_to<Zone>(node);

        if (!zone)
            continue;

        const std::vector<Card*>& cards = zone->get_cards();

        for (Card* c : cards)
        {
            if (!c)
                continue;

         const CardStats& stats = card->get_stats().current;
    //--------------------------------
    // CARD DATA
    //--------------------------------
    Ref<CardData> d =stats.card_data;
            if (d.is_null())
                continue;

            MonsterCard* m = Object::cast_to<MonsterCard>(d.ptr());

            if (m)
                monster_on_field++;
        }
    }

    //--------------------------------
    // tribute check
    //--------------------------------

    if (monster_on_field < tribute)
        return false;

    //--------------------------------
    // normal summon used check (SET cũng dùng chung lượt)
    //--------------------------------

    if (owner->get_normal_summon_used())
        return false;

   

    }

     return true;
       

    
});
register_condition("flip",
[](std::vector<GameEvent*>  event, Card* card, GameController* controller){

    if (!card || !controller) return false;

    Player* owner = card->get_player();
    if (!owner || !owner->get_is_turn_player()) return false;

    Phase phase = controller->get_phase();
    if (phase != Phase::MAIN1 && phase != Phase::MAIN2) return false;

    if (card->get_zone()->get_zone_type_enum() != ZoneType::MAIN_MONSTER) return false;

     const CardStats& stats = card->get_stats().current;
    if (stats.face_state != CardFace::FACE_DOWN) return false;
 
    if(!controller->is_card_changed_position_this_turn(card)){
return false;
    };
    

    return true;
});

register_condition("to_attack",
[](std::vector<GameEvent*>  event, Card* card, GameController* controller){

    if (!card || !controller) 
        return false;

    Player* owner = card->get_player();
    if (!owner)
        return false;

    if (!owner->get_is_turn_player())
        return false;

    Phase phase = controller->get_phase();
    if (phase != Phase::MAIN1 && phase != Phase::MAIN2)
        return false;

    if (card->get_zone()->get_zone_type_enum() != ZoneType::MAIN_MONSTER)
        return false;

    const CardStats& stats = card->get_stats().current;

    // must be face-up
    if (stats.face_state != CardFace::FACE_UP)
        return false;

    // must not already attack
    if (stats.position == CardPosition::ATTACK)
        return false;

    // giữ nguyên logic của bạn
    if (!controller->is_card_changed_position_this_turn(card)){
        return false;
    };

    if (card->get_has_attacked())
        return false;

    return true;
});
register_condition("to_defense",
[](std::vector<GameEvent*>  event, Card* card, GameController* controller){

    if (!card || !controller) 
        return false;

    Player* owner = card->get_player();
    if (!owner)
        return false;

    if (!owner->get_is_turn_player())
        return false;

    Phase phase = controller->get_phase();
    if (phase != Phase::MAIN1 && phase != Phase::MAIN2)
        return false;

    if (card->get_zone()->get_zone_type_enum() != ZoneType::MAIN_MONSTER)
        return false;

    const CardStats& stats = card->get_stats().current;

    if (stats.face_state != CardFace::FACE_UP)
        return false;

    if (stats.position == CardPosition::DEFENSE)
        return false;

    // giữ nguyên logic
    if (!controller->is_card_changed_position_this_turn(card)){
        return false;
    };

    if (card->get_has_attacked())
        return false;

    return true;
});


}

ConditionManager::~ConditionManager()
{
    if (singleton == this)
        singleton = nullptr;
}

ConditionManager* ConditionManager::get_singleton()
{
    return singleton;
}

void ConditionManager::register_condition(StringName name, ConditionFunc func)
{
    conditions[name] = func;
}

bool ConditionManager::check(StringName type, std::vector<GameEvent*>  event, Card* card, GameController* controller)
{
    auto it = conditions.find(type);

    if (it == conditions.end())
        return false;

    return it->second(event, card, controller);
}