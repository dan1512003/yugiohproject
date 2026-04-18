#include "summon.h"


void Summon::_bind_methods()
{
  
     // ===== condition_type =====
    ClassDB::bind_method(D_METHOD("set_condition_type", "type"), &Summon::set_condition_type);
    ClassDB::bind_method(D_METHOD("get_condition_type"), &Summon::get_condition_type);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::STRING_NAME,
            "condition_type"
        ),
        "set_condition_type",
        "get_condition_type"
    );

    // ===== summon_type =====
    ClassDB::bind_method(D_METHOD("set_summon_type", "type"), &Summon::set_summon_type);
    ClassDB::bind_method(D_METHOD("get_summon_type"), &Summon::get_summon_type);

ADD_PROPERTY(
    PropertyInfo(
        Variant::INT,
        "summon_type",
        PROPERTY_HINT_ENUM,
        "NONE,NORMAL,SPECIAL,XYZ,SYNCHRO"
    ),
    "set_summon_type",
    "get_summon_type"
);

  // operation_type
    ClassDB::bind_method(D_METHOD("set_operation_type", "op"), &Summon::set_operation_type);
    ClassDB::bind_method(D_METHOD("get_operation_type"), &Summon::get_operation_type);

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING_NAME, "operation_type"),
        "set_operation_type",
        "get_operation_type"
    );
 
}

void Summon::set_condition_type(StringName  p_mask) {
        condition_type = p_mask;
    }

    StringName  Summon::get_condition_type() const {
        return condition_type;
    }

     void Summon::set_summon_type(int p_mask) {
        summon_type = p_mask;
    }

    int Summon::get_summon_type() const {
        return summon_type;
    }
void Summon::set_operation_type(StringName p_op) {
    operation_type = p_op;
}

StringName Summon::get_operation_type() const {
    return operation_type;
}