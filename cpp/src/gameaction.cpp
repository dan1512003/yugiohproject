#include "gameaction.h"
#include "actionnode.h"
#include "gamecontroller.h"
#include "conditionmanager.h"
#include "gameevent.h"
#include "summonmanager.h"
#include "monstercarddata.h"
#include "uiselect.h"
#include "uibase.h"
#include "cardselect.h"
#include"gamelogic.h"
#include "uicontroller.h"
#include "operationmanager.h"
#include "eventmanager.h"
#include "uiconfirm.h"
#include "uiselecteffect.h"
#include "effectselect.h"
ActionSystem* ActionSystem::singleton = nullptr;

void ActionSystem::_bind_methods()
{
     //--------------------------------
    // SET / GET EFFECT SELECT (Prefab)
    //--------------------------------
    ClassDB::bind_method(
        D_METHOD("set_effect_select", "scene"),
        &ActionSystem::set_effect_select
    );

    ClassDB::bind_method(
        D_METHOD("get_effect_select"),
        &ActionSystem::get_effect_select
    );

    //--------------------------------
    // EXPOSE PROPERTY (EDITOR)
    //--------------------------------
    ADD_PROPERTY(
        PropertyInfo(
            Variant::OBJECT,
            "effect_select",
            PROPERTY_HINT_RESOURCE_TYPE,
            "PackedScene"
        ),
        "set_effect_select",
        "get_effect_select"
    );
}
ActionSystem::ActionSystem()
{
    singleton = this;

    
}

ActionSystem::~ActionSystem()
{
    if (singleton == this)
        singleton = nullptr;
}

ActionSystem* ActionSystem::get_singleton()
{
    return singleton;
}
void ActionSystem::set_effect_select(const Ref<PackedScene>& p_scene) {
    effect_select = p_scene;
}

