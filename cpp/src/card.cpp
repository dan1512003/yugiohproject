#include "card.h"
#include "carddata.h"
#include "monstercarddata.h"
#include "gamecontroller.h"
#include "summon.h"
#include "summonmanager.h"
#include "gameevent.h"
#include "summonmanager.h"
#include "player.h"
#include "gameaction.h"
void Card::_bind_methods(){
   
// // POSITION
// ClassDB::bind_method(D_METHOD("set_card_position","p"), &Card::set_card_position);
// ClassDB::bind_method(D_METHOD("get_card_position"), &Card::get_card_position);

// ADD_PROPERTY(
//     PropertyInfo(Variant::INT, "card_position", PROPERTY_HINT_ENUM, "ATTACK,DEFENSE"),
//     "set_card_position",
//     "get_card_position"
// );

// // FACE
// ClassDB::bind_method(D_METHOD("set_face","f"), &Card::set_face);
// ClassDB::bind_method(D_METHOD("get_face"), &Card::get_face);

// ADD_PROPERTY(
//     PropertyInfo(Variant::INT, "face", PROPERTY_HINT_ENUM, "FACE_UP,FACE_DOWN"),
//     "set_face",
//     "get_face"
// );

// HAS ATTACKED
ClassDB::bind_method(D_METHOD("set_has_attacked","v"), &Card::set_has_attacked);
ClassDB::bind_method(D_METHOD("get_has_attacked"), &Card::get_has_attacked);

ADD_PROPERTY(
    PropertyInfo(Variant::BOOL, "has_attacked"),
    "set_has_attacked",
    "get_has_attacked"
);

// IS SET
ClassDB::bind_method(D_METHOD("set_is_set","v"), &Card::set_is_set);
ClassDB::bind_method(D_METHOD("get_is_set"), &Card::get_is_set);

ADD_PROPERTY(
    PropertyInfo(Variant::BOOL, "is_set"),
    "set_is_set",
    "get_is_set"
);
//   ClassDB::bind_method(D_METHOD("set_card_data", "data"), &Card::set_card_data);
//     ClassDB::bind_method(D_METHOD("get_card_data"), &Card::get_card_data);
//     ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "card_data",
//         PROPERTY_HINT_RESOURCE_TYPE, "CardData"),
//         "set_card_data", "get_card_data");

    ClassDB::bind_method(D_METHOD("set_img", "img"), &Card::set_img);
    ClassDB::bind_method(D_METHOD("get_img"), &Card::get_img);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "img",
        PROPERTY_HINT_NODE_TYPE, "MeshInstance3D"),
        "set_img", "get_img");
   ClassDB::bind_method(D_METHOD("set_img_back_card","img_back_card"),&Card::set_img_back_card);
   ClassDB::bind_method(D_METHOD("get_img_back_card"),&Card::get_img_back_card);
   ADD_PROPERTY(
PropertyInfo(
Variant::OBJECT,
"img_back_card",
PROPERTY_HINT_NODE_TYPE,
"MeshInstance3D"),
"set_img_back_card",
"get_img_back_card"
   );

       ClassDB::bind_method(D_METHOD("set_area","area"), &Card::set_area);
    ClassDB::bind_method(D_METHOD("get_area"), &Card::get_area);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::OBJECT,
            "area",
            PROPERTY_HINT_NODE_TYPE,
            "Area3D"
        ),
        "set_area",
        "get_area"
    );
    //Bind CardInfo
ClassDB::bind_method(D_METHOD("set_cardinfo","info"), &Card::set_cardinfo);
ClassDB::bind_method(D_METHOD("get_cardinfo"), &Card::get_cardinfo);

ADD_PROPERTY(
    PropertyInfo(
        Variant::OBJECT,
        "cardinfo",
        PROPERTY_HINT_NODE_TYPE,
        "CardInfo"
    ),
    "set_cardinfo",
    "get_cardinfo"
);
//bind location card
// ClassDB::bind_method(D_METHOD("set_card_location", "location"), &Card::set_card_location);
// ClassDB::bind_method(D_METHOD("get_card_location"), &Card::get_card_location);

