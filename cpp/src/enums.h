
#ifndef ENUMS_H
#define ENUMS_H


   enum class Phase{
        DRAW ,
        STANDBY,
        MAIN1,
        BATTLE,
        MAIN2,
        END
    };

    enum class TurnPhase {
        ENEMYPHASE,
        PLAYERPHASE
    };
    //loại effect
enum class EffectType {
    ACTIVATED,          // Spell/Trap/Monster activate
    IGNITION,           // Main Phase, manual
    TRIGGER,            // When/If → SEGOC
    QUICK,              // SS2
    CONTINUOUS, 
 
};
enum class SpellSpeed {
    SPEED1=0,
    SPEED2,
    SPEED3
};
enum class SelectPositionType {
    NONE = 0,
    ATTACK,
    DEFENSE
};

enum ZoneType {
    NONE = 0,
    DECK,
    HAND,
    GRAVEYARD,
    BANISHED,
    EXTRA_DECK,
    MAIN_MONSTER,
    SPELL_TRAP,
    FIELD_SPELL,
    EXTRA_MONSTER // 🔥 chung cho cả 2 zone
};

enum class EffectLayer : size_t
{
    LAYER_0_CONTROL = 0,     

    LAYER_1_ARCHETYPE,      

    LAYER_2_STATUS,        

    LAYER_3_STATS,           

    LAYER_MAX
};


enum class CardStatType {
    // ===== BASIC STATS =====
    ATK,
    DEF,
    LEVEL,

    // ===== POSITION / STATE =====
    POSITION,
    FACE_STATE,

    // ===== ACTIVATION =====
    CAN_ACTIVATE_CARD,
    CAN_ACTIVATE_EFFECT,
    IS_ACTIVATE_CARD,
    IS_ACTIVATE_EFFECT,

    // ===== BATTLE =====
    CAN_ATTACK,
    IS_ATTACK,
    CAN_DIRECT_ATTACK,
    CANNOT_BE_ATTACK_TARGET,
    IMMUNE_TO_BATTLE,

    // ===== EFFECT INTERACTION =====
    IMMUNE_TO_EFFECT,
    UNAFFECTED_BY_EFFECTS,
    IS_NEGATED,

    // ===== TARGETING =====
    CANNOT_BE_TARGETED,
    CANNOT_BE_TARGETED_BY_EFFECTS,

    // ===== SUMMON =====
    SPECIAL,
    NORMAL,

    // ===== META =====
    CARD_DATA,
    ARCHETYPES
};
// enum class EffectCode
// {
//     EFFECT_NEGATE,
//     EFFECT_IMMUNITY,
//     EFFECT_ADD_ATK,
//     EFFECT_DOUBLE_ATK
// };



 enum class TypeTrap {
   NORMAL,
   CONTINUOUS,
   COUNTER
};

 enum class TypeSpell  {
   NORMAL,
   CONTINUOUS,
   EQUIP,
   FIELD,
   QUICK,
   RITUAL
};

enum class MonsterRace{
    NONE         = 0,
    DRAGON       = 1,
    FIEND        = 2,
    SPELLCASTER  = 3,
    MACHINE      = 4,
    FAIRY        = 5,
    ZOMBIE       = 6,
    INSECT       = 7,
    FISH         = 8,
    REPTILE      = 9,
    SEA_SERPENT  = 10,
    WINGED_BEAST = 11,
    ROCK         = 12,
    WARRIOR      = 13,
    PLANT        = 14,
    PYRO         = 15,
    THUNDER      = 16,
    AQUA         = 17,
    PSYCHIC      = 18,
    CYBERSE      = 19,
    WYRM         = 20
};

 enum class Attribute  {
    NONE=0,
    FIRE  =1 ,
    WATER =2 ,
    WIND  =3 ,
    EARTH =4,
    LIGHT =5 ,
    DARK  =6 ,
    DIVINE =7 
};

enum class MonsterAbility {
    NONE   = 0,
    FLIP   = 1 << 0,
    GEMINI = 1 << 1,
    UNION  = 1 << 2,
    SPIRIT = 1 << 3,
    TOON   = 1 << 4,
    TUNNER =1 <<5
};

enum class MonsterSummonType {
    NONE=0,
    RITUAL=1,
    FUSION=2,
    SYNCHRO=3,
    XYZ=4,
};
enum class SummonType{
    NONE=0,
    RITUAL=1,
    FUSION=2,
    SYNCHRO=3,
    XYZ=4,
};
enum class CardPosition {
    NONE,
    ATTACK ,
    DEFENSE
};

enum class CardFace {
    NONE,
    FACE_UP,
    FACE_DOWN
};


#endif