Ref<PackedScene> ActionSystem::get_effect_select() const {
    return effect_select;
}
void ActionSystem::execute(GameController* gamecontroller, Node3D* node, Vector3 click_pos)
{
    auto chain = EventManager::get_singleton()->get_chaincontext();
if(chain->is_resolving)
return;
   if (!gamecontroller || !node)
    return;

Node3D* root = gamecontroller->get_action();
Ref<PackedScene> prefab = gamecontroller->get_action_prefab();

if (!root || !prefab.is_valid())
    return;

//--------------------------------
// clear child root
//--------------------------------
{
    Array children = root->get_children();
    for (int i = 0; i < children.size(); i++)
    {
        Node* child = Object::cast_to<Node>(children[i]);
        if (child)
            child->queue_free();
    }
}

//--------------------------------
// check card
//--------------------------------
Card* card = Object::cast_to<Card>(node);
if (card){

    //--------------------------------
// helper: spawn actions
//--------------------------------
auto spawn_actions = [&](std::vector<ActionType>& valid_actions,
                         std::function<void(ActionType)> callback_builder)
{
    if (valid_actions.empty())
    {
        root->set_visible(false);
        return;
    }

    root->set_global_position(click_pos);
    root->set_visible(true);

    float offset_x = 0.0f;
    float height_offset = 0.0f;

    // card height
    float card_height = 0.0f;
    Area3D* card_area = card->get_area();
    if (card_area && card_area->get_child_count() > 0)
    {
        CollisionShape3D* col = Object::cast_to<CollisionShape3D>(card_area->get_child(0));
        if (col)
        {
            Ref<BoxShape3D> shape = col->get_shape();
            if (shape.is_valid())
                card_height = shape->get_size().y;
        }
    }

    for (ActionType type : valid_actions)
    {
        Node* n = prefab->instantiate();
        ActionNode* action_node = Object::cast_to<ActionNode>(n);
        if (!action_node)
            continue;

        action_node->set_action_type((int)type);

        //--------------------------------
        // callback
        //--------------------------------
        action_node->set_select_callback(
            [card,root,callback_builder,type]()
            {
                root->set_visible(false);
                if (!card) return;
                callback_builder(type);
            }
        );

        root->add_child(action_node);

        //--------------------------------
        // spacing + label
        //--------------------------------
        float spacing = 0.6f;
        Area3D* area = action_node->get_area();

        if (area)
        {
            CollisionShape3D* col =
                Object::cast_to<CollisionShape3D>(
                    area->get_node_or_null("CollisionShape3D"));

            if (col)
            {
                Ref<BoxShape3D> shape = col->get_shape();
                if (shape.is_valid())
                {
                    spacing = shape->get_size().x;
                    height_offset = card_height + shape->get_size().y;
                }
            }

            Label3D* label =
                Object::cast_to<Label3D>(
                    area->get_node_or_null("Label3D"));

            if (label)
            {
                switch (type)
                {
                    case ActionType::SET: label->set_text("SET"); break;
                    case ActionType::TOATK: label->set_text("TO ATTACK"); break;
                    case ActionType::TODEF: label->set_text("TO DEFENSE"); break;
                    case ActionType::ATK: label->set_text("ATTACK"); break;
                    case ActionType::FLIP: label->set_text("FLIP"); break;
                    case ActionType::SUMMONNORMAL: label->set_text("SUMMON"); break;
                    case ActionType::SUMMONSPECIAL: label->set_text("SUMMON SPECIAL"); break;
                    case ActionType::ACTIVE: label->set_text("ACTIVE"); break;
                    default: label->set_text("UNKNOWN"); break;
                }
            }
        }

        //--------------------------------
        // position
        //--------------------------------
        action_node->set_position(Vector3(offset_x, height_offset, 0));
        offset_x += spacing;
    }
};

//--------------------------------
// condition manager
//--------------------------------
ConditionManager* cm = ConditionManager::get_singleton();
if (!cm) return;


std::vector<ActionType> valid_actions;


if (chain->is_trigger)
{
    valid_actions.push_back(ActionType::ACTIVE);

    spawn_actions(valid_actions, [&](ActionType type){
        if (type == ActionType::ACTIVE)
            handle_active_trigger(card, gamecontroller);
    });
}

//================================
// CASE 2: response window
//================================
else if (chain->is_response_window)
{
    valid_actions.push_back(ActionType::ACTIVE);

    spawn_actions(valid_actions, [&](ActionType type){
        if (type == ActionType::ACTIVE)
            handle_active_resolve(card, gamecontroller);
    });
}

//================================
// CASE 3: normal
//================================
else
{
    if (cm->check("set", {}, card, gamecontroller))
        valid_actions.push_back(ActionType::SET);

    if (cm->check("to_attack", {}, card, gamecontroller))
        valid_actions.push_back(ActionType::TOATK);

    if (cm->check("to_defense", {}, card, gamecontroller))
        valid_actions.push_back(ActionType::TODEF);

    if (cm->check("attack", {}, card, gamecontroller))
        valid_actions.push_back(ActionType::ATK);

    if (cm->check("flip", {}, card, gamecontroller))
        valid_actions.push_back(ActionType::FLIP);

    if (cm->check("summon_normal", {}, card, gamecontroller))
        valid_actions.push_back(ActionType::SUMMONNORMAL);

    if (gamecontroller->get_game_logic()->can_special_summon(card))
        valid_actions.push_back(ActionType::SUMMONSPECIAL);

    //--------------------------------
    // sort
    //--------------------------------
    std::sort(valid_actions.begin(), valid_actions.end(),
        [](ActionType a, ActionType b)
        {
            auto order = [](ActionType t)
            {
                switch (t)
                {
                    case ActionType::SET:
                    case ActionType::TOATK:
                    case ActionType::TODEF:
                    case ActionType::ATK:
                    case ActionType::FLIP: return 0;
                    case ActionType::SUMMONNORMAL: return 1;
                    case ActionType::ACTIVE: return 2;
                    case ActionType::SUMMONSPECIAL: return 3;
                }
                return 100;
            };
            return order(a) < order(b);
        });

    spawn_actions(valid_actions, [card,gamecontroller](ActionType type)
    {
        switch (type)
        {
            case ActionType::SET:
                gamecontroller->get_game_logic()->set(card);
                break;
            case ActionType::TOATK:
                gamecontroller->get_game_logic()->toAtk(card);
                break;
            case ActionType::TODEF:
                gamecontroller->get_game_logic()->toDef(card);
                break;
            case ActionType::ATK:
                gamecontroller->get_game_logic()->attack(card);
                break;
            case ActionType::FLIP:
                gamecontroller->get_game_logic()->flipCard(card);
                break;
            case ActionType::SUMMONNORMAL:
            {

   const CardStats& s = card->get_stats().current;

UtilityFunctions::print("=== CARD STATS ===");
UtilityFunctions::print("ATK: ", s.atk);
UtilityFunctions::print("DEF: ", s.def);
UtilityFunctions::print("LEVEL: ", s.level);
UtilityFunctions::print("RACE: ", (int)s.race);
UtilityFunctions::print("ATTRIBUTE: ", (int)s.attribute);

if (s.card_data.is_valid()) {
    UtilityFunctions::print("CARD NAME: ", s.card_data->get_card_name());
} else {
    UtilityFunctions::print("CARD DATA: NULL");
}
 SummonManager::get_singleton()->execute(
            TypeSummon::NORMAL,
            "",
            std::vector<GameEvent*>{},
            card,
            gamecontroller,
            gamecontroller->get_game_logic()
        );

            }
            break;
            default: break;
        }
    });
}
  
}



// if zone (multiple cards)

Zone* zone = Object::cast_to<Zone>(node);
if (zone)
{
    print_line("===> Zone OK");

    auto is_valid_zone = [](ZoneType t)
    {
        return t == ZoneType::DECK ||
               t == ZoneType::GRAVEYARD ||
               t == ZoneType::BANISHED ||
               t == ZoneType::EXTRA_DECK;
    };

    print_line("Zone type: " + itos((int)zone->get_zone_type_enum()));

    if (!is_valid_zone(zone->get_zone_type_enum()))
    {
        print_line("Zone NOT valid -> return");
        return;
    }

    print_line("Zone VALID");

auto spawn_actions = [&]( std::map<ActionType, std::vector<Card*>> action_cards,
                         std::function<void(ActionType,std::vector<Card*>)> callback_builder){

 //--------------------------------
    std::vector<ActionType> valid_actions;

    for (auto& pair : action_cards)
    {
        print_line("Action found: " + itos((int)pair.first) + " | cards: " + itos(pair.second.size()));
        valid_actions.push_back(pair.first);
    }

    //--------------------------------
    auto order = [](ActionType t)
    {
        switch (t)
        {
           

            case ActionType::ACTIVE:
                return 0;

            case ActionType::SUMMONSPECIAL:
                return 1;

            case ActionType::VIEW:
                return 2;
        }
        return 100;
    };

    std::sort(valid_actions.begin(), valid_actions.end(),
        [&](ActionType a, ActionType b)
        {
            return order(a) < order(b);
        }
    );

    print_line("Sorted actions: " + itos(valid_actions.size()));

    //--------------------------------
    root->set_global_position(click_pos);
    root->set_visible(true);
    print_line("Show UI");

    //--------------------------------
    float offset_x = 0.0f;

    Vector3 zone_global_pos = zone->get_global_transform().origin;
    print_line("Zone Y: " + rtos(zone_global_pos.y));

    float zone_height = 0.0f;
        float height_offset =  0.0f;
    Area3D* zone_area = zone->get_area();

    if (zone_area && zone_area->get_child_count() > 0)
    {
        print_line("Zone area OK");

        CollisionShape3D* col = Object::cast_to<CollisionShape3D>(zone_area->get_child(0));
        if (col)
        {
            Ref<BoxShape3D> shape = col->get_shape();
            if (shape.is_valid())
            {
                zone_height = shape->get_size().y;
                print_line("Zone height: " + rtos(zone_height));
            }
        }
    }
    else
    {
        print_line("Zone area NULL");
    }


    print_line("Height offset: " + rtos(height_offset));

    for (ActionType type : valid_actions)
    {
        print_line("Spawn action: " + itos((int)type));

        Node* n = prefab->instantiate();
        ActionNode* action_node = Object::cast_to<ActionNode>(n);

        if (!action_node)
        {
            print_line("ActionNode NULL");
            continue;
        }

        action_node->set_action_type((int)type);

        std::vector<Card*> cards_copy = action_cards[type];
        print_line("Cards in action: " + itos(cards_copy.size()));

        action_node->set_select_callback(
            [this,type, cards_copy,zone,root,gamecontroller,callback_builder]()
            {
  callback_builder(type,cards_copy);
            }
        );

        root->add_child(action_node);

        Area3D* area = action_node->get_area();
        float spacing = 0.6f;

        if (area)
        {
            print_line("Area OK");

            CollisionShape3D* col = Object::cast_to<CollisionShape3D>(
                area->get_node_or_null("CollisionShape3D")
            );

            if (col)
            {
                Ref<BoxShape3D> shape = col->get_shape();
                if (shape.is_valid())
                {
                    spacing = shape->get_size().x;
             height_offset =   (zone_global_pos.y + zone_height + shape->get_size().y) - root->get_global_transform().origin.y;
                    print_line("Spacing: " + rtos(spacing));
                }
            }

            Label3D* label = Object::cast_to<Label3D>(
                area->get_node_or_null("Label3D")
            );

            if (label)
            {
                print_line("Set label");

                switch (action_node->get_action_type())
                {
                
                  case ActionType::ACTIVE: label->set_text("ACTIVE"); break;
                     case ActionType::SUMMONSPECIAL: label->set_text("SUMMON SPECIAL"); break;
                    case ActionType::VIEW: label->set_text("VIEW"); break;
                    default: label->set_text("UNKNOWN"); break;
                }
            }
        }
        else
        {
            print_line("Area NULL");
        }

           action_node->set_position(Vector3(offset_x,height_offset,0));
        print_line("Pos X: " + rtos(offset_x));

        offset_x += spacing;
};

                         };
 if(chain->is_trigger){


    
   std::vector<Card*> result = collect_cards_from_chain(
    get_current_trigger_vector(),
     zone
);

 
    //--------------------------------
    std::map<ActionType, std::vector<Card*>> action_cards;

    //--------------------------------
    const std::vector<Card*>& cards = zone->get_cards();
    print_line("Total cards: " + itos(cards.size()));

 if (result.size() > 1)
    {
        print_line("Enable ACTIVE with cards: " + itos(cards.size()));
        action_cards[ActionType::ACTIVE] = result;
    }

    //--------------------------------
    if (cards.size() > 1)
    {
        print_line("Enable VIEW with cards: " + itos(cards.size()));
        action_cards[ActionType::VIEW] = cards;
    }

    //--------------------------------
    if (action_cards.empty())
    {
        print_line("No action -> hide UI");
        root->set_visible(false);
        return;
    }

       spawn_actions(action_cards, [root,zone,gamecontroller,this](ActionType type,std::vector<Card*> cards_copy){


                print_line("CLICK action: " + itos((int)type));

                root->set_visible(false);

                if (cards_copy.empty())
                {
                    print_line("No cards in callback");
                    return;
                }

                switch (type)
                {
                 
                    case ActionType::ACTIVE: {
                         print_line("ACTIVE clicked");

    if (!zone)
    {
        print_line("Zone NULL in SUMMONSPECIAL");
        return;
    }

    // 🔥 LẤY GAMELOGIC
    GameLogic* gamelogic = gamecontroller->get_game_logic();
    if (!gamelogic)
    {
        print_line("GameLogic NULL");
        return;
    }

    // 🔥 LẤY UIController
    UIController* ui_controller = gamelogic->get_ui_controller();
    if (!ui_controller)
    {
        print_line("UIController NULL");
        return;
    }

    // 🔥 LẤY UISelect từ NodePath
    UISelect* uiselect = nullptr;

    TypedArray<NodePath> paths = ui_controller->get_ui_paths();

    for (int i = 0; i < paths.size(); i++)
    {
        Node* node = ui_controller->get_node_or_null(paths[i]);
        if (!node) continue;

        uiselect = Object::cast_to<UISelect>(node);
        if (uiselect) break;
    }

    if (!uiselect)
    {
        print_line("UISelect NOT FOUND in UIController");
        return;
    }

    // ===== PREFAB =====
    Ref<PackedScene> prefab = zone->get_prefab();
    if (prefab.is_null())
    {
        print_line("Prefab NULL");
        return;
    }

    if (cards_copy.empty())
    {
        print_line("Cards empty VIEW");
        return;
    }

    print_line("Open UISelect with: " + itos(cards_copy.size()));

    // 🔥 CALLBACK
    uiselect->set_select_callback(
        [this, cards_copy, prefab,gamecontroller,gamelogic](UIBase* base)
        {
               UISelect* ui = Object::cast_to<UISelect>(base);
            if (!ui) return;

open_card_select_ui(
            ui,
            cards_copy,
            prefab,
            gamecontroller,
            gamelogic,
           [this, gamecontroller,gamelogic,ui](CardSelect* card_select)
        {  UtilityFunctions::print("CARD SELECT CALLBACK");
 ui->set_visible(false);
Card* c= card_select->get_card();

if (!c || !gamecontroller) return ;

    handle_active_trigger(c,gamecontroller);

        }
        );
         
        }
    );

    // 🔥 TRIGGER
    uiselect->trigger_select();

    return;
                    }; break;

     case ActionType::VIEW:
{
    print_line("VIEW clicked");

    if (!zone)
    {
        print_line("Zone NULL in VIEW");
        return;
    }

    // 🔥 LẤY GAMELOGIC
    GameLogic* gamelogic = gamecontroller->get_game_logic();
    if (!gamelogic)
    {
        print_line("GameLogic NULL");
        return;
    }

    // 🔥 LẤY UIController
    UIController* ui_controller = gamelogic->get_ui_controller();
    if (!ui_controller)
    {
        print_line("UIController NULL");
        return;
    }

    // 🔥 LẤY UISelect từ NodePath
    UISelect* uiselect = nullptr;

    TypedArray<NodePath> paths = ui_controller->get_ui_paths();

    for (int i = 0; i < paths.size(); i++)
    {
        Node* node = ui_controller->get_node_or_null(paths[i]);
        if (!node) continue;

        uiselect = Object::cast_to<UISelect>(node);
        if (uiselect) break;
    }

    if (!uiselect)
    {
        print_line("UISelect NOT FOUND in UIController");
        return;
    }

    // ===== PREFAB =====
    Ref<PackedScene> prefab = zone->get_prefab();
    if (prefab.is_null())
    {
        print_line("Prefab NULL");
        return;
    }

    if (cards_copy.empty())
    {
        print_line("Cards empty VIEW");
        return;
    }

    print_line("Open UISelect with: " + itos(cards_copy.size()));

    // 🔥 CALLBACK
    uiselect->set_select_callback(
        [this, cards_copy, prefab, gamecontroller,gamelogic](UIBase* base)
        {
            UISelect* ui = Object::cast_to<UISelect>(base);
            if (!ui) return;

open_card_select_ui(
            ui,
            cards_copy,
            prefab,
            gamecontroller,
            gamelogic,
           [ gamecontroller,gamelogic,ui](CardSelect* card_select) { }
        );
        }
    );

    // 🔥 TRIGGER
    uiselect->trigger_select();

    return;
}

                    default:
                        print_line("UNKNOWN ACTION");
                        break;
                }
            

        
      
    });




    }else if(chain->is_response_window){
  
 
   std::vector<Card*> result = collect_cards_from_chain(
    EventManager::get_singleton()->all_responses,
     zone
);

    //--------------------------------
    std::map<ActionType, std::vector<Card*>> action_cards;

    //--------------------------------
    const std::vector<Card*>& cards = zone->get_cards();
    print_line("Total cards: " + itos(cards.size()));

 if (result.size() > 1)
    {
        print_line("Enable ACTIVE with cards: " + itos(cards.size()));
        action_cards[ActionType::ACTIVE] = result;
    }

    //--------------------------------
    if (cards.size() > 1)
    {
        print_line("Enable VIEW with cards: " + itos(cards.size()));
        action_cards[ActionType::VIEW] = cards;
    }

    //--------------------------------
    if (action_cards.empty())
    {
        print_line("No action -> hide UI");
        root->set_visible(false);
        return;
    }

       spawn_actions(action_cards, [root,zone,gamecontroller,this](ActionType type,std::vector<Card*> cards_copy){

            print_line("CLICK action: " + itos((int)type));

                root->set_visible(false);

                if (cards_copy.empty())
                {
                    print_line("No cards in callback");
                    return;
                }

                switch (type)
                {
                 
                    case ActionType::ACTIVE: {
                         print_line("ACTIVE clicked");

    if (!zone)
    {
        print_line("Zone NULL in SUMMONSPECIAL");
        return;
    }

    // 🔥 LẤY GAMELOGIC
    GameLogic* gamelogic = gamecontroller->get_game_logic();
    if (!gamelogic)
    {
        print_line("GameLogic NULL");
        return;
    }

    // 🔥 LẤY UIController
    UIController* ui_controller = gamelogic->get_ui_controller();
    if (!ui_controller)
    {
        print_line("UIController NULL");
        return;
    }

    // 🔥 LẤY UISelect từ NodePath
    UISelect* uiselect = nullptr;

    TypedArray<NodePath> paths = ui_controller->get_ui_paths();

    for (int i = 0; i < paths.size(); i++)
    {
        Node* node = ui_controller->get_node_or_null(paths[i]);
        if (!node) continue;

        uiselect = Object::cast_to<UISelect>(node);
        if (uiselect) break;
    }

    if (!uiselect)
    {
        print_line("UISelect NOT FOUND in UIController");
        return;
    }

    // ===== PREFAB =====
    Ref<PackedScene> prefab = zone->get_prefab();
    if (prefab.is_null())
    {
        print_line("Prefab NULL");
        return;
    }

    if (cards_copy.empty())
    {
        print_line("Cards empty VIEW");
        return;
    }

    print_line("Open UISelect with: " + itos(cards_copy.size()));

    // 🔥 CALLBACK
    uiselect->set_select_callback(
        [this, cards_copy, prefab,gamecontroller,gamelogic](UIBase* base)
        {
               UISelect* ui = Object::cast_to<UISelect>(base);
            if (!ui) return;
open_card_select_ui(
            ui,
            cards_copy,
            prefab,
            gamecontroller,
            gamelogic,
         [this, gamecontroller,gamelogic,ui](CardSelect* card_select)
        {  UtilityFunctions::print("CARD SELECT CALLBACK");
 ui->set_visible(false);
Card* c= card_select->get_card();

if (!c || !gamecontroller) return ;

  handle_active_resolve(c, gamecontroller);

        }
        );

         
        }
    );

    // 🔥 TRIGGER
    uiselect->trigger_select();

    return;
                    }; break;

     case ActionType::VIEW:
{
    print_line("VIEW clicked");

    if (!zone)
    {
        print_line("Zone NULL in VIEW");
        return;
    }

    // 🔥 LẤY GAMELOGIC
    GameLogic* gamelogic = gamecontroller->get_game_logic();
    if (!gamelogic)
    {
        print_line("GameLogic NULL");
        return;
    }

    // 🔥 LẤY UIController
    UIController* ui_controller = gamelogic->get_ui_controller();
    if (!ui_controller)
    {
        print_line("UIController NULL");
        return;
    }

    // 🔥 LẤY UISelect từ NodePath
    UISelect* uiselect = nullptr;

    TypedArray<NodePath> paths = ui_controller->get_ui_paths();

    for (int i = 0; i < paths.size(); i++)
    {
        Node* node = ui_controller->get_node_or_null(paths[i]);
        if (!node) continue;

        uiselect = Object::cast_to<UISelect>(node);
        if (uiselect) break;
    }

    if (!uiselect)
    {
        print_line("UISelect NOT FOUND in UIController");
        return;
    }

    // ===== PREFAB =====
    Ref<PackedScene> prefab = zone->get_prefab();
    if (prefab.is_null())
    {
        print_line("Prefab NULL");
        return;
    }

    if (cards_copy.empty())
    {
        print_line("Cards empty VIEW");
        return;
    }

    print_line("Open UISelect with: " + itos(cards_copy.size()));

    // 🔥 CALLBACK
    uiselect->set_select_callback(
        [ this,cards_copy, prefab,gamecontroller,gamelogic](UIBase* base)
        {
            UISelect* ui = Object::cast_to<UISelect>(base);
            if (!ui) return;

     
open_card_select_ui(
            ui,
            cards_copy,
            prefab,
            gamecontroller,
            gamelogic,
           [ gamecontroller,gamelogic,ui](CardSelect* card_select) { }
        );
        }
    );

    // 🔥 TRIGGER
    uiselect->trigger_select();

    return;
}

                    default:
                        print_line("UNKNOWN ACTION");
                        break;
                }

            
      
    });
  

    }
    else{
        
    ConditionManager* cm = ConditionManager::get_singleton();
    if (!cm)
    {
        print_line("ConditionManager NULL");
        return;
    }

    //--------------------------------
    std::map<ActionType, std::vector<Card*>> action_cards;

    //--------------------------------
    const std::vector<Card*>& cards = zone->get_cards();
    print_line("Total cards: " + itos(cards.size()));

    for (Card* c : cards)
    {
        if (!c)
        {
            print_line("Card NULL");
            continue;
        }

        print_line("Check card...");

       
if (  gamecontroller->get_game_logic()->can_special_summon(c))
{
    action_cards[ActionType::SUMMONSPECIAL].push_back(c);
}

    }

    //--------------------------------
    if (cards.size() > 1)
    {
        print_line("Enable VIEW with cards: " + itos(cards.size()));
        action_cards[ActionType::VIEW] = cards;
    }

    //--------------------------------
    if (action_cards.empty())
    {
        print_line("No action -> hide UI");
        root->set_visible(false);
        return;
    }

         spawn_actions(action_cards, [root,zone,gamecontroller,this](ActionType type,std::vector<Card*> cards_copy){
 print_line("CLICK action: " + itos((int)type));

                root->set_visible(false);

                if (cards_copy.empty())
                {
                    print_line("No cards in callback");
                    return;
                }

                switch (type)
                {
            
                    case ActionType::ACTIVE: print_line("ACTIVE"); break;
                    case ActionType::SUMMONSPECIAL: {
                         print_line("SUMMONSPECIAL clicked");

    if (!zone)
    {
        print_line("Zone NULL in SUMMONSPECIAL");
        return;
    }

    // LẤY GAMELOGIC
    GameLogic* gamelogic = gamecontroller->get_game_logic();
    if (!gamelogic)
    {
        print_line("GameLogic NULL");
        return;
    }

    // 🔥 LẤY UIController
    UIController* ui_controller = gamelogic->get_ui_controller();
    if (!ui_controller)
    {
        print_line("UIController NULL");
        return;
    }

    //  LẤY UISelect từ NodePath
    UISelect* uiselect = nullptr;

    TypedArray<NodePath> paths = ui_controller->get_ui_paths();

    for (int i = 0; i < paths.size(); i++)
    {
        Node* node = ui_controller->get_node_or_null(paths[i]);
        if (!node) continue;

        uiselect = Object::cast_to<UISelect>(node);
        if (uiselect) break;
    }

    if (!uiselect)
    {
        print_line("UISelect NOT FOUND in UIController");
        return;
    }

    // ===== PREFAB =====
    Ref<PackedScene> prefab = zone->get_prefab();
    if (prefab.is_null())
    {
        print_line("Prefab NULL");
        return;
    }

    if (cards_copy.empty())
    {
        print_line("Cards empty VIEW");
        return;
    }

    print_line("Open UISelect with: " + itos(cards_copy.size()));

    // CALLBACK
    uiselect->set_select_callback(
        [this, cards_copy, prefab,gamecontroller,gamelogic](UIBase* base)
        {

            
            UISelect* ui = Object::cast_to<UISelect>(base);
            if (!ui) return;
open_card_select_ui(
            ui,
            cards_copy,
            prefab,
            gamecontroller,
            gamelogic,
           [ gamecontroller,gamelogic,ui](CardSelect* card_select)
        {  UtilityFunctions::print("CARD SELECT CALLBACK");
 ui->set_visible(false);
Card* c= card_select->get_card();

if (!c || !gamecontroller) return ;

          const CardStats& stats = c->get_stats().current;
    //--------------------------------
    // CARD DATA
    //--------------------------------
    Ref<CardData> data =stats.card_data;
    if (data.is_null()) {
        print_line("CARD DATA NULL");
        return ;
    }

    MonsterCard* monster = Object::cast_to<MonsterCard>(data.ptr());
    if (!monster) {
        print_line("NOT MONSTER");
        return ;
    }

    OperationManager* cm = OperationManager::get_singleton();
    if (!cm) {
        print_line("ConditionManager NULL");
        return ;
    }

    Array summons = monster->get_summons();

    for (int i = 0; i < summons.size(); i++)
    {
        Ref<Summon> summon = summons[i];
        if (summon.is_null()) continue;

        int type = summon->get_summon_type();

        //  CHECK TYPE
        if (type == (int)TypeSummon::SPECIAL ||
            type == (int)TypeSummon::XYZ ||
            type == (int)TypeSummon::SYNCHRO)
        {
            StringName cond = summon->get_operation_type();

           cm->execute(cond, std::vector<GameEvent*>{}, c, gamecontroller,gamelogic);
        }
    }

        }
        );
            
        }
    );

    // 🔥 TRIGGER
    uiselect->trigger_select();

    return;
                    }; break;

     case ActionType::VIEW:
{
    print_line("VIEW clicked");

    if (!zone)
    {
        print_line("Zone NULL in VIEW");
        return;
    }

    // LẤY GAMELOGIC
    GameLogic* gamelogic = gamecontroller->get_game_logic();
    if (!gamelogic)
    {
        print_line("GameLogic NULL");
        return;
    }

    // LẤY UIController
    UIController* ui_controller = gamelogic->get_ui_controller();
    if (!ui_controller)
    {
        print_line("UIController NULL");
        return;
    }

    // LẤY UISelect từ NodePath
    UISelect* uiselect = nullptr;

    TypedArray<NodePath> paths = ui_controller->get_ui_paths();

    for (int i = 0; i < paths.size(); i++)
    {
        Node* node = ui_controller->get_node_or_null(paths[i]);
        if (!node) continue;

        uiselect = Object::cast_to<UISelect>(node);
        if (uiselect) break;
    }

    if (!uiselect)
    {
        print_line("UISelect NOT FOUND in UIController");
        return;
    }

    // ===== PREFAB =====
    Ref<PackedScene> prefab = zone->get_prefab();
    if (prefab.is_null())
    {
        print_line("Prefab NULL");
        return;
    }

    if (cards_copy.empty())
    {
        print_line("Cards empty VIEW");
        return;
    }

    print_line("Open UISelect with: " + itos(cards_copy.size()));

    //  CALLBACK
    uiselect->set_select_callback(
        [ this,cards_copy, prefab,  gamecontroller, gamelogic](UIBase* base)
        {
            UISelect* ui = Object::cast_to<UISelect>(base);
            if (!ui) return;

open_card_select_ui(
    ui,
    cards_copy,
    prefab,
    gamecontroller,
     gamelogic,
     nullptr
);
        }
    );

    //  TRIGGER
    uiselect->trigger_select();

    return;
}

                    default:
                        print_line("UNKNOWN ACTION");
                        break;
                }
            
      
    });
   

    }
}

    
}
//có thể tạo trong class logic
std::vector<ChainEntry>& ActionSystem::get_current_trigger_vector()
{
    auto* em = EventManager::get_singleton();
    auto* ctx = em->get_chaincontext();

    return ctx->is_trigger_optional_turn_player
        ? em->optional_turn_player
        : em->optional_opponent;
}




