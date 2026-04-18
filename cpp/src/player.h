#ifndef PLAYER_H
#define PLAYER_H

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/label3d.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/core/class_db.hpp>
#include "deck.h"

using namespace godot;
class Field;
class CardData;
class Player : public Node3D
{
    GDCLASS(Player, Node3D);

private:

    MeshInstance3D* img = nullptr;
    Label3D* lp_label = nullptr;
    Label3D* name_label = nullptr;

  TypedArray<DeckEntry> player_deck;

    String player_name = "Player";

    int life_points = 8000;

    bool normal_summon_used = false;

    int turn_count = 0;

    bool is_turn_player = false;
    Field* player_field = nullptr;
protected:
    static void _bind_methods();

public:

    Player();
    ~Player();

    void _ready();

    //========================
    // SETTER / GETTER
    //========================

    void set_img(MeshInstance3D* p_img);
    MeshInstance3D* get_img() const;

    void set_lp_label(Label3D* p_label);
    Label3D* get_lp_label() const;

    void set_name_label(Label3D* p_label);
    Label3D* get_name_label() const;

    void set_player_name(String name);
    String get_player_name() const;

    void set_life_points(int lp);
    int get_life_points() const;

    void set_player_deck(TypedArray<DeckEntry> deck);
    TypedArray<DeckEntry> get_player_deck() const;

    void set_normal_summon_used(bool value);
    bool get_normal_summon_used() const;

    void set_turn_count(int value);
    int get_turn_count() const;

    void set_is_turn_player(bool value);
    bool get_is_turn_player() const;


 //========================
    // FIELD
    //========================

    void set_player_field(Field* field);
    Field* get_player_field() const;
   
};

#endif