// ADD_PROPERTY(
//     PropertyInfo(
//         Variant::INT,
//         "card_location",
//         PROPERTY_HINT_ENUM,
//         "Deck,Hand,Field,Graveyard"
//     ),
//     "set_card_location",
//     "get_card_location"
// );
 ClassDB::bind_method(D_METHOD("set_imgselect", "imgselect"), &Card::set_imgselect);
    ClassDB::bind_method(D_METHOD("get_imgselect"), &Card::get_imgselect);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "imgselect", PROPERTY_HINT_NODE_TYPE, "MeshInstance3D"),
        "set_imgselect",
        "get_imgselect"
    );
ClassDB::bind_method(
    D_METHOD(
        "_on_area_input_event",
        "camera",
        "event",
        "position",
        "normal",
        "shape_idx",
        "clicked_area"
    ),
    &Card::_on_area_input_event
);
ClassDB::bind_method(
    D_METHOD("_on_area_mouse_entered", "sender"),
    &Card::_on_area_mouse_entered
);

ClassDB::bind_method(
    D_METHOD("_on_area_mouse_exited", "sender"),
    &Card::_on_area_mouse_exited
);
ClassDB::bind_method(D_METHOD("set_zone", "zone"), &Card::set_zone);
    ClassDB::bind_method(D_METHOD("get_zone"), &Card::get_zone);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "zone", PROPERTY_HINT_NODE_TYPE, "Zone"),
        "set_zone",
        "get_zone"
    );

//     ClassDB::bind_method(D_METHOD("set_areasummon", "area"), &Card::set_areasummon);
// ClassDB::bind_method(D_METHOD("get_areasummon"), &Card::get_areasummon);
// ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "areasummon",PROPERTY_HINT_NODE_TYPE, "Area3D"),
//              "set_areasummon",
//              "get_areasummon");

// ClassDB::bind_method(D_METHOD("set_event", "event"), &Card::set_event);
// ClassDB::bind_method(D_METHOD("get_event"), &Card::get_event);
// ADD_PROPERTY(
//     PropertyInfo(Variant::OBJECT, "event", PROPERTY_HINT_NODE_TYPE, "GameEvent"),
//     "set_event",
//     "get_event"
// );
ClassDB::bind_method(D_METHOD("set_player","player"), &Card::set_player);
ClassDB::bind_method(D_METHOD("get_player"), &Card::get_player);

// ClassDB::bind_method(D_METHOD("set_changed_position_this_turn","v"), &Card::set_changed_position_this_turn);
// ClassDB::bind_method(D_METHOD("get_changed_position_this_turn"), &Card::get_changed_position_this_turn);
//bind method các biến có thể hưởng bởi effect


}
Card::Card(){

}
Card::~Card(){

}

// // POSITION
// void Card::set_card_position(int p){
//     position = static_cast<CardPosition>(p);
// }

// int Card::get_card_position() const{
//     return static_cast<int>(position);
// }

// void Card::set_card_position_enum(CardPosition p){
//     position = p;
// }

// CardPosition Card::get_card_position_enum() const{
//     return position;
// }
void Card::set_stast_base()
{
    // RESET toàn bộ base
    stats.base = CardStats();


    if (card_data_base.is_null())
        return;
     stats.base.card_data= card_data_base;
     stats.base.archetypes= card_data_base->get_archetypes();
    // --------------------------------
    // MONSTER
    // --------------------------------
    MonsterCard* monster = Object::cast_to<MonsterCard>(card_data_base.ptr());

    if (monster)
    {
        stats.base.atk = monster->get_attack();
        stats.base.def = monster->get_defense();
        stats.base.level = monster->get_level();
        stats.base.race = static_cast<MonsterRace>(monster->get_race());
        stats.base.attribute = static_cast<Attribute>(monster->get_attribute());
    }

   
    //--------------------------------
    // TODO (sau này)
    //--------------------------------
    // Spell / Trap có thể set:
    // stats.base.can_activate_effect = true;
    // stats.base.special = ...
    stats.current = stats.base;
}

 void Card::reset_stats_modified(){
 
          stats.modified = stats.base;


  

 };
// void Card::set_card_data(const Ref<CardData>& data) {
//     card_data = data;
//     reset_stats();

