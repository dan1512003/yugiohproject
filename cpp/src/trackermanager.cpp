#include "trackermanager.h"

//--------------------------------
// STATIC
//--------------------------------
TrackerManager* TrackerManager::singleton = nullptr;

std::unordered_map<
    Card*,
    std::unordered_map<StringName, TrackData>
> TrackerManager::trackers;

std::unordered_map<godot::StringName, std::function<void(Card*, GameEvent*, GameController*, GameLogic*, std::any&)>> TrackerManager::tracker_funcs;
//--------------------------------
// CONSTRUCTOR / DESTRUCTOR
//--------------------------------
TrackerManager::TrackerManager() {
    singleton = this;
}

TrackerManager::~TrackerManager() {
    if (singleton == this)
        singleton = nullptr;
}

//--------------------------------
// SINGLETON
//--------------------------------
TrackerManager* TrackerManager::get_singleton() {
    return singleton;
}

//--------------------------------
// BIND
//--------------------------------
void TrackerManager::_bind_methods() {
}

//--------------------------------
// READY
//--------------------------------
// void TrackerManager::_ready() {

//     Card* dummy = nullptr;

//     register_tracker(
//         dummy,
//         "summon_count",
//         0,
//         [](GameEvent*, Card*, GameController*, GameLogic*, std::any& v) {
//             int& value = std::any_cast<int&>(v);
//             value++;
//         }
//     );
// }

//--------------------------------
// REGISTER
//--------------------------------
void TrackerManager::register_tracker(
    Card* card,
    const StringName& name,
    std::any initial_value,
    TrackerFunc updater 
) {
    trackers[card][name] = TrackData{ initial_value, updater };
}

//--------------------------------
// UPDATE
//--------------------------------
void TrackerManager::update_all_trackers(
    std::vector<GameEvent*> event_queue,
    GameController* controller,
    GameLogic* logic
) {
    for (GameEvent* e : event_queue) {  // Lặp qua từng event
        if (!e) continue;

        for (auto& card_pair : trackers) {
            Card* card = card_pair.first;
            auto& inner_map = card_pair.second;

            for (auto& tracker_pair : inner_map) {
                TrackData& data = tracker_pair.second;

                if (data.updater) {
                    // Gọi updater với event hiện tại
                    data.updater(card, e, controller, logic, data.value);
                }
            }
        }
    }
}
//--------------------------------
// RESET
//--------------------------------
void TrackerManager::reset(
    Card* card,
    const StringName& name,
    std::any value
) {
    trackers[card][name].value = value;
}

void TrackerManager::register_operation(StringName name, TrackerFunc func) {
    tracker_funcs[name] = func;
}
//--------------------------------
// CLEAR CARD
//--------------------------------
void TrackerManager::clear_card(Card* card) {
    trackers.erase(card);
}

void TrackerManager::_ready() {
    // TODO: implement
}
//--------------------------------
// CUSTOM
//--------------------------------
