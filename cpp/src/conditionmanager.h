#pragma once

#include "gameevent.h"
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <unordered_map>
#include <functional>

using namespace godot;

class Card;
class GameController;

class ConditionManager : public Node {
    GDCLASS(ConditionManager, Node);

public:
    using ConditionFunc = std::function<bool(std::vector<GameEvent*> , Card*, GameController*)>;

private:
    std::unordered_map<StringName, ConditionFunc> conditions;

    static ConditionManager* singleton;

protected:
    static void _bind_methods();

public:
    ConditionManager();
    ~ConditionManager();

    static ConditionManager* get_singleton();

    void register_condition(StringName name, ConditionFunc func);
std::vector<std::function<void()>> pending_con;
    bool check(StringName type, std::vector<GameEvent*> , Card* card, GameController* controller);
};