std::vector<ChainEntry> ActionSystem::collect_entries(Card* card)
{
    std::vector<ChainEntry> result;

    auto& vec = get_current_trigger_vector();

    for (const ChainEntry& entry : vec)
    {
        if (!entry.valid || !entry.card) continue;

        

        if (entry.card == card)
            result.push_back(entry);
    }

    return result;
}


void   ActionSystem::execute_entry_response(
    const ChainEntry& entry,
    GameController* gamecontroller
){
     auto& vec =   EventManager::get_singleton()->all_responses;

    for (const ChainEntry& entry : vec)
    {
        if (!entry.valid || !entry.card) continue;

        entry.card->set_selected(false);
    }
OperationManager::get_singleton()->execute(
        entry.effect->get_p_effect(),
        entry.event,
        entry.card,
        gamecontroller,
        gamecontroller->get_game_logic()
    );
 

}
void  ActionSystem::execute_entry_trigger(
    const ChainEntry& entry,
    GameController* gamecontroller
)
{
     auto& vec = get_current_trigger_vector();

    for (const ChainEntry& entry : vec)
    {
        if (!entry.valid || !entry.card) continue;

        entry.card->set_selected(false);
    }
    OperationManager::get_singleton()->execute(
        entry.effect->get_p_effect(),
        entry.event,
        entry.card,
        gamecontroller,
        gamecontroller->get_game_logic()
    );


    for (auto it = vec.begin(); it != vec.end(); )
    {
        if (it->card == entry.card &&
            it->effect == entry.effect &&
            it->event == entry.event)
        {
            it = vec.erase(it);
            break;
        }
        else ++it;
    }

    // EventManager::get_singleton()->process_optional(
    //     gamecontroller->get_game_logic(),
    //     gamecontroller
    // );
}


