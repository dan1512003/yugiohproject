#pragma once
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include "zone.h"

using namespace godot;

class Field : public Node {
    GDCLASS(Field, Node);

protected:
    static void _bind_methods();

private:

    // Arrays chứa NodePath
    Array main_monster_zones;
    Array spell_trap_zones;
   Zone* hand_zone = nullptr;
    Zone* field_zone = nullptr;
    Zone* deck_zone = nullptr;
    Zone* extra_deck_zone = nullptr;
    Zone* graveyard = nullptr;
    Zone* banished_zone = nullptr;
    

public:
    Field();
    ~Field();

    void set_main_monster_zones(const Array &zones);
    Array get_main_monster_zones() const;

    void set_spell_trap_zones(const Array &zones);
    Array get_spell_trap_zones() const;

       void set_hand_zone(Zone* zone);
    Zone* get_hand_zone() const;

    void set_field_spell_zone(Zone* zone);
    Zone* get_field_spell_zone() const;

    void set_deck_zone(Zone* zone);
    Zone* get_deck_zone() const;

    void set_extra_deck_zone(Zone* zone);
    Zone* get_extra_deck_zone() const;

    void set_graveyard(Zone* zone);
    Zone* get_graveyard() const;

    void set_banished_zone(Zone* zone);
    Zone* get_banished_zone() const;

    // int get_monster_count() const;
};