// zone.cpp
#include "zone.h"
#include "uiselect.h"
#include "gamecontroller.h"
#include "gameaction.h"
#include "gameevent.h"
#include "player.h"
#include "card.h"
void Zone::_bind_methods() {


    // area
    ClassDB::bind_method(D_METHOD("set_area", "area"), &Zone::set_area);
    ClassDB::bind_method(D_METHOD("get_area"), &Zone::get_area);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "area", PROPERTY_HINT_NODE_TYPE, "Area3D"),
        "set_area",
        "get_area"
    );

    // areview
    // ClassDB::bind_method(D_METHOD("set_areview", "areview"), &Zone::set_areview);
    // ClassDB::bind_method(D_METHOD("get_areview"), &Zone::get_areview);

    // ADD_PROPERTY(
    //     PropertyInfo(Variant::OBJECT, "areview", PROPERTY_HINT_NODE_TYPE, "Area3D"),
    //     "set_areview",
    //     "get_areview"
    // );
        ClassDB::bind_method(
        D_METHOD("_on_area_input_event",
                 "camera",
                 "event",
                 "position",
                 "normal",
                 "shape_idx",
                 "clicked_area"
                ),
        &Zone::_on_area_input_event
    );

     // prefab
    ClassDB::bind_method(D_METHOD("set_prefab", "prefab"), &Zone::set_prefab);
    ClassDB::bind_method(D_METHOD("get_prefab"), &Zone::get_prefab);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "prefab", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"),
        "set_prefab",
        "get_prefab"
    );

    // uiselect
    ClassDB::bind_method(D_METHOD("set_uiselect", "uiselect"), &Zone::set_uiselect);
    ClassDB::bind_method(D_METHOD("get_uiselect"), &Zone::get_uiselect);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "uiselect", PROPERTY_HINT_NODE_TYPE, "UISelect"),
        "set_uiselect",
        "get_uiselect"
    );

        ClassDB::bind_method(D_METHOD("set_img", "img"), &Zone::set_img);
    ClassDB::bind_method(D_METHOD("get_img"), &Zone::get_img);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "img",
        PROPERTY_HINT_NODE_TYPE, "MeshInstance3D"),
        "set_img", "get_img");

        ClassDB::bind_method(D_METHOD("set_game_controller", "controller"), &Zone::set_game_controller);
    ClassDB::bind_method(D_METHOD("get_game_controller"), &Zone::get_game_controller);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "game_controller", PROPERTY_HINT_NODE_TYPE, "GameController"),
        "set_game_controller",
        "get_game_controller"
    );
//     ClassDB::bind_method(D_METHOD("set_event", "event"), &Zone::set_event);
// ClassDB::bind_method(D_METHOD("get_event"), &Zone::get_event);

// ADD_PROPERTY(
//     PropertyInfo(
//         Variant::OBJECT,
//         "event",
//         PROPERTY_HINT_NODE_TYPE,
//         "GameEvent"   
//     ),
//     "set_event",
//     "get_event"
// );
   // ===== ZONE TYPE =====
    ClassDB::bind_method(D_METHOD("set_zone_type", "type"), &Zone::set_zone_type);
    ClassDB::bind_method(D_METHOD("get_zone_type"), &Zone::get_zone_type);

    // ClassDB::bind_method(D_METHOD("set_zone_type_enum", "type"), &Zone::set_zone_type_enum);
    // ClassDB::bind_method(D_METHOD("get_zone_type_enum"), &Zone::get_zone_type_enum);

  ADD_PROPERTY(
    PropertyInfo(Variant::INT, "zone_type", PROPERTY_HINT_ENUM,
        "NONE,DECK,HAND,GRAVEYARD,BANISHED,EXTRA_DECK,MAIN_MONSTER,SPELL_TRAP,FIELD_SPELL,EXTRA_MONSTER"),
    "set_zone_type",
    "get_zone_type"
);

ClassDB::bind_method(
    D_METHOD("_on_area_mouse_entered", "sender"),
    &Zone::_on_area_mouse_entered
);

ClassDB::bind_method(
    D_METHOD("_on_area_mouse_exited", "sender"),
    &Zone::_on_area_mouse_exited
);
}

