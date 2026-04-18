#include "operationmanager.h"
#include "gamecontroller.h"
#include "gamelogic.h"
#include "monstercarddata.h"
#include "zone.h"
#include "field.h"
#include "player.h"
#include "uibase.h"
#include "uiselectposition.h"
#include "uicontroller.h"
OperationManager* OperationManager::singleton = nullptr;

void OperationManager::_bind_methods()
{
 
}

OperationManager::OperationManager()
{
    singleton = this;



     register_operation("summon_normal", [this](std::vector<GameEvent*>  e, Card* card, GameController* controller, GameLogic* gamelogic){
       UtilityFunctions::print("=== SUMMON START ===");

    if (!card || !controller || !gamelogic) {
        UtilityFunctions::print("CARD OR CONTROLLER NULL");
        return;
    }

    Ref<CardData> data = card->get_stats().current.card_data;
    if (!data.is_valid()) {
        UtilityFunctions::print("CARD DATA NULL");
        return;
    }

    MonsterCard* monster = Object::cast_to<MonsterCard>(data.ptr());
    if (!monster) {
        UtilityFunctions::print("NOT MONSTER CARD");
        return;
    }

    int level = monster->get_level();
    UtilityFunctions::print("MONSTER LEVEL: ", level);

    Player* player = card->get_player();
    if (!player) return;

    Field* field = player->get_player_field();
    if (!field) return;

    Array zones = field->get_main_monster_zones();
    UtilityFunctions::print("ZONE COUNT: ", zones.size());

    //--------------------------------
    // LEVEL 1-4
    //--------------------------------
    if (level <= 4)
    {
        controller->set_selecting(true);
        list_select.clear();

        for (int i = 0; i < zones.size(); i++)
        {
            Node* node = field->get_node_or_null(NodePath(zones[i]));
            if (!node) continue;

            Zone* zone = Object::cast_to<Zone>(node);
            if (!zone) continue;
   // Kiểm tra xem zone có card chưa
    if (zone->get_card_count() != 0)
        continue; // bỏ qua zone trống
            zone->set_selected(true);

            zone->set_select_callback(
            [this, card, controller, field, zones, player, gamelogic](Zone* z)
            {
                if (list_select.size() >= 1)
                    return;

                list_select.push_back(z);
                controller->set_selecting(false);

                gamelogic->reset_zone_selection(zones, field);

                gamelogic->move_card_to_zone(card, z);
   

                player->set_normal_summon_used(true);
                 
                 controller->get_changed_position_this_turn().insert(card);
            
                gamelogic->play_summon_animation(card, z);

                Zone* hand_zone = field->get_hand_zone();
                if (hand_zone)
                {
                    float width = gamelogic->get_zone_width(hand_zone);
                    gamelogic->arrange_hand_cards(hand_zone, width);
                }

                UtilityFunctions::print("SUMMON COMPLETE");
            });
        }
    }

    //--------------------------------
    // LEVEL 5-6 (1 tribute)
    //--------------------------------
    else if (level <= 6)
    {
        controller->set_selecting(true);
        list_select.clear();

        for (int i = 0; i < zones.size(); i++)
        {
            Node* node = field->get_node_or_null(NodePath(zones[i]));
            if (!node) continue;

            Zone* zone = Object::cast_to<Zone>(node);
            if (!zone) continue;

            const std::vector<Card*> cards = zone->get_cards();

            for (Card* c : cards)
            {
                if (!c) continue;

                c->set_selected(true);

                c->set_select_callback(
                [this, card, controller, field, zones, player, gamelogic](Card* tribute,Vector3 pos)
                {
                   int required = 1;

                // Không chọn trùng
                if (std::find(list_select.begin(), list_select.end(), tribute) != list_select.end())
                    return;

                list_select.push_back(tribute);

                //--------------------------------
                // TÍNH TOTAL VALUE
                //--------------------------------
                int total = 0;
                for (Node* c : list_select)
                {Card* t = Object::cast_to<Card>(c);
                    total += t->get_stats().current.number_tribute(card);
                }

                // Chưa đủ
                if (total < required)
                    return;

                    Zone* grave = field->get_graveyard();
                    if (!grave) return;
                    gamelogic->reset_card_selection(zones, field);
                    gamelogic->send_card_to_grave(tribute, grave);

                    list_select.clear();

                    for (int j = 0; j < zones.size(); j++)
                    {
                        Node* node = field->get_node_or_null(NodePath(zones[j]));
                        if (!node) continue;

                        Zone* summon_zone = Object::cast_to<Zone>(node);
                        if (!summon_zone) continue;
   // Kiểm tra xem zone có card chưa
    if (summon_zone->get_card_count() != 0)
        continue; // bỏ qua zone trống
                        summon_zone->set_selected(true);

                        summon_zone->set_select_callback(
                        [this, card, controller, field, zones, player, gamelogic](Zone* z)
                        {
                            controller->set_selecting(false);

                            gamelogic->reset_zone_selection(zones, field);

                            gamelogic->move_card_to_zone(card, z);
                        

                            player->set_normal_summon_used(true);
                            controller->get_changed_position_this_turn().insert(card);
                            gamelogic->play_summon_animation(card, z);

                            Zone* hand_zone = field->get_hand_zone();
                            if (hand_zone)
                            {
                                float width = gamelogic->get_zone_width(hand_zone);
                                gamelogic->arrange_hand_cards(hand_zone, width);
                            }
                        });
                    }
                });
            }
        }
    }

    //--------------------------------
    // LEVEL ≥7 (2 tribute)
    //--------------------------------
    else
    {
        controller->set_selecting(true);
        list_select.clear();

        for (int i = 0; i < zones.size(); i++)
        {
            Node* node = field->get_node_or_null(NodePath(zones[i]));
            if (!node) continue;

            Zone* zone = Object::cast_to<Zone>(node);
            if (!zone) continue;

            const std::vector<Card*> cards = zone->get_cards();

            for (Card* c : cards)
            {
                if (!c) continue;

                c->set_selected(true);

                c->set_select_callback(
                [this, card, controller, field, zones, player, gamelogic](Card* tribute,Vector3 pos)
                {
                        int required =2;

                // Không chọn trùng
                if (std::find(list_select.begin(), list_select.end(), tribute) != list_select.end())
                    return;

                list_select.push_back(tribute);

                //--------------------------------
                // TÍNH TOTAL VALUE
                //--------------------------------
                int total = 0;
                for (Node* c : list_select)
                {Card* t = Object::cast_to<Card>(c);
                    total += t->get_stats().current.number_tribute(card);
                }

                // Chưa đủ
                if (total < required)
                    return;

                    Zone* grave = field->get_graveyard();
                    if (!grave) return;
                    gamelogic->reset_card_selection(zones, field);
                    std::vector<Card*> tributes;

                    for (Node* n : list_select)
                    {
                       
                        Card* t = Object::cast_to<Card>(n);
                        if (t) tributes.push_back(t);
                    }

                    gamelogic->send_cards_to_grave(tributes, grave);

                    list_select.clear();

                    for (int j = 0; j < zones.size(); j++)
                    {
                        Node* node = field->get_node_or_null(NodePath(zones[j]));
                        if (!node) continue;

                        Zone* summon_zone = Object::cast_to<Zone>(node);
                        if (!summon_zone) continue;
   // Kiểm tra xem zone có card chưa
    if (summon_zone->get_card_count() != 0)
        continue; 
                        summon_zone->set_selected(true);

                        summon_zone->set_select_callback(
                        [this, card, controller, field, zones, player, gamelogic](Zone* z)
                        {
                            controller->set_selecting(false);

                            gamelogic->reset_zone_selection(zones, field);

                            gamelogic->move_card_to_zone(card, z);
                           

                            player->set_normal_summon_used(true);
                             controller->get_changed_position_this_turn().insert(card);
                            gamelogic->play_summon_animation(card, z);

                            Zone* hand_zone = field->get_hand_zone();
                            if (hand_zone)
                            {
                                float width = gamelogic->get_zone_width(hand_zone);
                                gamelogic->arrange_hand_cards(hand_zone, width);
                            }
                        });
                    }
                });
            }
        }
    }

    UtilityFunctions::print("=== SUMMON END ===");
    });

register_operation("summon_xyz_red_eyes_flare_metal_dragon",
[this](std::vector<GameEvent*>  event, Card* card, GameController* controller, GameLogic* gamelogic)
{
    //--------------------------------
    // VALIDATE
    //--------------------------------
    if (!card || !controller || !gamelogic) {
        UtilityFunctions::print("CARD OR CONTROLLER NULL");
        return;
    }

    Ref<CardData> data = card->get_stats().current.card_data;
    if (data.is_null()) {
        UtilityFunctions::print("CARD DATA NULL");
        return;
    }

    MonsterCard* monster = Object::cast_to<MonsterCard>(data.ptr());
    if (!monster) {
        UtilityFunctions::print("NOT MONSTER CARD");
        return;
    }

    Player* player = card->get_player();
    if (!player) return;

    Field* field = player->get_player_field();
    if (!field) return;

    Array zones = field->get_main_monster_zones();
    UtilityFunctions::print("ZONE COUNT: ", zones.size());

    //--------------------------------
    // MATERIAL LIST
    //--------------------------------
    controller->set_selecting(true);
    static std::vector<Card*> materials;
    materials.clear();

    //--------------------------------
    // LOOP ZONE
    //--------------------------------
    for (int i = 0; i < zones.size(); i++)
    {
        Node* node = field->get_node_or_null(NodePath(zones[i]));
        if (!node) continue;

        Zone* zone = Object::cast_to<Zone>(node);
        if (!zone) continue;

        const std::vector<Card*>& zone_cards = zone->get_cards();

        for (Card* c : zone_cards)
        {
            if (!c) continue;

            //--------------------------------
            // FACE UP
            //--------------------------------
            if (c->get_stats().current.face_state != CardFace::FACE_UP)
                continue;

            //--------------------------------
            // MONSTER CHECK
            //--------------------------------
             Ref<CardData> d = card->get_stats().current.card_data;
            if (d.is_null()) continue;

            MonsterCard* m = Object::cast_to<MonsterCard>(d.ptr());
            if (!m) continue;

            //--------------------------------
            // SELECT MATERIAL
            //--------------------------------

            // thiếu controler select
            c->set_selected(true);

            c->set_select_callback(
            [this, card, controller, field, zones, player, gamelogic](Card* material,Vector3 pos)
            {
                if (!material) return;

                //--------------------------------
                // CHẶN CHỌN TRÙNG
                //--------------------------------
                for (Card* mat : materials)
                {
                    if (mat == material)
                    {
                        UtilityFunctions::print("ALREADY SELECTED");
                        return;
                    }
                }

                //--------------------------------
                // LIMIT
                //--------------------------------
                if (materials.size() >= 2)
                    return;

                //--------------------------------
                // CHECK LEVEL
                //--------------------------------
                 Ref<CardData> d = material->get_stats().current.card_data;
                if (d.is_null()) return;

                MonsterCard* m = Object::cast_to<MonsterCard>(d.ptr());
                if (!m) return;

                if (m->get_level() == 4)
                {
                    materials.push_back(material);

                 
                }

                UtilityFunctions::print("MATERIAL COUNT: ", materials.size());

                //--------------------------------
                // CHƯA ĐỦ
                //--------------------------------
                if (materials.size() < 2)
                    return;

                //--------------------------------
                // FIND UI
                //--------------------------------
                   //  LẤY UIController
             UIController* ui_controller = gamelogic->get_ui_controller();
                 if (!ui_controller)
                   {
                       print_line("UIController NULL");
                       return;
                      }

                UISelectPosition* uiselect = nullptr;

                TypedArray<NodePath> paths = ui_controller->get_ui_paths();

                for (int i = 0; i < paths.size(); i++)
                {
                    Node* node = ui_controller->get_node_or_null(paths[i]);
                    if (!node) continue;

                    uiselect = Object::cast_to<UISelectPosition>(node);
                    if (uiselect) break;
                }

                if (!uiselect) {
                    UtilityFunctions::print("UISELECT NULL");
                    return;
                }

                //--------------------------------
                // SET IMAGE
                //--------------------------------
                Ref<Texture2D> img = card->get_stats().current.card_data->get_img();

                Area2D* atk_area = uiselect->get_areaatk();
                Area2D* def_area = uiselect->get_areadef();

                if (atk_area)
                {
                    Node* n = atk_area->get_node_or_null("Sprite2D");
                    Sprite2D* sp = Object::cast_to<Sprite2D>(n);
                    if (sp) sp->set_texture(img);
                }

                if (def_area)
                {
                    Node* n = def_area->get_node_or_null("Sprite2D");
                    Sprite2D* sp = Object::cast_to<Sprite2D>(n);
                    if (sp) sp->set_texture(img);
                }

                //--------------------------------
                // SHOW UI
                //--------------------------------
                uiselect->set_visible(true);

                //--------------------------------
                // UI CALLBACK
                //--------------------------------
                uiselect->set_select_callback(
                [this, card, controller, field, zones, player, gamelogic, uiselect](UIBase* uibase)
                {
                 UISelectPosition*   ui = Object::cast_to<UISelectPosition>(uibase);
                    uiselect->set_visible(false);

                    //--------------------------------
                    // CHỌN ZONE SUMMON
                    //--------------------------------
                      for (Card* mat : materials)
                            {
                                //--------------------------------
                                // ENABLE CLICK
                                //--------------------------------
                                Area3D* area = mat->get_area();
                                if (area)
                                  area->set_ray_pickable(false);
                
                            }
                    gamelogic->reset_card_selection(zones, field);
                    
                    for (int j = 0; j < zones.size(); j++)
                    {
                        Node* node = field->get_node_or_null(NodePath(zones[j]));
                        if (!node) continue;

                        Zone* summon_zone = Object::cast_to<Zone>(node);
                        if (!summon_zone) continue;

                        //--------------------------------
                        // CHECK MATERIAL TRONG ZONE
                        //--------------------------------
                        const std::vector<Card*>& zone_cards = summon_zone->get_cards();
   bool has_material = false;

    for (Card* zc : zone_cards)
    {
        if (!zc) continue;

        for (Card* mat : materials)
        {
            if (zc == mat)
            {
                has_material = true;

                // //--------------------------------
                // // disable click card material
                // //--------------------------------
                // Area3D* area = zc->get_area();
                // if (area)
                //     area->set_ray_pickable(false);

                break;
            }
        }

        if (has_material)
            break;
    }

    //--------------------------------
    //  BỎ QUA nếu có material
    //--------------------------------
    if (has_material)
        continue;
                        

                        //--------------------------------
                        // SELECT ZONE
                        //--------------------------------
                        summon_zone->set_selected(true);

                        summon_zone->set_select_callback(
                        [this, card, controller,field, zones, player, gamelogic,uiselect](Zone* z)
                        {
                            if (!z) return;

                            controller->set_selecting(false);
                            gamelogic->reset_zone_selection(zones, field);
                            gamelogic->move_card_to_zone(card, z);
                            
                            //--------------------------------
                            // REMOVE MATERIAL
                            //--------------------------------
                            for (Card* mat : materials)
                            {
                                if (!mat) continue;

                                Zone* old_zone = mat->get_zone();
                                if (old_zone)
                                    old_zone->remove_card(mat);
                                mat->set_zone(nullptr);

                             if(z !=old_zone){
                             if (card->get_parent())
                            
                             card->get_parent()->remove_child(card);
                             z->add_child(card);
                             }
                         card->add_material(mat);
                            
                            }

                        gamelogic->play_xyz_summon_animation(z,card,uiselect->get_selection());
                        });
                    }
                });
            });
        }
    }
});
}

OperationManager::~OperationManager()
{
    if (singleton == this)
        singleton = nullptr;
}

OperationManager* OperationManager::get_singleton()
{
    return singleton;
}
void OperationManager::register_operation(StringName name, OperationFunc func) {
    operations[name] = func;
}
void OperationManager::execute(
    StringName name,
    std::vector<GameEvent*>  event,
    Card* card,
    GameController* controller,
    GameLogic* gamelogic
) {

    auto it = operations.find(name);

    if (it != operations.end()) {
        it->second(event, card, controller, gamelogic);
    }
}