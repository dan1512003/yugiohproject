


#pragma once
#include <functional>
#include <vector>
#include "eventmanager.h"
#include "eventlistener.h"
#include "enums.h"

enum class TriggerType{
   TRIGGER_MANDATORY=0,
   TRIGGER_OPTIONAL=1
};
enum class ContinuousType{
CONTINUOUS_STATIC,  
CONTINUOUS_EVENT  
};
class Effect : public IEventListener {
      GDCLASS(Effect, IEventListener);
private:
    EffectType type;  
    TriggerType trigger_type;
    SpellSpeed spellspeed;
    StringName name_effect;
    StringName p_effect;
    ContinuousType continuous_type;
protected:
    static void _bind_methods();
public:
   //--------------------------------
    // EFFECT TYPE
    //--------------------------------
    void set_effect_type(int t);
    int get_effect_type() const;

    void set_effect_type_enum(EffectType t);
    EffectType get_effect_type_enum() const;

    //--------------------------------
    // TRIGGER TYPE
    //--------------------------------
    void set_trigger_type(int t);
    int get_trigger_type() const;

    void set_trigger_type_enum(TriggerType t);
    TriggerType get_trigger_type_enum() const;

    //--------------------------------
    // SPELL SPEED
    //--------------------------------
    void set_spell_speed(int s);
    int get_spell_speed() const;

    void set_spell_speed_enum(SpellSpeed s);
    SpellSpeed get_spell_speed_enum() const;
    
void set_name_effect(StringName p_name) ;

StringName get_name_effect() const ;

//--------------------------------
// P EFFECT
//--------------------------------
void set_p_effect(StringName p_op) ;

StringName get_p_effect() const ;

 

//--------------------------------
// CONTINUOUS TYPE
//--------------------------------
void set_continuous_type(int t);
int get_continuous_type() const;

void set_continuous_type_enum(ContinuousType t);
ContinuousType get_continuous_type_enum() const;

 
};