Zone::Zone(){}
Zone::~Zone(){}

void Zone::set_max_size(int size) {
    max_size = size;
}

int Zone::get_max_size() const {
    return max_size;
}

bool Zone::add_card(Card* card) {
    if (max_size != -1 && cards.size() >= max_size)
        return false;

    cards.push_back(card);
    return true;
}

void Zone::remove_card(Card* card) {
    cards.erase(std::remove(cards.begin(), cards.end(), card), cards.end());
}

Card* Zone::get_card(int index) {
    if (index < 0 || index >= cards.size())
        return nullptr;

    return cards[index];
}

int Zone::get_card_count() const {
    return cards.size();
}

const std::vector<Card*>& Zone::get_cards() const {
    return cards;
}

void Zone::set_area(Area3D* p_area) {
    area = p_area;
}

Area3D* Zone::get_area() const {
    return area;
}

// void Zone::set_areview(Area3D* p_areview) {
//     areview = p_areview;
// }

// Area3D* Zone::get_areview() const {
//     return areview;
// }
void Zone::set_prefab(const Ref<PackedScene>& p_prefab) {
    prefab = p_prefab;
}

Ref<PackedScene> Zone::get_prefab() const {
    return prefab;
}
void Zone::_ready(){

    if (area) {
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
    }

    // if (areview) {
    //     areview->connect(
    //         "input_event",
    //         Callable(this, "_on_area_input_event").bind(areview)
    //     );
    // }


}
void Zone::set_uiselect(UISelect* p_uiselect) {
    uiselect = p_uiselect;
}

UISelect* Zone::get_uiselect() const {
    return uiselect;
}
void Zone::set_selected(bool value)
{selected = value;

UtilityFunctions::print("SET_SELECTED CALLED -> value: ", value);

if (!img) {
    UtilityFunctions::print("IMG NULL");
    return;
}

UtilityFunctions::print("IMG OK");

// lấy material đang dùng trong mesh
Ref<Material> mat = img->get_active_material(0);

if (mat.is_null()) {
    UtilityFunctions::print("ACTIVE MATERIAL NULL");
    return;
}

UtilityFunctions::print("ACTIVE MATERIAL FOUND");

// ép sang StandardMaterial3D
Ref<StandardMaterial3D> smat = mat;

if (smat.is_null()) {
    UtilityFunctions::print("NOT StandardMaterial3D");
    return;
}

UtilityFunctions::print("STANDARD MATERIAL OK");

// lưu màu ban đầu (chỉ lưu 1 lần)
if (!color_initialized)
{
    original_color = smat->get_albedo();
    color_initialized = true;

    UtilityFunctions::print(
        "SAVE ORIGINAL COLOR: ",
        original_color.r, ", ",
        original_color.g, ", ",
        original_color.b
    );
}

if (selected)
{
    UtilityFunctions::print("SET HIGHLIGHT GREEN");

    smat->set_albedo(Color(0.3, 1.0, 0.3, 1.0));
}
else
{
    UtilityFunctions::print("RESTORE ORIGINAL COLOR");

    smat->set_albedo(original_color);
}
}

bool Zone::is_selected() const
{
    return selected;
}
void Zone::set_img(MeshInstance3D* p_img) {
    img = p_img;
   
}

MeshInstance3D* Zone::get_img() {
    return img;
}

void Zone::set_select_callback(std::function<void(Zone*)> callback)
{
    select_callback = callback;
}

void Zone::trigger_select()
{
    if (select_callback)
        select_callback(this);
}
void Zone::set_game_controller(GameController* controller)
{
    gamecontroller = controller;
}

GameController* Zone::get_game_controller() const
{
    return gamecontroller;
}
// void Zone::set_event(GameEvent* p_event)
// {
//     event = p_event;
// }

// GameEvent* Zone::get_event() const
// {
//     return event;
// }
// ===== ZONE TYPE =====
void Zone::set_zone_type(int p_type) {
    zone_type = static_cast<ZoneType>(p_type);
}

int Zone::get_zone_type() const {
    return static_cast<int>(zone_type);
}

ZoneType Zone::get_zone_type_enum() const {
    return zone_type;
}

