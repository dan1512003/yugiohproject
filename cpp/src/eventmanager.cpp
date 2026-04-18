#include "eventmanager.h"
#include "gameevent.h"
#include "gamecontroller.h"
#include "gamelogic.h"
#include "card.h"
#include "player.h"
#include "effect.h"
#include "operationmanager.h"
#include "conditionmanager.h"
#include "trackermanager.h"
#include <algorithm>
#include "effectmanager.h"
#include "uicontroller.h"
#include "uiconfirm.h"
#include "gameaction.h"

using namespace godot;

EventManager* EventManager::singleton = nullptr;

//--------------------------------
// CONSTRUCTOR / DESTRUCTOR
//--------------------------------
EventManager::EventManager() {
    singleton = this;
      chaincontex = new ChainContext();
}

EventManager::~EventManager() {
    if (singleton == this)
        singleton = nullptr;

          if (chaincontex) {
        chaincontex = nullptr;
    }
}

EventManager* EventManager::get_singleton()
{
    return singleton;
}

//--------------------------------
// BIND METHODS
//--------------------------------
void EventManager::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("add_listener", "card", "effect"), &EventManager::add_listener);
    ClassDB::bind_method(D_METHOD("remove_listener", "card", "effect"), &EventManager::remove_listener);
    // ClassDB::bind_method(D_METHOD("dispatch", "event"), &EventManager::dispatch);


     //--------------------------------
    // NODE CHAIN (Prefab)
    //--------------------------------
    ClassDB::bind_method(
        D_METHOD("set_node_chain", "scene"),
        &EventManager::set_node_chain
    );

    ClassDB::bind_method(
        D_METHOD("get_node_chain"),
        &EventManager::get_node_chain
    );

    ADD_PROPERTY(
        PropertyInfo(
            Variant::OBJECT,
            "node_chain",
            PROPERTY_HINT_RESOURCE_TYPE,
            "PackedScene"
        ),
        "set_node_chain",
        "get_node_chain"
    );

}

//--------------------------------
// ADD LISTENER
//--------------------------------
void EventManager::add_listener(Card* card, Effect* effect)
{
    if (!card || !effect)
        return;

    //--------------------------------
    // mỗi card chỉ có 1 effect
    //--------------------------------
    listeners[card] = effect;
}

//--------------------------------
// REMOVE LISTENER
//--------------------------------
void EventManager::remove_listener(Card* card, Effect* effect)
{
    if (!card || !effect)
        return;

    auto it = listeners.find(card);
    if (it == listeners.end())
        return;

    if (it->second == effect)
    {
        listeners.erase(it);
    }
}

