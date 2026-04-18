
#ifndef EVENTDATA_H
#define EVENTDATA_H
#include "zone.h"
#include "enums.h"
#include <vector>
#include <unordered_map>
#include <functional>
class Card;
class Zone;
class Effect;
class Player;
class Field;
enum class TypeEvent {
    NONE=1,
    EQUIP_CARD, 
    SPECIAL_SUMMON,
    NORMAL_SUMMON,
    ACTIVE_CARD,
    ACTIVE_EFFECT,
    CARD_LEAVE_FIELD,
    SENT_TO_GRAVE ,
    CARD_DESTROY,
    CARD_BANISH,
    DRAW_CARD,
    DISCARD,
    LP_CHANGE,
    DRAW_PHASE_START,
    DRAW_PHASE_END,
    STANDBY_PHASE_START,
    STANDBY_PHASE_END,
    MAIN_PHASE_1_START,
    MAIN_PHASE_1_END,
    BATTLE_PHASE_START,
    BATTLE_STEP,
    ATTACK_DECLARE, 
    DAMAGE_STEP, 
    DAMAGE_CALCULATION,
    BATTLE_PHASE_END,
    MAIN_PHASE_2_START,
    MAINPHASE_2_END,
    END_PHASE_START,
    END_PHASE_END,
    ATTACK_DIRECTLY,
    REVEAL,
    SHUFFLE,
    CONTROL,
    EXCAVATE,
    EQUIPPED_MONSTER
};

struct EventData{
   TypeEvent typeevent= TypeEvent::NONE;
    Card* source;
    Effect* source_effect =nullptr;
    std::vector<Card*> card_target;
    std::vector<Zone*> zone_target;
    Zone* from=nullptr;
    Zone* to =nullptr;
    bool is_destroy_effect= false;
    bool lp_damage =false;
    TurnPhase state = TurnPhase::PLAYERPHASE;
    Phase phase = Phase::DRAW;
    SummonType typesummon = SummonType::NONE;
    Player* player=nullptr;
    Field* field= nullptr;
    int value=0;

};
#endif
