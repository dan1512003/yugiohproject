#pragma once
#include "carddata.h"
#include "effect.h"
#include "summon.h"
#include "enums.h"
using namespace godot;




class SpellCard : public CardData {
    GDCLASS(SpellCard, CardData);

public:

protected:
    static void _bind_methods();

private:
    int type = 0;
 
public:
     void set_type(int p_t) ;

    int get_type() const ;


};