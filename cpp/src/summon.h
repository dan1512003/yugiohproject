
#pragma once
#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/core/class_db.hpp>
#include "summonmanager.h"
#include "eventlistener.h"
#include "conditionmanager.h"

using namespace godot;



class Summon :  public IEventListener {
    GDCLASS(Summon, IEventListener );

private:


    StringName condition_type;
    StringName operation_type;
    int summon_type;

protected:
    static void _bind_methods();

public:

   
    void set_summon_type(int p_type) ;

    int  get_summon_type() const ;
     
    void set_condition_type(StringName p_mask) ;

    StringName get_condition_type() const ;

   //  operation type (mới)
    void set_operation_type(StringName p_op);
    StringName get_operation_type() const;
   
};