void Zone::set_zone_type_enum(ZoneType p_type) {
    zone_type = p_type;
}
void Zone::_on_area_input_event(
    Node* camera,
    Ref<InputEvent> event,
    Vector3 position,
    Vector3 normal,
    int32_t shape_idx,
    Area3D* clicked_area) {

    Ref<InputEventMouseButton> mouse = event;

    if (!mouse.is_valid()) return;
    if (!mouse->is_pressed()) return;
    if(!gamecontroller) return;
    if (mouse->get_button_index() != MouseButton::MOUSE_BUTTON_LEFT) return;

    UtilityFunctions::print("CLICK BUTTON LEFT");
   if(gamecontroller->is_selecting() && clicked_area==area){
  if(selected){
    trigger_select();
  }
    }else{
 if (clicked_area == area)
{
    ActionSystem* action_system = ActionSystem::get_singleton();
    if (!action_system)
        return;

    
    // if (!this->event)   
    //     return;

    action_system->execute(
        gamecontroller,
        this,      
        position  
    );

    return;
}

 // click review
    // else if (clicked_area == areview) {

    //     if (!uiselect) return;
    //     if (prefab.is_null()) return;
    //     if (cards.empty()) return;

    //     uiselect->show_select(cards, prefab);
    //      if (areview) {
    //         areview->set_visible(false);
    //     }
    // }
    }
    // click zone
   
}
void Zone::set_player(Player* p_player){
    player = p_player;
}

Player* Zone::get_player() const{
    return player;
}
void Zone::_on_area_mouse_entered(Area3D* sender)
{
    //--------------------------------
    // HOVER CARD AREA
    //--------------------------------
    if (sender == area)
    {
        UtilityFunctions::print("HOVER ZONE");

        //--------------------------------
        // CHECK ZONE TYPE
        //--------------------------------
        ZoneType t = get_zone_type_enum();

        if (!(t == ZoneType::DECK ||
              t == ZoneType::GRAVEYARD ||
              t == ZoneType::BANISHED ||
              t == ZoneType::EXTRA_DECK))
        {
            UtilityFunctions::print("Zone type NOT allowed");
            return;
        }

        UtilityFunctions::print("Zone type OK");

        //--------------------------------
        // CHECK CARDS
        //--------------------------------
        if (cards.empty())
        {
            UtilityFunctions::print("No cards in zone");
            return;
        }

        //--------------------------------
        // LẤY CARD CUỐI
        //--------------------------------
        Card* card = cards.back();

        if (!card)
        {
            UtilityFunctions::print("Last card NULL");
            return;
        }

        UtilityFunctions::print("Get last card OK");

        //--------------------------------
        // LẤY CARD DATA
        //--------------------------------
        Ref<CardData> card_data = card->get_stats().current.card_data;
        CardInfo* cardinfor = card->get_cardinfo();

        if (!cardinfor || !card_data.is_valid())
        {
            UtilityFunctions::print("CardInfo or CardData NULL");
            return;
        }

        UtilityFunctions::print("CardData OK");

        //--------------------------------
        // SET NAME
        //--------------------------------
        Label3D* name = cardinfor->get_name_label();
        if (name)
        {
            name->set_text(card_data->get_card_name());
        }

        //--------------------------------
        // SET DESCRIPTION
        //--------------------------------
        Label* desc = cardinfor->get_description_label();
        if (desc)
        {
            desc->set_text(card_data->get_description());
        }

        //--------------------------------
        // SET IMAGE
        //--------------------------------
        MeshInstance3D* info_img = cardinfor->get_img();
        if (!info_img)
        {
            UtilityFunctions::print("Info image NULL");
            return;
        }

        Ref<Texture2D> tex = card_data->get_img();
        if (tex.is_null())
        {
            UtilityFunctions::print("Texture NULL");
            return;
        }

        Ref<StandardMaterial3D> mat = memnew(StandardMaterial3D);
        mat->set_texture(StandardMaterial3D::TEXTURE_ALBEDO, tex);

        info_img->set_surface_override_material(0, mat);

        UtilityFunctions::print("Card preview updated");
    }
}
void Zone::_on_area_mouse_exited(Area3D* sender)
{
    //--------------------------------
    // EXIT CARD AREA
    //--------------------------------
    if (sender == area) {

    }
}
   