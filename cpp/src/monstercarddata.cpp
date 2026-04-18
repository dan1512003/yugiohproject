#include "monstercarddata.h"

void MonsterCard::_bind_methods()
{
      // ===== RACE =====
    ClassDB::bind_method(D_METHOD("set_race", "race"), &MonsterCard::set_race);
    ClassDB::bind_method(D_METHOD("get_race"), &MonsterCard::get_race);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::INT,
            "race",
            PROPERTY_HINT_ENUM,
            "NONE,DRAGON,FIEND,SPELLCASTER,MACHINE,FAIRY,ZOMBIE,INSECT,FISH,REPTILE,SEA_SERPENT,WINGED_BEAST,ROCK,WARRIOR,PLANT,PYRO,THUNDER,AQUA,PSYCHIC,CYBERSE,WYRM"
        ),
        "set_race",
        "get_race"
    );

    // ===== ATTRIBUTE =====
    ClassDB::bind_method(D_METHOD("set_attribute", "attribute"), &MonsterCard::set_attribute);
    ClassDB::bind_method(D_METHOD("get_attribute"), &MonsterCard::get_attribute);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::INT,
            "attribute",
            PROPERTY_HINT_ENUM,
            "NONE,FIRE,WATER,WIND,EARTH,LIGHT,DARK,DIVINE"
        ),
        "set_attribute",
        "get_attribute"
    );

    // ===== SUMMON TYPE =====
    ClassDB::bind_method(D_METHOD("set_monstersummontype", "type"), &MonsterCard::set_monstersummontype);
    ClassDB::bind_method(D_METHOD("get_monstersummontype"), &MonsterCard::get_monstersummontype);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::INT,
            "monstersummontype",
            PROPERTY_HINT_ENUM,
            "NONE,RITUAL,FUSION,SYNCHRO,XYZ,SPECIAL"
        ),
        "set_monstersummontype",
        "get_monstersummontype"
    );

    // ===== ABILITY FLAGS =====
    ClassDB::bind_method(D_METHOD("set_ability", "ability"), &MonsterCard::set_ability);
    ClassDB::bind_method(D_METHOD("get_ability"), &MonsterCard::get_ability);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::INT,
            "ability",
            PROPERTY_HINT_FLAGS,
            "FLIP,GEMINI,UNION,SPIRIT,TOON,TUNNER"
        ),
        "set_ability",
        "get_ability"
    );

    // ===== ATK =====
    ClassDB::bind_method(D_METHOD("set_attack", "atk"), &MonsterCard::set_attack);
    ClassDB::bind_method(D_METHOD("get_attack"), &MonsterCard::get_attack);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "attack"), "set_attack", "get_attack");

    // ===== DEF =====
    ClassDB::bind_method(D_METHOD("set_defense", "def"), &MonsterCard::set_defense);
    ClassDB::bind_method(D_METHOD("get_defense"), &MonsterCard::get_defense);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "defense"), "set_defense", "get_defense");

    // ===== LEVEL =====
    ClassDB::bind_method(D_METHOD("set_level", "level"), &MonsterCard::set_level);
    ClassDB::bind_method(D_METHOD("get_level"), &MonsterCard::get_level);
    ADD_PROPERTY(PropertyInfo(Variant::INT, "level"), "set_level", "get_level");
  
     //--------------------------------
    // Array Summon
    //--------------------------------
    ClassDB::bind_method(D_METHOD("set_summons","summons"), &MonsterCard::set_summons);
    ClassDB::bind_method(D_METHOD("get_summons"), &MonsterCard::get_summons);
    ADD_PROPERTY(
        PropertyInfo(
            Variant::ARRAY,
            "summons",
            PROPERTY_HINT_ARRAY_TYPE,
            "Summon"
        ),
        "set_summons",
        "get_summons"
    );
//     ClassDB::bind_method(D_METHOD("set_is_attack", "value"), &MonsterCard::set_is_attack);
// ClassDB::bind_method(D_METHOD("get_is_attack"), &MonsterCard::get_is_attack);
}

// void MonsterCard::set_is_attack(bool p_value) {
//     is_attack = p_value;
// }

// bool MonsterCard::get_is_attack() const {
//     return is_attack;
// }
     void MonsterCard::set_attack(int atk) {
      attack=atk;
     };

    int MonsterCard::get_attack() const{
        return attack;
    } ;
     
    void MonsterCard::set_defense(int def){
       defense =def;
    } ;

    int MonsterCard::get_defense() const {
        return defense;
    };

    void MonsterCard::set_level(int level) {
        this->level=level;
    };

    int MonsterCard::get_level() const{
        return level;
    } ;
 void MonsterCard::set_race(int p_mask) {
        race= static_cast<MonsterRace>(p_mask);;
    }

    int MonsterCard::get_race() const {
        return (int)race;
    }

     void MonsterCard::set_attribute(int p_mask) {
        attribute=static_cast<Attribute>(p_mask);;
    }

    int MonsterCard::get_attribute() const {
        return  (int)attribute;
    };

     void MonsterCard::set_monstersummontype (int p_mask) {
       monstersummontype =static_cast<MonsterSummonType>(p_mask);;
     };

    int MonsterCard::get_monstersummontype () const{
        return (int)monstersummontype;
    } ;

     void MonsterCard::set_ability (int p_mask){
          ability =p_mask;
     } ;

    int MonsterCard::get_ability () const {
        return ability;
    };
void MonsterCard::set_summons(const Array& p_summons)
{
    summon = p_summons;
}

Array MonsterCard::get_summons() const
{
    return summon;
}

bool MonsterCard::is_extra_deck() const {
    return monstersummontype == MonsterSummonType::FUSION ||
           monstersummontype == MonsterSummonType::SYNCHRO ||
           monstersummontype == MonsterSummonType::XYZ ;
}