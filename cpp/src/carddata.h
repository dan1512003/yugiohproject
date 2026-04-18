#pragma once
#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>
using namespace godot;

class CardData : public Resource {
    GDCLASS(CardData, Resource);

public:
 

protected:
    static void _bind_methods();

private:
    int id = 0;
    String card_name;
    String description;
    Ref<Texture2D> img;
 
    PackedStringArray archetypes;
    // bool can_activate_effect = true;
    // bool is_negated = false;
   
    Array effect;
public:

    void set_id(int p_id);
    int get_id() const;

    void set_card_name(const String& p_name);
    String get_card_name() const;

    void set_description(const String& p_desc);
    String get_description() const;

    void set_img(const Ref<Texture2D>& p_img);
     Ref<Texture2D> get_img() const;

          void set_archetypes(PackedStringArray p_archetypes);
    PackedStringArray get_archetypes() const;

//     void set_can_activate_effect(bool v);
// bool get_can_activate_effect() const;

// void set_is_negated(bool v);
// bool get_is_negated() const;
};