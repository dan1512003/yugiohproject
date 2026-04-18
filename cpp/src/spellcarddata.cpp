#include "spellcarddata.h"
    void SpellCard::_bind_methods(){
            ClassDB::bind_method(D_METHOD("set_type", "type"), &SpellCard::set_type);
    ClassDB::bind_method(D_METHOD("get_type"), &SpellCard::get_type);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::INT,
            "type",
            PROPERTY_HINT_ENUM,
            "NORMAL,CONTINUOUS,EQUIP, FIELD,QUICK,RITUAL"
        ),
        "set_type",
        "get_type"
    );
    };
    void SpellCard::set_type(int p_t){
        type =p_t;
    } ;

    int SpellCard::get_type() const {
        return type;
    };