//--------------------------------
// DISPATCH EVENT → BUILD CHAIN
//--------------------------------
void EventManager::dispatch_trigger(
    std::vector<GameEvent*> event_queue,
    GameController* controller,
    GameLogic* logic)
{
    //--------------------------------
    // INIT
    //--------------------------------
  
    trigger_events.clear();
    chaincontex->event_queue.clear();
    chaincontex->event_queue=event_queue;

          auto triggers = collect_triggers(event_queue, controller, logic);

            if (!triggers.empty())
            {
                build_chain_triggers(triggers, controller, logic);
            }
            else
            {
                dispatch_responses(ChainStartType::START_FROM_EVENT,event_queue, controller, logic);
            }
}


   void EventManager::dispatch_update(
  std::vector<GameEvent*> event_queue,
        GameController* gamecontroller,
        GameLogic* gamelogic

   ){
    bool changed = true;
    int guard = 0;


    while (changed && guard < 20) {

        size_t before = chaincontex->event_queue.size();

               //--------------------------------
        // 1. UPDATE SPA
        //--------------------------------
        EffectManager::get_singleton()->update(gamecontroller->get_all_cards());
        //--------------------------------
        // 2. REGISTER CONTINUOUS
        //--------------------------------
        register_continuous_static(event_queue, gamecontroller, gamelogic);

        //--------------------------------
        // 3. RECALCULATE
        //--------------------------------
        EffectManager::get_singleton()->apply_all(gamecontroller->get_all_cards());



        //--------------------------------
        // 4. APPLY CONTINUOUS event
        //--------------------------------
          TrackerManager::update_all_trackers(event_queue, gamecontroller, gamelogic);
         apply_continuous_action(event_queue, gamecontroller, gamelogic);

       
       


        //--------------------------------
        // 5. CHECK nếu có event mới
        //--------------------------------
        changed = (chaincontex->event_queue.size() > before);

        //--------------------------------
        // 6. nếu có → xử lý tiếp
        //--------------------------------
        if (changed) {
            event_queue = chaincontex->event_queue;
          chaincontex->event_queue.clear();
        }

        guard++;
    }

   }
  void EventManager::dispatch_responses(
    ChainStartType type,
    std::vector<GameEvent*> event_queue,
    GameController* gamecontroller,
    GameLogic* gamelogic
){
    // stop condition
    if (chaincontex->pass >= 2) {
        resolve_chain(gamecontroller, gamelogic);
        return;
    }

    all_responses.clear();

    // luôn collect từ event hiện tại
  

    if (type == ChainStartType::START_FROM_EVENT)
    {
          collect_responses(event_queue, gamecontroller, gamelogic);
 
       
    }
    else
    {
        // collect thêm từ chain context
        collect_responses(chaincontex->event_queue, gamecontroller, gamelogic);
        collect_responses(event_queue, gamecontroller, gamelogic);
     
    }

   build_chain_responses(type,event_queue,all_responses, gamecontroller, gamelogic);
    // không có response → tăng pass
    chaincontex->pass++;

   

    dispatch_responses(type, event_queue, gamecontroller, gamelogic);
}
  void  EventManager:: apply_continuous_action(
 std::vector<GameEvent*> event_queue,
    GameController* gamecontroller,
    GameLogic* gamelogic

     ){

        std::vector<std::pair<Card*, Effect*>> continuous_static_effects;

     for (auto& pair : listeners)
        {
            Card* card = pair.first;
            Effect* effect = pair.second;

            if (!card || !effect) continue;
        if ((effect->get_effect_type_enum() == EffectType::CONTINUOUS && 
        effect->get_continuous_type_enum() ==ContinuousType::CONTINUOUS_EVENT))
{
    // nếu bạn có condition thì check
    if (!ConditionManager::get_singleton()->check(
            effect->get_p_effect(),
            event_queue,
            card,
            gamecontroller))
        continue;

    continuous_static_effects.emplace_back(card, effect);
    continue;
}
        }


          for (auto& [card, effect] :continuous_static_effects)
    {
        for (GameEvent* event : event_queue)
        {
            OperationManager::get_singleton()->execute(
                effect->get_p_effect(),
                event_queue,
                card,
                gamecontroller,
                gamelogic
            );
        }
    }
     };
void EventManager::register_continuous_static(
      std::vector<GameEvent*> event_queue,
    GameController* gamecontroller,
    GameLogic* gamelogic){
//--------------------------------
// CONTINUOUS STATIC
//--------------------------------
std::vector<std::pair<Card*, Effect*>> continuous_static_effects;

  for (auto& pair : listeners)
        {
            Card* card = pair.first;
            Effect* effect = pair.second;

            if (!card || !effect) continue;
        if (effect->get_effect_type_enum() == EffectType::CONTINUOUS && 
        effect->get_continuous_type_enum() ==ContinuousType::CONTINUOUS_STATIC)
{
    // nếu bạn có condition thì check
    if (!ConditionManager::get_singleton()->check(
           effect->get_p_effect(),
            event_queue,
            card,
            gamecontroller))
        continue;

    continuous_static_effects.emplace_back(card, effect);
    continue;
}
        }


          for (auto& [card, effect] :continuous_static_effects)
    {
         OperationManager::get_singleton()->execute(
                effect->get_p_effect(),
                event_queue,
                card,
                gamecontroller,
                gamelogic
            );
    }

    }



//--------------------------------
// COLLECT TRIGGERS
//--------------------------------
 std::vector<ChainEntry> EventManager::collect_triggers(
    const std::vector<GameEvent*> event_queue,
    GameController* controller,
    GameLogic* logic)
{


    //--------------------------------
    // GROUPS
    //--------------------------------
    std::vector<ChainEntry> trigger;

    //--------------------------------
    // 1. COLLECT + CLASSIFY
    //--------------------------------
  for (auto& pair : listeners)
        {
            Card* card = pair.first;
            Effect* effect = pair.second;

            if (!card || !effect) continue;

            //--------------------------------
            // ONLY TRIGGER
            //--------------------------------
            if (effect->get_effect_type_enum() != EffectType::TRIGGER)
                continue;

            //--------------------------------
            // CHECK CONDITION
            //--------------------------------
            if (!ConditionManager::get_singleton()->check(
                    effect->get_p_effect(),
                    event_queue,
                    card,
                    controller))
                continue;

            //--------------------------------
            // PUSH (THÊM EVENT)
            //--------------------------------
            trigger.push_back({card, effect,event_queue});
        }

    return trigger;
}

