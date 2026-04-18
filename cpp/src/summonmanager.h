#pragma once
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <unordered_map>
#include <godot_cpp/classes/tween.hpp>
#include <godot_cpp/classes/property_tweener.hpp>
#include <godot_cpp/core/math.hpp>
#include <functional>
#include "gameevent.h"
using namespace godot;

   enum class TypeSummon {
    NONE     = 0,
    NORMAL   =1,
    SPECIAL  =2,
    XYZ      = 3,
    SYNCHRO  = 4,
    };

class GameController;
class Zone;
class Field;
class GameLogic;
class SummonManager : public Node {
    GDCLASS(SummonManager, Node);

public:
 
    using SummonFunc = std::function<void(StringName, std::vector<GameEvent*>, Card*, GameController*,GameLogic*)>;

private:
    std::unordered_map<TypeSummon, SummonFunc> summons;
    static SummonManager* singleton;

std::vector<Node*> list_select;
protected:
    static void _bind_methods();

public:
    SummonManager();
    ~SummonManager();

    static SummonManager* get_singleton();
 
    void execute(TypeSummon type, StringName name,std::vector<GameEvent*> event, Card* card, GameController* controller,GameLogic* gamelogic);
};






