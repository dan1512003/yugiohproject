#include "player.h"
#include "carddata.h"
#include "carddata.h"
#include  "field.h"
Player::Player()
{
}

Player::~Player()
{
}

void Player::_ready()
{
    if (name_label)
        name_label->set_text(player_name);

    if (lp_label)
        lp_label->set_text(String::num_int64(life_points));
}

void Player::_bind_methods()
{

// img
ClassDB::bind_method(D_METHOD("set_img","img"), &Player::set_img);
ClassDB::bind_method(D_METHOD("get_img"), &Player::get_img);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "img", PROPERTY_HINT_NODE_TYPE, "MeshInstance3D"),
    "set_img",
    "get_img"
);


// lp label
ClassDB::bind_method(D_METHOD("set_lp_label","label"), &Player::set_lp_label);
ClassDB::bind_method(D_METHOD("get_lp_label"), &Player::get_lp_label);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "lp_label", PROPERTY_HINT_NODE_TYPE, "Label3D"),
    "set_lp_label",
    "get_lp_label"
);


// name label
ClassDB::bind_method(D_METHOD("set_name_label","label"), &Player::set_name_label);
ClassDB::bind_method(D_METHOD("get_name_label"), &Player::get_name_label);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "name_label", PROPERTY_HINT_NODE_TYPE, "Label3D"),
    "set_name_label",
    "get_name_label"
);

   // player name
ClassDB::bind_method(D_METHOD("set_player_name","name"), &Player::set_player_name);
ClassDB::bind_method(D_METHOD("get_player_name"), &Player::get_player_name);

ADD_PROPERTY(
    PropertyInfo(Variant::STRING, "player_name"),
    "set_player_name",
    "get_player_name"
);


// life points
ClassDB::bind_method(D_METHOD("set_life_points","lp"), &Player::set_life_points);
ClassDB::bind_method(D_METHOD("get_life_points"), &Player::get_life_points);

ADD_PROPERTY(
    PropertyInfo(Variant::INT, "life_points"),
    "set_life_points",
    "get_life_points"
);


// deck
ClassDB::bind_method(D_METHOD("set_player_deck","deck"), &Player::set_player_deck);
ClassDB::bind_method(D_METHOD("get_player_deck"), &Player::get_player_deck);

ADD_PROPERTY(
    PropertyInfo(Variant::ARRAY, "player_deck", PROPERTY_HINT_ARRAY_TYPE, "DeckEntry"),
    "set_player_deck",
    "get_player_deck"
);

    // normal summon
    ClassDB::bind_method(D_METHOD("set_normal_summon_used","value"), &Player::set_normal_summon_used);
    ClassDB::bind_method(D_METHOD("get_normal_summon_used"), &Player::get_normal_summon_used);

    // turn count
    ClassDB::bind_method(D_METHOD("set_turn_count","value"), &Player::set_turn_count);
    ClassDB::bind_method(D_METHOD("get_turn_count"), &Player::get_turn_count);

    // turn player
    ClassDB::bind_method(D_METHOD("set_is_turn_player","value"), &Player::set_is_turn_player);
    ClassDB::bind_method(D_METHOD("get_is_turn_player"), &Player::get_is_turn_player);


    ClassDB::bind_method(D_METHOD("set_player_field", "field"), &Player::set_player_field);
ClassDB::bind_method(D_METHOD("get_player_field"), &Player::get_player_field);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "player_field", PROPERTY_HINT_NODE_TYPE, "Field"),
    "set_player_field",
    "get_player_field"
);

}
   void Player::set_img(MeshInstance3D* p_img){ img = p_img; }
MeshInstance3D* Player::get_img() const { return img; }

void Player::set_lp_label(Label3D* p_label){ lp_label = p_label; }
Label3D* Player::get_lp_label() const { return lp_label; }

void Player::set_name_label(Label3D* p_label){ name_label = p_label; }
Label3D* Player::get_name_label() const { return name_label; }

void Player::set_player_name(String name){ player_name = name; }
String Player::get_player_name() const { return player_name; }
void Player::set_player_field(Field* field)
{
    player_field = field;
}

Field* Player::get_player_field() const
{
    return player_field;
}
void Player::set_life_points(int lp)
{
    life_points = lp;

    if(lp_label)
        lp_label->set_text(String::num_int64(lp));
}

int Player::get_life_points() const
{
    return life_points;
}

void Player::set_player_deck(TypedArray<DeckEntry> deck)
{
    player_deck = deck;
}

TypedArray<DeckEntry> Player::get_player_deck() const
{
    return player_deck;
}

void Player::set_normal_summon_used(bool value)
{
    normal_summon_used = value;
}

bool Player::get_normal_summon_used() const
{
    return normal_summon_used;
}

void Player::set_turn_count(int value)
{
    turn_count = value;
}

int Player::get_turn_count() const
{
    return turn_count;
}

void Player::set_is_turn_player(bool value)
{
    is_turn_player = value;
}

bool Player::get_is_turn_player() const
{
    return is_turn_player;
}