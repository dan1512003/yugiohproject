#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <unordered_map>
#include <godot_cpp/classes/tween.hpp>
#include <godot_cpp/classes/property_tweener.hpp>
#include <godot_cpp/core/math.hpp>
#include <functional>
#include <godot_cpp/classes/sprite2d.hpp>
#include "gameevent.h"

using namespace godot;
 
class GameController;
class Zone;
class Field;
class GameLogic;
class OperationManager : public Node {
    GDCLASS(OperationManager, Node);

public:

   

  using OperationFunc = std::function<void(
    std::vector<GameEvent*> ,
    Card*,
    GameController*,
    GameLogic*
)>;

private:
   std::unordered_map<StringName, OperationFunc> operations;

    static OperationManager* singleton;
std::vector<Node*> list_select;
protected:
    static void _bind_methods();

public:
    OperationManager();
    ~OperationManager();

    static OperationManager* get_singleton();

    void register_operation(StringName name, OperationFunc func);
    std::vector<std::function<void()>> pending_ops;
    void execute(
    StringName name,
    std::vector<GameEvent*>  event,
    Card* card,
    GameController* controller,
    GameLogic* gamelogic
);
};