// }
// void Card::set_changed_position_this_turn(bool v){
//     changed_position_this_turn = v;
// }

// bool Card::get_changed_position_this_turn() const{
//     return changed_position_this_turn;
// }
// FACE
// void Card::set_face(int f){
//     face_state = static_cast<CardFace>(f);
// }
// int Card::get_face() const{
//     return static_cast<int>(face_state);
// }
// void Card::set_face_enum(CardFace f){
//     face_state = f;
// }
// CardFace Card::get_face_enum() const{
//     return face_state;
// }

// HAS ATTACKED
void Card::set_has_attacked(bool v){
    has_attacked = v;
}
bool Card::get_has_attacked() const{
    return has_attacked;
}

// IS SET
void Card::set_is_set(bool v){
    is_set = v;
}
bool Card::get_is_set() const{
    return is_set;
}
// Ref<CardData> Card::get_card_data() const {
//     return card_data;
// }

void Card::set_img(MeshInstance3D* p_img) {
    img = p_img;
}

MeshInstance3D* Card::get_img() {
    return img;
}
void Card::set_img_back_card(MeshInstance3D* p_img){
    img_back_card = p_img;
}
MeshInstance3D* Card::get_img_back_card() const{
    return img_back_card;
}

void Card::set_area(Area3D* p_area) {
    area = p_area;
}

Area3D* Card::get_area() const {
    return area;
}
//card info
void Card::set_cardinfo(CardInfo* info) {
    cardinfor = info;
}

CardInfo* Card::get_cardinfo() const {
    return cardinfor;
}

//location card
// void Card::set_card_location(int location) {
//     card_location = static_cast<ZoneType>(location);
// }

// int Card::get_card_location() const {
//     return static_cast<int>(card_location);
// }

// ZoneType Card::get_card_location_enum() const {
//     return card_location;
// }

// void Card::set_card_location_enum(ZoneType location) {
//     card_location = location;
// }
void Card::_ready() {
    area->connect(
    "input_event",
    Callable(this, "_on_area_input_event").bind(area)
);

    area->connect(
        "mouse_entered",
        Callable(this, "_on_area_mouse_entered").bind(area)
    );

    area->connect(
        "mouse_exited",
        Callable(this, "_on_area_mouse_exited").bind(area)
    );

    // areasummon->connect(
    //     "mouse_entered",
    //     Callable(this, "_on_area_mouse_entered").bind(areasummon)
    // );

    // areasummon->connect(
    //     "mouse_exited",
    //     Callable(this, "_on_area_mouse_exited").bind(areasummon)
    // );

 
    
//   areasummon->connect(
//     "input_event",
//     Callable(this, "_on_area_input_event").bind(areasummon)
// );

}


 void Card::set_card_data_base(const Ref<CardData>& p_data) {
        card_data_base = p_data;
        set_stast_base();

    }

    Ref<CardData> Card::get_card_data_base() const {
        return card_data_base;
    }
void Card::set_game_controller(GameController* controller)
{
    gamecontroller = controller;
}

GameController* Card::get_game_controller() const
{
    return gamecontroller;
}
void Card::set_zone(Zone* p_zone)
{
    zone = p_zone;

    if (zone==nullptr){
        controller=nullptr;
    
           return;
    }

    ZoneType type = zone->get_zone_type_enum();
    if (type == ZoneType::MAIN_MONSTER &&
        type == ZoneType::SPELL_TRAP &&
        type == ZoneType::FIELD_SPELL)
    {
        controller=p_zone->get_player();
    }else{
        controller=nullptr;
       
    }
  
    // if (type != ZoneType::MAIN_MONSTER &&
    //     type != ZoneType::SPELL_TRAP &&
    //     type != ZoneType::FIELD_SPELL)
    // {
       
    // }
}
Zone* Card::get_zone() const
{
    return zone;
}
void Card::set_player(Player* p_player){
    player = p_player;
}

Player* Card::get_player() const{
    return player;
}
// Setter
void Card::set_controller(Player* p_controller) {
    controller = p_controller;
}

// Getter
Player* Card::get_controller() const {
    return controller;
}
//--------------------------------
// ADD MATERIAL
//--------------------------------
bool Card::add_material(Card* card)
{
    if (!card) return false;

    materials.push_back(card);
    return true;
}