ChainContext* EventManager::get_chaincontext()
{
    return chaincontex;
}
void EventManager::build_chain_triggers(
    std::vector<ChainEntry> triggers,
    GameController* controller,
    GameLogic* logic)
{
    chaincontex->is_trigger=true;
    std::vector<ChainEntry> mandatory_turn_player;
    std::vector<ChainEntry> mandatory_opponent;

   

    //--------------------------------
    // CLASSIFY
    //--------------------------------
    for (auto entry : triggers)
    {
       

        Card* card = entry.card;
        Effect* effect = entry.effect;

        if (!card || !effect) continue;

        //--------------------------------
        // PLAYER
        //--------------------------------
        Player* player = nullptr;

        if (card->get_controller() == nullptr)
            player = card->get_player();
        else
            player = card->get_controller();

        if (!player) continue;

        bool is_turn_player = player->get_is_turn_player();

        //--------------------------------
        // TYPE
        //--------------------------------
        bool is_mandatory =
            (effect->get_trigger_type_enum() == TriggerType::TRIGGER_MANDATORY);

        //--------------------------------
        // CLASSIFY
        //--------------------------------
        if (is_mandatory)
        {
            if (is_turn_player)
                mandatory_turn_player.push_back(entry);
            else
                mandatory_opponent.push_back(entry);
        }
        else
        {
            if (is_turn_player)
                optional_turn_player.push_back(entry);
            else
                optional_opponent.push_back(entry);
        }
    }

    //--------------------------------
    // EXECUTE MANDATORY (TURN PLAYER)
    //--------------------------------
    if(mandatory_turn_player.empty() && mandatory_opponent.empty() ){
       
process_optional(ChainStartType::START_FROM_EVENT,chaincontex->event_queue, logic,controller);
    }
while (!mandatory_turn_player.empty())
{
    ChainEntry entry = mandatory_turn_player.front();
    mandatory_turn_player.erase(mandatory_turn_player.begin());

    Card* card = entry.card;
    Effect* effect = entry.effect;
    std::vector<GameEvent*>  event = entry.event;

    //--------------------------------
    // EXECUTE DIRECTLY (NO LOOP EVENT)
    //--------------------------------
    OperationManager::get_singleton()->execute(
        effect->get_p_effect(),
        event,
        card,
        controller,
        logic);

    //--------------------------------
    // FILTER REMAINING ENTRIES (OPTIONAL)
    //--------------------------------
    std::vector<ChainEntry> trigger_keep;

    for (auto e : mandatory_turn_player)
    {
        bool ok = ConditionManager::get_singleton()->check(
            e.effect->get_p_effect(),
            e.event,   
            e.card,
            controller);

        if (ok)
        {
            trigger_keep.push_back(e);
        }
    }

    mandatory_turn_player = trigger_keep;
}


while (!mandatory_opponent.empty())
{
    ChainEntry entry = mandatory_opponent.front();
    mandatory_opponent.erase(mandatory_opponent.begin());

    Card* card = entry.card;
    Effect* effect = entry.effect;
    std::vector<GameEvent*>  event = entry.event;

    //--------------------------------
    // EXECUTE DIRECTLY (NO LOOP EVENT)
    //--------------------------------
    OperationManager::get_singleton()->execute(
        effect->get_p_effect(),
        event,
        card,
        controller,
        logic);

    //--------------------------------
    // FILTER REMAINING ENTRIES
    //--------------------------------
    std::vector<ChainEntry> trigger_keep;

    for (auto e : mandatory_opponent)
    {
        bool ok = ConditionManager::get_singleton()->check(
            e.effect->get_p_effect(),
            e.event,
            e.card,
            controller);

        if (ok)
        {
            trigger_keep.push_back(e);
        }
    }

    mandatory_opponent = trigger_keep;
};
  


}
void EventManager::filter_optional_triggers(
    std::vector<ChainEntry>& source,
    GameController* controller
)
{
    std::vector<ChainEntry> keep;

    for (const ChainEntry& e : source)
    {
        if (!e.card || !e.effect )
    continue;

        bool ok = ConditionManager::get_singleton()->check(
            e.effect->get_p_effect(),
            e.event,
            e.card,
            controller
        );

        if (ok)
        {
            keep.push_back(e);
        }
    }

    source = keep;
}

