#include "field.h"

void Field::_bind_methods() {

    // MAIN MONSTER ZONES
    ClassDB::bind_method(D_METHOD("set_main_monster_zones","zones"), &Field::set_main_monster_zones);
    ClassDB::bind_method(D_METHOD("get_main_monster_zones"), &Field::get_main_monster_zones);

    ADD_PROPERTY(
        PropertyInfo(Variant::ARRAY,"main_monster_zones",
        PROPERTY_HINT_TYPE_STRING,"NodePath:Zone"),
        "set_main_monster_zones",
        "get_main_monster_zones"
    );


    // SPELL TRAP ZONES
    ClassDB::bind_method(D_METHOD("set_spell_trap_zones","zones"), &Field::set_spell_trap_zones);
    ClassDB::bind_method(D_METHOD("get_spell_trap_zones"), &Field::get_spell_trap_zones);

    ADD_PROPERTY(
        PropertyInfo(Variant::ARRAY,"spell_trap_zones",
        PROPERTY_HINT_TYPE_STRING,"NodePath:Zone"),
        "set_spell_trap_zones",
        "get_spell_trap_zones"
    );


    ClassDB::bind_method(D_METHOD("set_hand_zone","zone"), &Field::set_hand_zone);
ClassDB::bind_method(D_METHOD("get_hand_zone"), &Field::get_hand_zone);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT,"hand_zone",
    PROPERTY_HINT_NODE_TYPE,"Zone"),
    "set_hand_zone",
    "get_hand_zone"
);

    // FIELD SPELL ZONE
    ClassDB::bind_method(D_METHOD("set_field_spell_zone","zone"), &Field::set_field_spell_zone);
    ClassDB::bind_method(D_METHOD("get_field_spell_zone"), &Field::get_field_spell_zone);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT,"field_spell_zone",
        PROPERTY_HINT_NODE_TYPE,"Zone"),
        "set_field_spell_zone",
        "get_field_spell_zone"
    );


    // DECK ZONE
    ClassDB::bind_method(D_METHOD("set_deck_zone","zone"), &Field::set_deck_zone);
    ClassDB::bind_method(D_METHOD("get_deck_zone"), &Field::get_deck_zone);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT,"deck_zone",
        PROPERTY_HINT_NODE_TYPE,"Zone"),
        "set_deck_zone",
        "get_deck_zone"
    );


    // EXTRA DECK ZONE
    ClassDB::bind_method(D_METHOD("set_extra_deck_zone","zone"), &Field::set_extra_deck_zone);
    ClassDB::bind_method(D_METHOD("get_extra_deck_zone"), &Field::get_extra_deck_zone);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT,"extra_deck_zone",
        PROPERTY_HINT_NODE_TYPE,"Zone"),
        "set_extra_deck_zone",
        "get_extra_deck_zone"
    );


    // GRAVEYARD
    ClassDB::bind_method(D_METHOD("set_graveyard","zone"), &Field::set_graveyard);
    ClassDB::bind_method(D_METHOD("get_graveyard"), &Field::get_graveyard);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT,"graveyard",
        PROPERTY_HINT_NODE_TYPE,"Zone"),
        "set_graveyard",
        "get_graveyard"
    );


    // BANISHED
    ClassDB::bind_method(D_METHOD("set_banished_zone","zone"), &Field::set_banished_zone);
    ClassDB::bind_method(D_METHOD("get_banished_zone"), &Field::get_banished_zone);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT,"banished_zone",
        PROPERTY_HINT_NODE_TYPE,"Zone"),
        "set_banished_zone",
        "get_banished_zone"
    );
}
Field::Field() {}
Field::~Field() {}

void Field::set_main_monster_zones(const Array &zones) {
    main_monster_zones = zones;
}

Array Field::get_main_monster_zones() const {
    return main_monster_zones;
}

void Field::set_spell_trap_zones(const Array &zones) {
    spell_trap_zones = zones;
}

Array Field::get_spell_trap_zones() const {
    return spell_trap_zones;
}

void Field::set_hand_zone(Zone* zone) {
    hand_zone = zone;
}

Zone* Field::get_hand_zone() const {
    return hand_zone;
}
void Field::set_field_spell_zone(Zone* zone) {
    field_zone = zone;
}
Zone* Field::get_field_spell_zone() const {
    return field_zone;
}

void Field::set_deck_zone(Zone* zone) {
    deck_zone = zone;
}
Zone* Field::get_deck_zone() const {
    return deck_zone;
}

void Field::set_graveyard(Zone* zone) {
    graveyard = zone;
}
Zone* Field::get_graveyard() const {
    return graveyard;
}

void Field::set_extra_deck_zone(Zone* zone) {
    extra_deck_zone = zone;
}
Zone* Field::get_extra_deck_zone() const {
    return extra_deck_zone;
}

void Field::set_banished_zone(Zone* zone) {
    banished_zone = zone;
}
Zone* Field::get_banished_zone() const {
    return banished_zone;
}