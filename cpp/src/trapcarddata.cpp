#include "trapcarddata.h"

void TrapCard::_bind_methods(){

        
    ClassDB::bind_method(D_METHOD("set_type", "type"), &TrapCard::set_type);
    ClassDB::bind_method(D_METHOD("get_type"), &TrapCard::get_type);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::INT,
            "type",
            PROPERTY_HINT_ENUM,
            " NORMAL,CONTINUOUS,COUNTER"
        ),
        "set_type",
        "get_type"
    );
};
 void TrapCard::set_type(int p_t){
    type=p_t;
 } ;

    int TrapCard::get_type() const{

        return type;
    } ;