void ActionSystem::show_effect_select_ui(
    const std::vector<ChainEntry>& entries,
    GameController* gamecontroller
)
{
    UIController* ui_controller =
        gamecontroller->get_game_logic()->get_ui_controller();

    if (!ui_controller) return;

    UISelectEffect* ui = nullptr;

    TypedArray<NodePath> paths = ui_controller->get_ui_paths();

    for (int i = 0; i < paths.size(); i++)
    {
        Node* node = ui_controller->get_node_or_null(paths[i]);
        if (!node) continue;

        ui = Object::cast_to<UISelectEffect>(node);
        if (ui) break;
    }

    if (!ui) return;

    Control* list = ui->get_list_effect();
    if (!list) return;

    int index = 0;

    for (const ChainEntry& entry : entries)
    {
        if (!entry.valid || !entry.card || !entry.effect) continue;

        Node* node = effect_select->instantiate();
        EffectSelect* item = Object::cast_to<EffectSelect>(node);
        if (!item) continue;

        item->set_card(entry.card);
        item->set_effect(entry.effect);

        if (Label* label = item->get_label())
            label->set_text(entry.effect->get_name_effect());

        item->set_position(Vector2(20, index * 60));

        item->set_select_callback(
            [this, entry, gamecontroller](EffectSelect*)
            {
                 EventManager::get_singleton()->get_chaincontext()->is_trigger?
                execute_entry_trigger(entry, gamecontroller):
                execute_entry_response(entry, gamecontroller);
            }
        );

        list->add_child(item);
        index++;
    }

    list->set_custom_minimum_size(Vector2(0, index * 60));
}