void EventManager::process_optional(
   ChainStartType type,
          const std::vector<GameEvent*> event_queue,
    GameLogic* logic,
    GameController* controller
)
{
    //--------------------------------
    //FILTER TRƯỚC
    //--------------------------------
    filter_optional_triggers(optional_turn_player, controller);
    filter_optional_triggers(optional_opponent, controller);

    UIController* ui_controller = logic->get_ui_controller();
    if (!ui_controller)
    {
        print_line("UIController NULL");
        return;
    }

    //--------------------------------
    // GET UIConfirm
    //--------------------------------
    UIConfirm* ui = nullptr;

    TypedArray<NodePath> paths = ui_controller->get_ui_paths();

    for (int i = 0; i < paths.size(); i++)
    {
        Node* node = ui_controller->get_node_or_null(paths[i]);
        if (!node) continue;

        ui = Object::cast_to<UIConfirm>(node);
        if (ui) break;
    }

    if (!ui) return;

    //--------------------------------
    // TURN PLAYER
    //--------------------------------
    if (!optional_turn_player.empty())
    {
        chaincontex->is_trigger_optional_turn_player = true;

        handle_one_side(
            optional_turn_player,
            ui,
            controller,
            [this, ui, controller]()
            {
                if (!optional_opponent.empty())
                {
                    chaincontex->is_trigger_optional_turn_player = false;

                    handle_one_side(
                        optional_opponent,
                        ui,
                        controller,
                        nullptr
                    );
                }
            }
        );
    }
    //--------------------------------
    // OPPONENT
    //--------------------------------
    else if (!optional_opponent.empty())
    {
        chaincontex->is_trigger_optional_turn_player = false;

        handle_one_side(
            optional_opponent,
            ui,
            controller,
            nullptr
        );
    }
    //--------------------------------
    // NONE → RESET
    //--------------------------------
    else
    {
        chaincontex->is_trigger_optional_turn_player = false;
        chaincontex->is_trigger = false;
          dispatch_responses(type,event_queue, controller, logic);
        // resolve_chain(controller, logic);
    }
}
void EventManager::handle_one_side(
    std::vector<ChainEntry>& triggers,
    UIConfirm* ui,
    GameController* controller,
    std::function<void()> on_no 
)
{
    //--------------------------------
    // SELECT
    //--------------------------------
    for (const ChainEntry& entry : triggers)
    {
        if (!entry.valid || !entry.card) continue;
        entry.card->set_selected(true);
    }

    //--------------------------------
    // UI
    //--------------------------------
    ui->set_visible(true);

    ui->set_select_callback([this, &triggers, controller, ui, on_no](UIBase* base)
    {
        UIConfirm* confirm = Object::cast_to<UIConfirm>(base);
        if (!confirm) return;

        bool result = confirm->get_value_confirm();

        //--------------------------------
        // YES
        //--------------------------------
        if (result)
        {
            confirm->set_visible(false);

            for (ChainEntry& entry : triggers)
            {
                if (!entry.valid || !entry.card) continue;

                Card* c = entry.card;

                c->set_select_callback([controller](Card* clicked_card, Vector3 position)
                {
                    ActionSystem* action_system = ActionSystem::get_singleton();
                    if (!action_system)
                    {
                        UtilityFunctions::print("ACTION SYSTEM NULL");
                        return;
                    }

                    action_system->execute(controller, clicked_card, position);
                });
            }
        }
        //--------------------------------
        // NO
        //--------------------------------
        else
        {
            for (const ChainEntry& entry : triggers)
            {
                if (entry.card)
                    entry.card->set_selected(false);
            }

            triggers.clear();
            confirm->set_visible(false);

            //--------------------------------
            // 👉 CHUYỂN SANG BÊN KHÁC
            //--------------------------------
            if (on_no)
                on_no();
        }
    });
}
//--------------------------------
// COLLECT RESPONSES
//--------------------------------
void EventManager::collect_responses(
    const std::vector<GameEvent*> event_queue,
    GameController* controller,
    GameLogic* logic)
{
  


    //--------------------------------
    // lấy speed hiện tại
    //--------------------------------
    SpellSpeed current_speed =
        chaincontex->chain.back().effect->get_spell_speed_enum();

    //--------------------------------
    // duyệt listeners
    //--------------------------------
    for (auto& pair : listeners)
    {
        Card* card = pair.first;
        Effect* effect = pair.second;

        if (!card) continue;
        if (!effect) continue;
        if(card->get_controller()!=nullptr){
        if(card->get_controller()!=priority) continue;
        }else{
            if(card->get_player()!=priority) continue; 
        }
        //--------------------------------
        // lấy speed
        //--------------------------------
        SpellSpeed sp = effect->get_spell_speed_enum();

        if (sp == SpellSpeed::SPEED1)
            continue;

        if ((int)sp < (int)current_speed)
            continue;

        //--------------------------------
        // check condition
        //--------------------------------
        if (!ConditionManager::get_singleton()->check(
                    effect->get_p_effect(),
                    event_queue,
                    card,
                    controller))
                continue;

         auto it = std::find_if(all_responses.begin(), all_responses.end(),
    [&](const ChainEntry& entry)
    {
        return entry.card == card &&
               entry.effect == effect;
    });

if (it == all_responses.end())
{
    all_responses.emplace_back(ChainEntry{card, effect, event_queue});
}
    }

}



