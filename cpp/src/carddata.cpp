#include "carddata.h"
 
void CardData::_bind_methods(){


 
    ClassDB::bind_method(D_METHOD("set_id", "id"), &CardData::set_id);
    ClassDB::bind_method(D_METHOD("get_id"), &CardData::get_id);

    ClassDB::bind_method(D_METHOD("set_card_name", "card_name"), &CardData::set_card_name);
    ClassDB::bind_method(D_METHOD("get_card_name"), &CardData::get_card_name);

    ClassDB::bind_method(D_METHOD("set_description", "description"), &CardData::set_description);
    ClassDB::bind_method(D_METHOD("get_description"), &CardData::get_description);

    ClassDB::bind_method(D_METHOD("set_img", "img"), &CardData::set_img);
    ClassDB::bind_method(D_METHOD("get_img"), &CardData::get_img);

    ADD_PROPERTY(PropertyInfo(Variant::INT, "id"), "set_id", "get_id");

    ADD_PROPERTY(PropertyInfo(Variant::STRING, "card_name"), "set_card_name", "get_card_name");

    ADD_PROPERTY(PropertyInfo(Variant::STRING, "description"), "set_description", "get_description");

    ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "img", PROPERTY_HINT_RESOURCE_TYPE, "Texture2D"),
    "set_img",
    "get_img"
);

   ClassDB::bind_method(D_METHOD("set_archetypes", "archetypes"), &CardData::set_archetypes);
    ClassDB::bind_method(D_METHOD("get_archetypes"), &CardData::get_archetypes);

    ADD_PROPERTY(
        PropertyInfo(Variant::PACKED_STRING_ARRAY, "archetypes"),
        "set_archetypes",
        "get_archetypes"
    );

//     ClassDB::bind_method(D_METHOD("set_can_activate_effect", "value"), &CardData::set_can_activate_effect);
// ClassDB::bind_method(D_METHOD("get_can_activate_effect"), &CardData::get_can_activate_effect);
// ClassDB::bind_method(D_METHOD("set_is_negated", "value"), &CardData::set_is_negated);
// ClassDB::bind_method(D_METHOD("get_is_negated"), &CardData::get_is_negated);

};
// void CardData::set_is_negated(bool v) {
//     is_negated = v;
// }

// bool CardData::get_is_negated() const {
//     return is_negated;
// }
  void CardData::set_id(int p_id){

id=p_id;
  };
    int CardData::get_id() const{
    return id;
    }

    void CardData::set_card_name(const String& p_name){
card_name=p_name;
    };
    String CardData::get_card_name() const{
        return card_name;
    };

    void CardData::set_description(const String& p_desc){
description=p_desc;

    };
    String CardData::get_description() const{
        return description;
    };

    void CardData::set_img(const Ref<Texture2D>& p_img) {
    img = p_img;
}

Ref<Texture2D> CardData::get_img() const {
    return img;
}

   
    void CardData::set_archetypes(PackedStringArray p_archetypes) {
    archetypes = p_archetypes;
}

PackedStringArray CardData::get_archetypes() const {
    return archetypes;
}

// void CardData::set_can_activate_effect(bool v) {
//     can_activate_effect = v;
// }

// bool CardData::get_can_activate_effect() const {
//     return can_activate_effect;
// }