//--------------------------------
// REMOVE MATERIAL
//--------------------------------
void Card::remove_material(Card* card)
{
    materials.erase(std::remove(materials.begin(), materials.end(), card), materials.end());
}

//--------------------------------
// GET MATERIAL
//--------------------------------
Card* Card::get_material(int index)
{
    if (index < 0 || index >= materials.size())
        return nullptr;

    return materials[index];
}

//--------------------------------
// COUNT
//--------------------------------
int Card::get_material_count() const
{
    return materials.size();
}

//--------------------------------
// GET ALL
//--------------------------------
const std::vector<Card*>& Card::get_materials() const
{
    return materials;
}
// void Card::_on_area_input_event(
//     Node* camera,
//     Ref<InputEvent> event,
//     Vector3 position,
//     Vector3 normal,
//     int32_t shape_idx,
//     Area3D* clicked_area) {

//     Ref<InputEventMouseButton> mouse = event;

//     if (!mouse.is_valid()) return;
//     if (!mouse->is_pressed()) return;
//     if (mouse->get_button_index() != MouseButton::MOUSE_BUTTON_LEFT) return;

//     if (clicked_area == area) {

//         // Move card lên 0.1
//         Vector3 pos = get_position();
//         pos.x += 0.01;
//         set_position(pos);

//         if (!cardinfor || !card_data.is_valid()) return;

//         // Set name
//         Label3D* name = cardinfor->get_name_label();
//         if (name) {
//             name->set_text(card_data->get_card_name());
//         }

//         // Set description
//         Label3D* desc = cardinfor->get_description_label();
//         if (desc) {
//             desc->set_text(card_data->get_description());
//         }

//         // ===== Set image =====
//         MeshInstance3D* info_img = cardinfor->get_img();


//          Ref<Texture2D> tex = card_data->get_img();
//         if (tex.is_null())
//             return;

//         Ref<StandardMaterial3D> mat = memnew(StandardMaterial3D);
//         mat->set_texture(StandardMaterial3D::TEXTURE_ALBEDO, tex);

//         info_img->set_surface_override_material(0, mat);
     
//     }
// }
void Card::set_imgselect(MeshInstance3D* p_imgselect)
{
    imgselect = p_imgselect;
    
}