void ActionSystem::handle_active_resolve(Card* card, GameController* gamecontroller)
{
    if (!card) return;

    std::vector<ChainEntry> selected_entries;



    auto& vec =   EventManager::get_singleton()->all_responses;

    for (const ChainEntry& entry : vec)
    {
        if (!entry.valid || !entry.card) continue;

        

        if (entry.card == card)
             selected_entries.push_back(entry);
    }

    //--------------------------------
    // 1 entry → execute
    //--------------------------------
    if (selected_entries.size() == 1)
    {
        execute_entry_trigger(selected_entries[0], gamecontroller);
    }
    //--------------------------------
    // nhiều → UI
    //--------------------------------
    else if (!selected_entries.empty())
    {
        show_effect_select_ui(selected_entries, gamecontroller);
    }
}

void ActionSystem::handle_active_trigger(Card* card, GameController* gamecontroller)
{
    if (!card) return;

    std::vector<ChainEntry> selected_entries = collect_entries(card);

    UtilityFunctions::print("Found entries: ", selected_entries.size());

    //--------------------------------
    // 1 entry → execute
    //--------------------------------
    if (selected_entries.size() == 1)
    {
        execute_entry_trigger(selected_entries[0], gamecontroller);
    }
    //--------------------------------
    // nhiều → UI
    //--------------------------------
    else if (!selected_entries.empty())
    {
        show_effect_select_ui(selected_entries, gamecontroller);
    }
}



