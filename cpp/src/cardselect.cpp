#include "cardselect.h"
#include "field.h"
#include "cardinfo.h"
#include "carddata.h"
#include "card.h"
CardSelect::CardSelect() {}
CardSelect::~CardSelect() {}

void CardSelect::_bind_methods() {

    // sprite
    ClassDB::bind_method(D_METHOD("set_sprite", "sprite"), &CardSelect::set_sprite);
    ClassDB::bind_method(D_METHOD("get_sprite"), &CardSelect::get_sprite);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "sprite", PROPERTY_HINT_NODE_TYPE, "Sprite2D"),
        "set_sprite",
        "get_sprite"
    );

   // card_data
ClassDB::bind_method(D_METHOD("set_card_data", "card_data"), &CardSelect::set_card_data);
ClassDB::bind_method(D_METHOD("get_card_data"), &CardSelect::get_card_data);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "card_data", PROPERTY_HINT_RESOURCE_TYPE, "CardData"),
    "set_card_data",
    "get_card_data"
);

    // cardinfo
    ClassDB::bind_method(D_METHOD("set_cardinfo", "cardinfo"), &CardSelect::set_cardinfo);
    ClassDB::bind_method(D_METHOD("get_cardinfo"), &CardSelect::get_cardinfo);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "cardinfo", PROPERTY_HINT_NODE_TYPE, "Node"),
        "set_cardinfo",
        "get_cardinfo"
    );

    // id
    ClassDB::bind_method(D_METHOD("set_id", "id"), &CardSelect::set_id);
    ClassDB::bind_method(D_METHOD("get_id"), &CardSelect::get_id);

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING, "id"),
        "set_id",
        "get_id"
    );

    // index
    ClassDB::bind_method(D_METHOD("set_index", "index"), &CardSelect::set_index);
    ClassDB::bind_method(D_METHOD("get_index"), &CardSelect::get_index);

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING, "index"),
        "set_index",
        "get_index"
    );

    // zone
    ClassDB::bind_method(D_METHOD("set_zone", "zone"), &CardSelect::set_zone);
    ClassDB::bind_method(D_METHOD("get_zone"), &CardSelect::get_zone);

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING, "zone"),
        "set_zone",
        "get_zone"
    );

    // label
    ClassDB::bind_method(D_METHOD("set_label", "label"), &CardSelect::set_label);
    ClassDB::bind_method(D_METHOD("get_label"), &CardSelect::get_label);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "label", PROPERTY_HINT_NODE_TYPE, "Label"),
        "set_label",
        "get_label"
    );

    // area
    ClassDB::bind_method(D_METHOD("set_area", "area"), &CardSelect::set_area);
    ClassDB::bind_method(D_METHOD("get_area"), &CardSelect::get_area);

    ADD_PROPERTY(
       PropertyInfo(Variant::OBJECT, "area", PROPERTY_HINT_NODE_TYPE, "Area2D"),
        "set_area",
        "get_area"
    );
    ClassDB::bind_method(D_METHOD("_on_area_mouse_entered"), &CardSelect::_on_area_mouse_entered);
ClassDB::bind_method(D_METHOD("_on_area_mouse_exited"), &CardSelect::_on_area_mouse_exited);
   ClassDB::bind_method(
        D_METHOD("_on_area_input_event",
                 "viewport",
                 "event",
                 "shape_idx",
                 "clicked_area"),
        &CardSelect::_on_area_input_event
    );
}

// sprite
void CardSelect::set_sprite(Sprite2D* p_sprite) {
    sprite = p_sprite;
}

Sprite2D* CardSelect::get_sprite() const {
    return sprite;
}

// id
void CardSelect::set_id(const String& p_id) {
    id = p_id;
}

String CardSelect::get_id() const {
    return id;
}

// index
void CardSelect::set_index(const String& p_index) {
    index = p_index;
}

String CardSelect::get_index() const {
    return index;
}

// zone
void CardSelect::set_zone(const String& p_zone) {
    zone = p_zone;
}

String CardSelect::get_zone() const {
    return zone;
}

void CardSelect::set_card_data(const Ref<CardData>& p_card_data) {
    card_data = p_card_data;

    
}

Ref<CardData> CardSelect::get_card_data() const {
    return card_data;
}

void CardSelect::set_cardinfo(CardInfo* p_cardinfo) {
    cardinfor = p_cardinfo;
}

CardInfo* CardSelect::get_cardinfo() const {
    return cardinfor;
}

void CardSelect::set_label(Label* p_label) {
    label = p_label;
}

Label* CardSelect::get_label() const {
    return label;
}

void CardSelect::set_area(Area2D* p_area) {
    area = p_area;
}

Area2D* CardSelect::get_area() const {
    return area;
}
void CardSelect::set_select_callback(std::function<void(CardSelect*)> cb) {
    select_callback = cb;
}
void CardSelect::trigger_select() {
    if (select_callback) {
        select_callback(this); 
    }
}
void CardSelect::_ready() {

  
area->set_pickable(true);
        area->connect(
            "input_event",
            Callable(this, "_on_area_input_event").bind(area)
        );

    area->connect(
        "mouse_entered",
        Callable(this, "_on_area_mouse_entered")
    );

    area->connect(
        "mouse_exited",
        Callable(this, "_on_area_mouse_exited")
    );
}


void CardSelect::_on_area_mouse_entered() {

 
    UtilityFunctions::print("Mouse entered");
    if (!cardinfor || !card_data.is_valid())
        return;

    // set name (Label3D)
    Label3D* name = cardinfor->get_name_label();
    if (name) {
        name->set_text(card_data->get_card_name());
    }

    // set description (Label 2D)
    Label* desc = cardinfor->get_description_label();
    if (desc) {
        desc->set_text(card_data->get_description());
    }

    // set image
    MeshInstance3D* info_img = cardinfor->get_img();
    if (!info_img)
        return;

    Ref<Texture2D> tex = card_data->get_img();
    if (tex.is_null())
        return;

    Ref<StandardMaterial3D> mat = memnew(StandardMaterial3D);
    mat->set_texture(StandardMaterial3D::TEXTURE_ALBEDO, tex);

    info_img->set_surface_override_material(0, mat);
}
void CardSelect::_on_area_input_event(
    Node* viewport,
    Ref<InputEvent> event,
    int32_t shape_idx,
    Area2D* clicked_area
) {
    UtilityFunctions::print("INPUT EVENT TRIGGERED");
  Ref<InputEventMouseButton> mouse = event;

    if (!mouse.is_valid()) return;
    if (!mouse->is_pressed()) return;
    if (mouse->get_button_index() != MouseButton::MOUSE_BUTTON_LEFT) return;

    UtilityFunctions::print("CLICK CARD SELECT ");

    if (clicked_area == area) {
        trigger_select();
    }
}
//--------------------------------
// SET CARD
//--------------------------------
void CardSelect::set_card(Card* p_card)
{
    card = p_card;
}

//--------------------------------
// GET CARD
//--------------------------------
Card* CardSelect::get_card() const
{
    return card;
}
void CardSelect::_on_area_mouse_exited() {

    
}