#pragma once
#include <unordered_map>
#include <functional>
#include <any>

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

class Card;
class GameController;
class GameLogic;
class GameEvent;

//--------------------------------
// TrackData (NON-TEMPLATE)
//--------------------------------
struct TrackData {
    std::any value;

    std::function<void(
    Card*,
    GameEvent*,
    GameController*,
    GameLogic*,
    std::any&
    )> updater;
};

//--------------------------------
// TrackerManager
//--------------------------------
class TrackerManager : public Node {
    GDCLASS(TrackerManager, Node);

private:
    static TrackerManager* singleton;
using TrackerFunc = std::function<void(
    Card*,
    GameEvent*,
    GameController*,
    GameLogic*,
    std::any&
)>;


protected:
    static void _bind_methods();

public:
    TrackerManager();
    ~TrackerManager();

    static TrackerManager* get_singleton();
    void _ready();

    //--------------------------------
    // STORAGE (PER CARD)
    //--------------------------------
    static std::unordered_map< Card*,
        std::unordered_map<StringName, TrackData>
    > trackers;
static std::unordered_map<StringName, TrackerFunc> tracker_funcs;
    //--------------------------------
    // METHODS
    //--------------------------------
    static void register_tracker(
        Card* card,
        const StringName& name,
        std::any initial_value,
        TrackerFunc updater
    );

 static void update_all_trackers(
    std::vector<GameEvent*> event_queue,
    GameController* controller,
    GameLogic* logic
);


 void register_operation(StringName name, TrackerFunc func);
    template<typename T>
    static T get(Card* card, const StringName& name) {
        auto card_it = trackers.find(card);
        if (card_it == trackers.end()) return T{};

        auto it = card_it->second.find(name);
        if (it == card_it->second.end()) return T{};

        try {
            return std::any_cast<T>(it->second.value);
        } catch (...) {
            return T{};
        }
    }

    template<typename T>
    static void set(Card* card, const StringName& name, T value) {
        trackers[card][name].value = value;
    }

    static void reset(
        Card* card,
        const StringName& name,
        std::any value = std::any{}
    );

    static void clear_card(Card* card);

 
};