std::vector<Card*> ActionSystem::collect_cards_from_chain(
    const std::vector<ChainEntry>& vec,
    Zone* zone
)
{
    std::vector<Card*> result;

    for (const ChainEntry& entry : vec)
    {
        if (!entry.valid || !entry.card) continue;

        if (entry.card->get_zone() == zone)
        {
            if (std::find(result.begin(), result.end(), entry.card) == result.end())
                result.push_back(entry.card);
        }
    }

    return result;
}

void ActionSystem::open_card_select_ui(
    UISelect* ui,
    const std::vector<Card*>& cards,
    Ref<PackedScene> prefab,
    GameController* gamecontroller,
    GameLogic* gamelogic,
    std::function<void(CardSelect*)> on_card_selected
)
{
    if (!ui || prefab.is_null()) return;

    ui->set_visible(true);

    Control* listcard = ui->get_listcard();
    if (!listcard) return;

    // CLEAR UI
    for (int i = listcard->get_child_count() - 1; i >= 0; i--) {
        listcard->get_child(i)->queue_free();
    }

    const float card_w = 136;
    const float card_h = 157;
    const float spacing = 2;
    float step = card_w + spacing;

    listcard->set_custom_minimum_size(
        Vector2((cards.size() * step) + 10, card_h)
    );

    for (size_t i = 0; i < cards.size(); i++)
    {
        Card* card = cards[i];
        if (!card) continue;

        Node* node = prefab->instantiate();
        CardSelect* ui_card = Object::cast_to<CardSelect>(node);
        if (!ui_card) continue;

        listcard->add_child(ui_card);
        ui_card->set_position(Vector2(i * step, 0));

        // DATA
        if (card->get_stats().current.card_data.is_valid()) {
            Ref<CardData> data = card->get_stats().current.card_data;
            ui_card->set_card_data(data);
            ui_card->set_id(String::num_int64(data->get_id()));
        }

        ui_card->set_card(card);
        ui_card->set_index(String::num_int64(i));

        if (card->get_zone()) {
            ui_card->set_zone(
                String::num_int64(card->get_zone()->get_zone_type_enum())
            );
        }

        if (card->get_cardinfo()) {
            ui_card->set_cardinfo(card->get_cardinfo());
        }

        // SPRITE
        Sprite2D* sprite = ui_card->get_sprite();
        if (sprite && card->get_stats().current.card_data.is_valid()) {
            Ref<Texture2D> tex = card->get_stats().current.card_data->get_img();
            if (tex.is_valid()) {
                sprite->set_texture(tex);
                sprite->set_scale(Vector2(136, 157) / tex->get_size());
            }
        }

        // LABEL
        Label* label = ui_card->get_label();
        if (label && card->get_zone()) {
            label->set_text(
                String::num_int64(card->get_zone()->get_zone_type())
            );
        }

        // CALLBACK
        ui_card->set_select_callback(
            [on_card_selected](CardSelect* cs)
            {
              

                on_card_selected(cs);
            }
        );
    }
}