void EventManager::build_chain_responses(
    ChainStartType type,
      const std::vector<GameEvent*> event_queue,
    std::vector<ChainEntry> trigger,
    GameController* controller,
    GameLogic* logic){

UIController* ui_controller = logic->get_ui_controller();
    if (!ui_controller)
    {
        print_line("UIController NULL");
        return;
    }

    //--------------------------------
    // GET UIConfirm
    //--------------------------------
    UIConfirm* ui = nullptr;

    TypedArray<NodePath> paths = ui_controller->get_ui_paths();

    for (int i = 0; i < paths.size(); i++)
    {
        Node* node = ui_controller->get_node_or_null(paths[i]);
        if (!node) continue;

        ui = Object::cast_to<UIConfirm>(node);
        if (ui) break;
    }

    if (!ui) return;
 for (const ChainEntry& entry : trigger)
    {
        if (!entry.valid || !entry.card) continue;
        entry.card->set_selected(true);
    }

    //--------------------------------
    // UI
    //--------------------------------
    ui->set_visible(true);

    ui->set_select_callback([this, &trigger, controller,logic,ui,type,event_queue](UIBase* base)
    {
        UIConfirm* confirm = Object::cast_to<UIConfirm>(base);
        if (!confirm) return;

        bool result = confirm->get_value_confirm();

        //--------------------------------
        // YES
        //--------------------------------
        if (result)
        {
            confirm->set_visible(false);

            for (ChainEntry& entry : trigger)
            {
                if (!entry.valid || !entry.card) continue;

                Card* c = entry.card;

                c->set_select_callback([controller](Card* clicked_card, Vector3 position)
                {
                    ActionSystem* action_system = ActionSystem::get_singleton();
                    if (!action_system)
                    {
                        UtilityFunctions::print("ACTION SYSTEM NULL");
                        return;
                    }

                    action_system->execute(controller, clicked_card, position);
                });
            }
        }
        //--------------------------------
        // NO
        //--------------------------------
        else
        {
            for (const ChainEntry& entry : trigger)
            {
                if (entry.card)
                    entry.card->set_selected(false);
            }

            confirm->set_visible(false);
            chaincontex->pass++;
            dispatch_responses(type, event_queue,controller, logic);

         
        }
    });

    }

//--------------------------------
// RESOLVE CHAIN
//--------------------------------
void EventManager::resolve_chain(
    GameController* controller,
    GameLogic* logic)
{
 
    chaincontex->is_resolving=true;
    while (!chaincontex->chain.empty())
    {
        ChainLink link = chaincontex->chain.back();
        chaincontex->chain.pop_back();

        if (link.operation)
        {
            link.operation(
                link.events,
                link.owner,
                controller,
                logic
            );
        }
    }
 
    //--------------------------------
   
}


void EventManager::_ready()
{
  register_card_effects_track();
}

void EventManager::register_card_effects_track()
{
    for (auto& pair : listeners)
    {
        Card* c = pair.first;
        Effect* effect = pair.second;

        //--------------------------------
        // LẤY operation_type
        //--------------------------------
        StringName op = effect->get_p_effect();

        //--------------------------------
        // FIND TRACKER FUNC
        //--------------------------------
        auto it = TrackerManager::tracker_funcs.find(op);
        if (it == TrackerManager::tracker_funcs.end())
            continue;

        auto& tracker_func = it->second;

        //--------------------------------
        // TRÁNH REGISTER TRÙNG
        //--------------------------------
        if (TrackerManager::trackers[c].count(op))
            continue;

        //--------------------------------
        // REGISTER TRACKER
        //--------------------------------
        TrackerManager::register_tracker(
            c,
            op,
            0, 
           tracker_func
        );
    }
}

//--------------------------------
// NODE CHAIN
//--------------------------------
void EventManager::set_node_chain(const Ref<PackedScene>& p_scene) {
    node_chain = p_scene;
}

Ref<PackedScene> EventManager::get_node_chain() const {
    return node_chain;
}