MeshInstance3D* Card::get_imgselect() const
{
    return imgselect;
}
void Card::_on_area_mouse_entered(Area3D* sender)
{
    //--------------------------------
    // HOVER CARD AREA
    //--------------------------------
    if (sender == area) {

        UtilityFunctions::print("HOVER ENTER CARD: " + (stats.current.card_data.is_valid() ? stats.current.card_data->get_card_name() : "NULL"));

        //--------------------------------
        // CHỈ NHÔ LÊN KHI Ở HAND
        //--------------------------------
        if (zone && zone->get_zone_type_enum() == ZoneType::HAND) {
            UtilityFunctions::print("IN HAND → MOVE UP");

            Vector3 pos = get_position();
            pos.x -= 0.01;
            set_position(pos);
        }

        if (!cardinfor || !stats.current.card_data.is_valid())
            return;

        //--------------------------------
        // SET NAME
        //--------------------------------
        Label3D* name = cardinfor->get_name_label();
        if (name) {
            name->set_text(stats.current.card_data->get_card_name());
        }

        //--------------------------------
        // SET DESCRIPTION
        //--------------------------------
        Label* desc = cardinfor->get_description_label();
        if (desc) {
            desc->set_text(stats.current.card_data->get_description());
        }

        //--------------------------------
        // SET IMAGE
        //--------------------------------
        MeshInstance3D* info_img = cardinfor->get_img();
        if (!info_img)
            return;

        Ref<Texture2D> tex = stats.current.card_data->get_img();
        if (tex.is_null())
            return;

        Ref<StandardMaterial3D> mat = memnew(StandardMaterial3D);
        mat->set_texture(StandardMaterial3D::TEXTURE_ALBEDO, tex);

        info_img->set_surface_override_material(0, mat);
    }
}
void Card::_on_area_mouse_exited(Area3D* sender)
{
    //--------------------------------
    // EXIT CARD AREA
    //--------------------------------
    if (sender == area) {

        UtilityFunctions::print("HOVER EXIT CARD: " + (stats.current.card_data.is_valid() ? stats.current.card_data->get_card_name() : "NULL"));

        //--------------------------------
        // FIX BUG + CHỈ HẠ XUỐNG KHI Ở HAND
        //--------------------------------
        if (zone && zone->get_zone_type_enum() == ZoneType::HAND) {
            UtilityFunctions::print("IN HAND → MOVE DOWN");

            Vector3 pos = get_position();
            pos.x += 0.01;
            set_position(pos);
        }
    }
}
void Card::set_selected(bool value)
{
    selected = value;

    UtilityFunctions::print("CARD SET_SELECTED CALLED -> value: ", value);

    if (!imgselect) {
        UtilityFunctions::print("IMGSELECT NULL");
        return;
    }

    Ref<Material> mat = imgselect->get_active_material(0);

    if (mat.is_null()) {
        UtilityFunctions::print("ACTIVE MATERIAL NULL");
        return;
    }

    // clone material để mỗi card có material riêng
    if (!material_instance_created)
    {
        Ref<Material> new_mat = mat->duplicate();
        imgselect->set_surface_override_material(0, new_mat);
        mat = new_mat;
        material_instance_created = true;
    }

    Ref<StandardMaterial3D> smat = mat;

    if (smat.is_null()) {
        UtilityFunctions::print("NOT StandardMaterial3D");
        return;
    }

    if (!select_color_initialized)
    {
        original_select_color = smat->get_albedo();
        select_color_initialized = true;
    }

    if (selected)
    {
        smat->set_albedo(Color(1.0, 1.0, 0.3, 1.0));
    }
    else
    {
        smat->set_albedo(original_select_color);
    }
     UtilityFunctions::print("CARD SET_SELECTED SUCCESS");
}
bool Card::is_selected() const
{
    return selected;
}

void Card::set_select_callback(std::function<void(Card*,Vector3)> callback)
{
    UtilityFunctions::print("CARD SET_SELECT_CALLBACK");
    select_callback = nullptr;
    select_callback = callback;
    UtilityFunctions::print("CARD SET_SELECT_SUSSCESS");
}

void Card::trigger_select(Vector3 position)
{
    if (select_callback)
        select_callback(this,position);
}
// void Card::set_areasummon(Area3D* p_area) {
//     areasummon = p_area;
// }

// Area3D* Card::get_areasummon() const {
//     return areasummon;
// }
// void Card::set_event(GameEvent* p_event) {
//     event = p_event;
// }

