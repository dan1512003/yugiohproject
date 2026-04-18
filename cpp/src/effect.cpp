#include "effect.h"


void Effect::_bind_methods()
{
  
    
 //--------------------------------
    // NAME EFFECT
    //--------------------------------
    ClassDB::bind_method(
        D_METHOD("set_name_effect", "name"),
        &Effect::set_name_effect
    );

    ClassDB::bind_method(
        D_METHOD("get_name_effect"),
        &Effect::get_name_effect
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING_NAME, "name_effect"),
        "set_name_effect",
        "get_name_effect"
    );

    //--------------------------------
    // P EFFECT
    //--------------------------------
    ClassDB::bind_method(
        D_METHOD("set_p_effect", "op"),
        &Effect::set_p_effect
    );

    ClassDB::bind_method(
        D_METHOD("get_p_effect"),
        &Effect::get_p_effect
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING_NAME, "p_effect"),
        "set_p_effect",
        "get_p_effect"
    );

    //--------------------------------
    // EFFECT TYPE
    //--------------------------------
    ClassDB::bind_method(D_METHOD("set_effect_type", "type"), &Effect::set_effect_type);
    ClassDB::bind_method(D_METHOD("get_effect_type"), &Effect::get_effect_type);

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "effect_type", PROPERTY_HINT_ENUM, "CONTINUOUS,IGNITION,TRIGGER,QUICK"),
        "set_effect_type",
        "get_effect_type"
    );



    //--------------------------------
    // TRIGGER TYPE
    //--------------------------------
    ClassDB::bind_method(D_METHOD("set_trigger_type", "type"), &Effect::set_trigger_type);
    ClassDB::bind_method(D_METHOD("get_trigger_type"), &Effect::get_trigger_type);

    //--------------------------------
    // SPELL SPEED
    //--------------------------------
    ClassDB::bind_method(D_METHOD("set_spell_speed", "speed"), &Effect::set_spell_speed);
    ClassDB::bind_method(D_METHOD("get_spell_speed"), &Effect::get_spell_speed);

//--------------------------------
// TRIGGER TYPE
//--------------------------------
ADD_PROPERTY(
    PropertyInfo(Variant::INT, "trigger_type", PROPERTY_HINT_ENUM, "MANDATORY,OPTIONAL"),
    "set_trigger_type",
    "get_trigger_type"
);

//--------------------------------
// SPELL SPEED
//--------------------------------
ADD_PROPERTY(
    PropertyInfo(Variant::INT, "spell_speed", PROPERTY_HINT_ENUM, "SPEED1,SPEED2,SPEED3"),
    "set_spell_speed",
    "get_spell_speed"
);
}

//--------------------------------
// EFFECT TYPE
//--------------------------------
void Effect::set_effect_type(int t)
{
    type = static_cast<EffectType>(t);
}

int Effect::get_effect_type() const
{
    return static_cast<int>(type);
}

void Effect::set_effect_type_enum(EffectType t)
{
    type = t;
}

EffectType Effect::get_effect_type_enum() const
{
    return type;
}

//--------------------------------
// TRIGGER TYPE
//--------------------------------
void Effect::set_trigger_type(int t)
{
    trigger_type = static_cast<TriggerType>(t);
}

int Effect::get_trigger_type() const
{
    return static_cast<int>(trigger_type);
}

void Effect::set_trigger_type_enum(TriggerType t)
{
    trigger_type = t;
}

TriggerType Effect::get_trigger_type_enum() const
{
    return trigger_type;
}

//--------------------------------
// SPELL SPEED
//--------------------------------
void Effect::set_spell_speed(int s)
{
    spellspeed = static_cast<SpellSpeed>(s);
}

int Effect::get_spell_speed() const
{
    return static_cast<int>(spellspeed);
}

void Effect::set_spell_speed_enum(SpellSpeed s)
{
    spellspeed = s;
}

SpellSpeed Effect::get_spell_speed_enum() const
{
    return spellspeed;
}

//--------------------------------
// NAME EFFECT
//--------------------------------
void Effect::set_name_effect(StringName p_name) {
    name_effect = p_name;
}

StringName Effect::get_name_effect() const {
    return name_effect;
}

//--------------------------------
// P EFFECT
//--------------------------------
void Effect::set_p_effect(StringName p_op) {
    p_effect = p_op;
}

StringName Effect::get_p_effect() const {
    return p_effect;
}
//--------------------------------
// CONTINUOUS TYPE (int)
//--------------------------------
void Effect::set_continuous_type(int t) {
    continuous_type = static_cast<ContinuousType>(t);
}

int Effect::get_continuous_type() const {
    return static_cast<int>(continuous_type);
}

//--------------------------------
// CONTINUOUS TYPE (enum)
//--------------------------------
void Effect::set_continuous_type_enum(ContinuousType t) {
    continuous_type = t;
}

ContinuousType Effect::get_continuous_type_enum() const {
    return continuous_type;
}