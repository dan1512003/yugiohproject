#pragma once
#include "carddata.h"
#include "effect.h"
#include "summon.h"
#include "enums.h"
using namespace godot;

class Summon;
class MonsterCard : public CardData {
    GDCLASS(MonsterCard, CardData);

public:

protected:
    static void _bind_methods();

private:
    int attack = 0;
    int defense = 0;
    int level = 1;
    //  bool is_attack =true;
    //    bool special= true;
    // bool normal=true;     
    MonsterRace race= MonsterRace::NONE ;
    Attribute attribute = Attribute::NONE ;
    MonsterSummonType monstersummontype=MonsterSummonType::NONE;
   
    int ability =0;

    Array summon;
public:
// void set_is_attack(bool p_value);
// bool get_is_attack() const;
     void set_attack(int atk) ;

    int get_attack() const ;
     
    void set_defense(int def) ;

    int get_defense() const ;

    void set_level(int level) ;

    int get_level() const ;

    void set_race(int p_mask) ;

    int get_race() const ;
    void set_attribute (int p_mask) ;

    int get_attribute () const ;

    void set_monstersummontype (int p_mask) ;

    int get_monstersummontype () const ;

     void set_ability (int p_mask) ;

    int get_ability () const ;
 
       //-------------------------
    // SUMMON ARRAY
    //-------------------------

    void set_summons(const Array& p_summons);
    Array get_summons() const;

    bool is_extra_deck() const;

};