// GameEvent* Card::get_event() const {
//     return event;
// }
void Card::_on_area_input_event(
    Node* camera,
    Ref<InputEvent> event,
    Vector3 position,
    Vector3 normal,
    int32_t shape_idx,
    Area3D* clicked_area)
{
    UtilityFunctions::print("EVENT TRIGGERED");

    Ref<InputEventMouseButton> mouse = event;

    if (!mouse.is_valid()) {
        UtilityFunctions::print("NOT MOUSE EVENT");
        return;
    }

    if (!mouse->is_pressed()) {
        UtilityFunctions::print("MOUSE NOT PRESSED");
        return;
    }

    if (!gamecontroller) {
        UtilityFunctions::print("GAMECONTROLLER NULL");
        return;
    }

    if (mouse->get_button_index() != MouseButton::MOUSE_BUTTON_LEFT) {
        UtilityFunctions::print("NOT LEFT CLICK");
        return;
    }

    UtilityFunctions::print("CLICK BUTTON LEFT CARD");

    if (gamecontroller->is_selecting()) {

        UtilityFunctions::print("SELECT MODE");

        if (clicked_area == area) {
            UtilityFunctions::print("CLICKED CARD AREA");

            if (selected) {
                UtilityFunctions::print("CARD SELECTED -> TRIGGER");
                trigger_select(position);
            } else {
                UtilityFunctions::print("CARD NOT SELECTED");
            }
        } else {
            UtilityFunctions::print("CLICK NOT CARD AREA");
        }

    } else {

        UtilityFunctions::print("NORMAL MODE");

        if (clicked_area == area) {

UtilityFunctions::print("CLICKED CARD AREA");

    ActionSystem* action_system = ActionSystem::get_singleton();
    if (!action_system)
    {
        UtilityFunctions::print("ACTION SYSTEM NULL");
        return;
    }

    // // 🔥 dùng trực tiếp event trong Card
    // if (!this->event)
    // {
    //     UtilityFunctions::print("CARD EVENT NULL");
    //     return;
    // }

    action_system->execute(
        gamecontroller,
        this,        // 🔥 Card*
        position // 🔥 event của card
    );

    return;


            // UtilityFunctions::print("CLICKED CARD AREA");

            // if (!card_data.is_valid()) {
            //     UtilityFunctions::print("CARD DATA INVALID");
            //     return;
            // }

            // MonsterCard* monster = Object::cast_to<MonsterCard>(card_data.ptr());

            // if (!monster) {
            //     UtilityFunctions::print("NOT MONSTER CARD");
            //     return;
            // }

            // UtilityFunctions::print("MONSTER CARD OK");

            // Array summons = monster->get_summons();

            // UtilityFunctions::print("SUMMON COUNT: ", summons.size());

            // for (int i = 0; i < summons.size(); i++) {

            //     Summon* summon = Object::cast_to<Summon>(summons[i]);

            //     if (!summon) {
            //         UtilityFunctions::print("SUMMON NULL");
            //         continue;
            //     }

            //     TypeSummon type = static_cast<TypeSummon>(summon->get_summon_type());

            //     UtilityFunctions::print("SUMMON TYPE: ", summon->get_summon_type());

            //     if (type == TypeSummon::NORMAL) {

            //         UtilityFunctions::print("NORMAL SUMMON FOUND");

            //         StringName condition = summon->get_condition_type();

            //         UtilityFunctions::print("CONDITION: ", condition);

            //         bool ok = ConditionManager::get_singleton()->check(
            //             condition,
            //             this->event,
            //             this,
            //             gamecontroller
            //         );

            //         UtilityFunctions::print("CONDITION RESULT: ", ok);

            //         if (ok) {

            //             UtilityFunctions::print("CONDITION TRUE -> SHOW AREA SUMMON");

            //             if (areasummon) {
            //                 areasummon->set_visible(true);
            //             } else {
            //                 UtilityFunctions::print("AREASUMMON NULL");
            //             }
            //         } else {
            //             UtilityFunctions::print("CONDITION FALSE");
            //         }
            //     }
            // }
        } // ===============================
// CLICK AREA SUMMON
// ===============================
// else if (clicked_area == areasummon)
// {
//     UtilityFunctions::print("CLICKED AREA SUMMON");

//     if (!card_data.is_valid()) {
//         UtilityFunctions::print("CARD DATA INVALID");
//         return;
//     }

//     MonsterCard* monster = Object::cast_to<MonsterCard>(card_data.ptr());

//     if (!monster) {
//         UtilityFunctions::print("NOT MONSTER CARD");
//         return;
//     }

//     Array summons = monster->get_summons();

//     for (int i = 0; i < summons.size(); i++)
//     {
//         Summon* summon = Object::cast_to<Summon>(summons[i]);
//         if (!summon) continue;

//         TypeSummon type =
//             static_cast<TypeSummon>(summon->get_summon_type());

//         UtilityFunctions::print("EXECUTE SUMMON TYPE: ",
//             summon->get_summon_type());

//         if (SummonManager::get_singleton())
//         {
//             GameLogic* gamelogic =
//                 gamecontroller->get_game_logic();

//             if (!gamelogic) {
//                 UtilityFunctions::print("GAMELOGIC NULL");
//                 return;
//             }

//             SummonManager::get_singleton()->execute(
//                 type,
//                 *this->event,
//                 this,
//                 gamecontroller,
//                 gamelogic
//             );
//         }

//         break;
//     }

//     return;
// }
    }
}


void Card::apply_current_from_modified() {

  stats.current = stats.modified;
}

StatLayered<CardStats>& Card::get_stats()
{
    return stats;
}

const StatLayered<CardStats>& Card::get_stats() const
{
    return stats;
}