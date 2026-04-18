#include "gamelogic.h"
#include "card.h"
#include "carddata.h"
#include "zone.h"
#include "gamecontroller.h"
#include "field.h"
#include "cardinfo.h"
#include "gameevent.h"
#include "player.h"
#include "monstercarddata.h"
#include "deck.h"
#include "uicontroller.h"
#include <godot_cpp/variant/utility_functions.hpp>

GameLogic::GameLogic() {
}

GameLogic::~GameLogic() {
}

void GameLogic::_bind_methods() {
   

    ClassDB::bind_method(D_METHOD("calculate_damage", "attacker_id", "target_id"), &GameLogic::calculate_damage);
    ClassDB::bind_method(D_METHOD("play_animation", "anim_name", "entity_id"), &GameLogic::play_animation);

    ClassDB::bind_method(D_METHOD("set_card_prefab", "scene"), &GameLogic::set_card_prefab);
ClassDB::bind_method(D_METHOD("get_card_prefab"), &GameLogic::get_card_prefab);
ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "card_prefab", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"), "set_card_prefab", "get_card_prefab");
   
 ClassDB::bind_method(D_METHOD("set_controller", "controller"), &GameLogic::set_controller);
    ClassDB::bind_method(D_METHOD("get_controller"), &GameLogic::get_controller);
ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "controller", PROPERTY_HINT_NODE_TYPE, "GameController"),
                 "set_controller",
                 "get_controller");
//  ClassDB::bind_method(D_METHOD("set_gameevent", "event"), &GameLogic::set_gameevent);
//     ClassDB::bind_method(D_METHOD("get_gameevent"), &GameLogic::get_gameevent);

//     ADD_PROPERTY(
//         PropertyInfo(Variant::OBJECT, "gameevent", PROPERTY_HINT_NODE_TYPE, "GameEvent"),
//         "set_gameevent",
//         "get_gameevent"
//     );



ClassDB::bind_method(D_METHOD("set_ui_controller", "ui_controller"), &GameLogic::set_ui_controller);
ClassDB::bind_method(D_METHOD("get_ui_controller"), &GameLogic::get_ui_controller);

ADD_PROPERTY(
    PropertyInfo(Variant::OBJECT, "ui_controller", PROPERTY_HINT_NODE_TYPE, "UIController"),
    "set_ui_controller",
    "get_ui_controller"
);
}

void GameLogic::set_controller(GameController* gc) {
    controller = gc;
}

GameController* GameLogic::get_controller() const {
    return controller;
}
int GameLogic::calculate_damage(int attacker_id, int target_id) {


    return 0;
}
void GameLogic::play_animation(const String& anim_name, int entity_id) {

    UtilityFunctions::print("Play animation: ", anim_name, " on entity: ", entity_id);


}
void GameLogic::set_card_prefab(const Ref<PackedScene>& scene) {
    card_prefab = scene;
}

Ref<PackedScene> GameLogic::get_card_prefab() const {
    return card_prefab;
}
// void GameLogic::set_gameevent(GameEvent* p_event) {
//     gameevent = p_event;
// }

// GameEvent* GameLogic::get_gameevent() const {
//     return gameevent;
// }

void GameLogic::set_ui_controller(UIController* ui) {
    ui_controller = ui;
}

UIController* GameLogic::get_ui_controller() const {
    return ui_controller;
}
std::vector<Card*> GameLogic::create_cards_from_deck(
    const TypedArray<DeckEntry>& deck_entries, 
    CardInfo* cardinfo,
    Player* owner_player)
{
    std::vector<Card*> cards;

    if (card_prefab.is_null())
        return cards;

    for (int i = 0; i < deck_entries.size(); i++)
    {
        Ref<DeckEntry> entry = deck_entries[i];
        if (entry.is_null())
            continue;

        Ref<CardData> data = entry->get_card();
        int count = entry->get_count();

        if (data.is_null())
            continue;

        //--------------------------------
        //  tạo theo số lượng count
        //--------------------------------
        for (int j = 0; j < count; j++)
        {
            Node* node = card_prefab->instantiate();
            Card* card = Object::cast_to<Card>(node);

            if (!card)
                continue;

            //--------------------------------
            // set card data
            //--------------------------------
            card->set_card_data_base(data);

            //--------------------------------
            // set card owner
            //--------------------------------
            card->set_player(owner_player);

            //--------------------------------
            // set card info
            //--------------------------------
            card->set_cardinfo(cardinfo);

            //--------------------------------
            // set controller
            //--------------------------------
            card->set_game_controller(controller);

            //--------------------------------
            // set game event
            //--------------------------------
            // card->set_event(gameevent);

            //--------------------------------
            // texture
            //--------------------------------
            Ref<Texture2D> tex = data->get_img();
            if (!tex.is_null())
            {
                Ref<StandardMaterial3D> mat = memnew(StandardMaterial3D);
                mat->set_texture(StandardMaterial3D::TEXTURE_ALBEDO, tex);

                if (card->get_img())
                    card->get_img()->set_surface_override_material(0, mat);
            }

            cards.push_back(card);
        }
    }

    return cards;
}
void GameLogic::shuffle_cards(std::vector<Card*>& cards) {

    std::random_device rd;
    std::mt19937 g(rd());

    std::shuffle(cards.begin(), cards.end(), g);
}

void GameLogic::load_cards_to_deck(Zone* deck_zone, std::vector<Card*>& cards)
{
    if (!deck_zone || cards.empty())
    {
        UtilityFunctions::print("DECK LOAD FAILED: NULL OR EMPTY");
        return;
    }

    UtilityFunctions::print("=== LOAD CARDS TO DECK START ===");

    Transform3D base_transform = deck_zone->get_global_transform();

    //--------------------------------
    //  LẤY SHAPE DECK
    //--------------------------------
    Area3D* zone_area = deck_zone->get_area();
    CollisionShape3D* deck_col = nullptr;
    Ref<BoxShape3D> deck_shape;

    if (zone_area && zone_area->get_child_count() > 0)
    {
        deck_col = Object::cast_to<CollisionShape3D>(zone_area->get_child(0));

        if (deck_col)
        {
            deck_shape = deck_col->get_shape();
            UtilityFunctions::print("DECK SHAPE FOUND");
        }
    }

    //--------------------------------
    //  LẤY SIZE CARD ĐẦU TIÊN
    //--------------------------------
    float card_height = 0.01f;

    Card* first_card = cards[0];
    if (first_card)
    {
        Area3D* card_area = first_card->get_area();

        if (card_area && card_area->get_child_count() > 0)
        {
            CollisionShape3D* col =
                Object::cast_to<CollisionShape3D>(card_area->get_child(0));

            if (col)
            {
                Ref<BoxShape3D> shape = col->get_shape();

                if (shape.is_valid())
                {
                    card_height = shape->get_size().y;
                    UtilityFunctions::print("CARD HEIGHT: " + String::num(card_height));
                }
            }
        }
    }

    //--------------------------------
    // LOOP ADD CARD
    //--------------------------------
    for (int i = 0; i < cards.size(); i++)
    {
        Card* card = cards[i];
        if (!card) continue;

          //--------------------------------
    //  CHECK CARD DATA
    //--------------------------------
    Ref<CardData> data = card->get_card_data_base();
    if (data.is_null()) {
        UtilityFunctions::print("CARD DATA NULL");
        continue;
    }

    MonsterCard* monster = Object::cast_to<MonsterCard>(data.ptr());
    if (monster) {
        UtilityFunctions::print("MONSTER CARD");
       //--------------------------------
    //  CHECK EXTRA DECK
    //--------------------------------
    if (monster->is_extra_deck()) {
        UtilityFunctions::print("EXTRA DECK CARD → SKIP OR MOVE");

        // 👉 nếu bạn có extra deck zone
        // extra_deck_zone->add_child(card);
        // continue;

        continue; // bỏ qua không add vào main deck
    }
    }

    
        UtilityFunctions::print("ADDING CARD INDEX: " + String::num_int64(i));

        deck_zone->add_child(card);
        deck_zone->add_card(card);
        card->set_zone(deck_zone);

        //--------------------------------
        //  SET POSITION
        //--------------------------------
        Transform3D t = base_transform;
        t.origin.y += i * card_height;

        card->set_global_transform(t);

        UtilityFunctions::print(
            "CARD POS Y: " + String::num(t.origin.y)
        );

        //--------------------------------
        //  UPDATE SHAPE DECK
        //--------------------------------
        if (deck_shape.is_valid())
        {
            Vector3 size = deck_shape->get_size();

            size.y = ((i + 1) * card_height) + 0.01f;

            deck_shape->set_size(size);
          if (zone_area)
{
    Vector3 pos = zone_area->get_position();

    pos.y = size.y * 0.5f;

    zone_area->set_position(pos);

    UtilityFunctions::print(
        "AREA MOVED Y: " + String::num(pos.y)
    );
}
            UtilityFunctions::print(
                "DECK HEIGHT UPDATED: " + String::num(size.y)
            );
        }
    }

    UtilityFunctions::print("=== LOAD CARDS TO DECK DONE ===");
}

void GameLogic::load_cards_to_extra_deck(Zone* extra_zone, std::vector<Card*>& cards)
{
    if (!extra_zone || cards.empty())
    {
        UtilityFunctions::print("EXTRA DECK LOAD FAILED: NULL OR EMPTY");
        return;
    }

    UtilityFunctions::print("=== LOAD CARDS TO EXTRA DECK START ===");

    Transform3D base_transform = extra_zone->get_global_transform();

    //--------------------------------
    //  LẤY SHAPE EXTRA DECK
    //--------------------------------
    Area3D* zone_area = extra_zone->get_area();
    CollisionShape3D* deck_col = nullptr;
    Ref<BoxShape3D> deck_shape;

    if (zone_area && zone_area->get_child_count() > 0)
    {
        deck_col = Object::cast_to<CollisionShape3D>(zone_area->get_child(0));

        if (deck_col)
        {
            deck_shape = deck_col->get_shape();
            UtilityFunctions::print("EXTRA DECK SHAPE FOUND");
        }
    }

    //--------------------------------
    //  LẤY SIZE CARD
    //--------------------------------
    float card_height = 0.01f;

    Card* first_card = cards[0];
    if (first_card)
    {
        Area3D* card_area = first_card->get_area();

        if (card_area && card_area->get_child_count() > 0)
        {
            CollisionShape3D* col =
                Object::cast_to<CollisionShape3D>(card_area->get_child(0));

            if (col)
            {
                Ref<BoxShape3D> shape = col->get_shape();

                if (shape.is_valid())
                {
                    card_height = shape->get_size().y;
                    UtilityFunctions::print("CARD HEIGHT: " + String::num(card_height));
                }
            }
        }
    }

    //--------------------------------
    // LOOP ADD EXTRA DECK CARD
    //--------------------------------
    int extra_index = 0;

    for (int i = 0; i < cards.size(); i++)
    {
        Card* card = cards[i];
        if (!card) continue;

        //--------------------------------
        //  CHECK CARD DATA
        //--------------------------------
        Ref<CardData> data = card->get_card_data_base();
        if (data.is_null()) {
            UtilityFunctions::print("CARD DATA NULL");
            continue;
        }

        MonsterCard* monster = Object::cast_to<MonsterCard>(data.ptr());
        if (!monster) {
            continue;
        }

        //--------------------------------
        // CHỈ LẤY EXTRA DECK
        //--------------------------------
        if (!monster->is_extra_deck()) {
            continue;
        }

        UtilityFunctions::print("ADDING EXTRA CARD INDEX: " + String::num_int64(extra_index));

        extra_zone->add_child(card);
        extra_zone->add_card(card);
        card->set_zone(extra_zone);

        //--------------------------------
        // SET POSITION (stack)
        //--------------------------------
        Transform3D t = base_transform;

        //  extra deck thường xếp thấp hơn main deck
        t.origin.y += extra_index * (card_height * 0.8f);

        card->set_global_transform(t);

        UtilityFunctions::print(
            "EXTRA CARD POS Y: " + String::num(t.origin.y)
        );

        //--------------------------------
        //  UPDATE SHAPE
        //--------------------------------
        if (deck_shape.is_valid())
        {
            Vector3 size = deck_shape->get_size();

            size.y = ((extra_index + 1) * card_height * 0.8f) + 0.01f;

            deck_shape->set_size(size);

            if (zone_area)
            {
                Vector3 pos = zone_area->get_position();
                pos.y = size.y * 0.5f;
                zone_area->set_position(pos);

                UtilityFunctions::print(
                    "EXTRA AREA MOVED Y: " + String::num(pos.y)
                );
            }

            UtilityFunctions::print(
                "EXTRA DECK HEIGHT UPDATED: " + String::num(size.y)
            );
        }

        extra_index++;
    }

    UtilityFunctions::print("=== LOAD CARDS TO EXTRA DECK DONE ===");
}

void GameLogic::roll_dice(
    Node3D* dice,
    float duration,
    Player* turn_player
) {
    if (!dice || !turn_player) return;

    // ===== LẤY HAND ZONE =====
    Field* turn_field = turn_player->get_player_field();
    if (!turn_field || !turn_field->get_hand_zone()) return;

    Vector3 start_pos = turn_field->get_hand_zone()->get_global_transform().origin;
    dice->set_global_position(start_pos);

    // ===== RANDOM =====
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> dist_int(1, 6);
    std::uniform_real_distribution<float> dist_float(0.0f, 360.0f);

    int result = dist_int(gen);

    // ===== MAP ROTATION =====
    auto get_rotation = [](int value) -> Vector3 {
        switch(value) {
            case 1: return Vector3(Math::deg_to_rad(90.0f), 0.0f, 0.0f);
            case 2: return Vector3(0.0f, 0.0f, Math::deg_to_rad(270.0f));
            case 3: return Vector3(Math::deg_to_rad(180.0f), 0.0f, 0.0f);
            case 4: return Vector3(0.0f, 0.0f, Math::deg_to_rad(90.0f));
            case 5: return Vector3(0.0f, 0.0f, 0.0f);
            case 6: return Vector3(Math::deg_to_rad(270.0f), 0.0f, 0.0f);
        }
        return Vector3();
    };

    Vector3 target_rot = get_rotation(result);

    // ===== HƯỚNG DI CHUYỂN =====
    float dir = (turn_player == controller->get_player_deck_owner()) ? -1.0f : 1.0f;

    Vector3 end_pos = start_pos + Vector3(1.4f * dir, 0.0f, 0.0f);

    // ===== SPIN =====
    Vector3 spin_rot(
        Math::deg_to_rad(720.0f + dist_float(gen)),
        Math::deg_to_rad(720.0f + dist_float(gen)),
        Math::deg_to_rad(720.0f + dist_float(gen))
    );

    // ===== TWEEN =====
    Ref<Tween> tween = dice->create_tween();
    tween->set_parallel(true);

    // MOVE
    tween->tween_property(dice, "position", end_pos, duration)
        ->set_trans(Tween::TRANS_QUAD)
        ->set_ease(Tween::EASE_IN_OUT);

    // ROTATION (QUATERNION)
    Quaternion start_q = dice->get_quaternion();
    Quaternion target_q = Quaternion::from_euler(target_rot);

    tween->tween_method(
        callable_mp(this, &GameLogic::_on_tween_quaternion).bind(dice),
        start_q,
        target_q,
        duration
    );

    // CALLBACK
    tween->tween_callback(
        callable_mp(this, &GameLogic::_on_dice_finished)
            .bind(dice, target_rot, result)
    );
}

void GameLogic::roll_coin(
    Node3D* coin,
    float duration,
    Player* turn_player
) {
    if (!coin || !turn_player) return;

    Field* turn_field = turn_player->get_player_field();
    if (!turn_field || !turn_field->get_hand_zone()) return;

    Vector3 start_pos = turn_field->get_hand_zone()->get_global_transform().origin;
    coin->set_global_position(start_pos);

    // ===== RANDOM 2 MẶT =====
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist_int(0, 1);

    int result = dist_int(gen);

    auto get_rotation = [](int value) -> Vector3 {
        if (value == 0) {
            return Vector3(
                Math::deg_to_rad(-3.0f),
                Math::deg_to_rad(-3.0f),
                Math::deg_to_rad(10.0f)
            );
        } else {
            return Vector3(
                Math::deg_to_rad(3.0f),
                Math::deg_to_rad(3.0f),
                Math::deg_to_rad(170.0f)
            );
        }
    };

    Vector3 target_rot = get_rotation(result);

    // ===== MOVE =====
    float dir = (turn_player == controller->get_player_deck_owner()) ? -1.0f : 1.0f;
    Vector3 end_pos = start_pos + Vector3(1.4f * dir, 0.0f, 0.0f);

    // ===== SPIN (GLOBAL ROTATION) =====
    Vector3 start_rot = coin->get_global_rotation();

    std::uniform_real_distribution<float> dist_float(0.0f, 360.0f);

    Vector3 spin_rot(
        start_rot.x + Math::deg_to_rad(720.0f + dist_float(gen)),
        start_rot.y + Math::deg_to_rad(720.0f + dist_float(gen)),
        start_rot.z + Math::deg_to_rad(720.0f + dist_float(gen))
    );

    Ref<Tween> tween = coin->create_tween();
    tween->set_parallel(true);

    // MOVE
    tween->tween_property(coin, "global_position", end_pos, duration)
        ->set_trans(Tween::TRANS_QUAD)
        ->set_ease(Tween::EASE_IN_OUT);

    // ROTATE GLOBAL
    tween->tween_property(coin, "global_rotation", spin_rot, duration)
        ->set_trans(Tween::TRANS_QUAD)
        ->set_ease(Tween::EASE_OUT);

Ref<Tween> chained = tween->chain();

chained->tween_callback(
    callable_mp(this, &GameLogic::_on_coin_finished)
        .bind(coin, target_rot, result)
);
}
void GameLogic::_on_tween_quaternion(Quaternion q,Node3D* dice) {
    dice->set_quaternion(q);
}
void GameLogic::_on_dice_finished(Node3D* dice, Vector3 target_rot, int result) {
    if (dice) {
        // đảm bảo đúng mặt cuối
        dice->set_rotation(target_rot);
    }

    UtilityFunctions::print("🎲 Dice result: ", result);
    Node3D* coin = controller->get_coin();
if (coin) {
    roll_coin(coin, 1.5f, controller->get_player_deck_owner());
}
}
void GameLogic::_on_coin_finished(Node3D* coin, Vector3 target_rot, int result) {
    if (!coin) return;

    // ÉP CHUẨN FINAL
    coin->set_global_rotation(target_rot);

    UtilityFunctions::print(
        " Coin result: ", result,
        " | Global Rotation: ",
        coin->get_global_rotation()
    );
}

// void GameLogic::_on_coin_spin(Quaternion q, Node3D* coin) {
//     if (!coin) return;
//     coin->set_quaternion(q);
// }

// void GameLogic::_on_coin_snap(Quaternion q, Node3D* coin) {
//     if (!coin) return;
//     coin->set_quaternion(q);
// }
void GameLogic::arrange_hand_cards(Zone* hand_zone, float max_width) {

    const std::vector<Card*>& cards = hand_zone->get_cards();
    int card_count = cards.size();

    if (card_count == 0)
        return;

    float card_width = 1.0f;

    //--------------------------------
    // GET CARD WIDTH
    //--------------------------------
    Card* first_card = cards[0];
    Area3D* area = first_card->get_area();

    if (area && area->get_child_count() > 0) {

        CollisionShape3D* col =
            Object::cast_to<CollisionShape3D>(area->get_child(0));

        if (col) {

            Ref<BoxShape3D> shape = col->get_shape();

            if (shape.is_valid())
                card_width = shape->get_size().z;
        }
    }

    //--------------------------------
    // SPACING
    //--------------------------------
    float spacing = card_width;

    if (card_count > 1) {

        float max_spacing = (max_width - card_width) / (card_count - 1);

        if (max_spacing < spacing)
            spacing = max_spacing;
    }

    //--------------------------------
    // WIDTH
    //--------------------------------
    float total_width = spacing * (card_count - 1);
    float start_x = -total_width * 0.5f;

    Transform3D base = hand_zone->get_global_transform();

    //--------------------------------
    // CHECK OWNER
    //--------------------------------
    Player* owner = first_card->get_player();
    bool is_enemy_hand = false;

    GameController* gc = get_controller();

    if (gc && owner) {

        Player* enemy_player = gc->get_enemy_field_owner();

        if (owner == enemy_player)
            is_enemy_hand = true;
    }

    //--------------------------------
    // ARRANGE
    //--------------------------------
    for (int i = 0; i < card_count; i++) {

        int index = i;

        // đảo thứ tự cho player (giữ nguyên logic bạn)
        if (!is_enemy_hand)
            index = card_count - 1 - i;

        Card* card = cards[index];
        if (!card) continue;

        //--------------------------------
        // POSITION
        //--------------------------------
        Vector3 pos = base.origin;

        pos.z += start_x + spacing * i;

        //  QUAN TRỌNG: lá sau đè lên lá trước
        pos.y += index * 0.001f;

        //--------------------------------
        // TWEEN MOVE
        //--------------------------------
        Ref<Tween> tween = card->create_tween();

        tween->tween_property(
            card,
            "global_transform:origin",
            pos,
            0.35
        );
    }
}

void GameLogic::draw_starting_hand(Field* field, int count) {

    if (!field)
        return;

    Zone* deck = field->get_deck_zone();
    Zone* hand_zone = field->get_hand_zone();

    if (!deck || !hand_zone)
        return;

    std::vector<Card*>& deck_cards =
        const_cast<std::vector<Card*>&>(deck->get_cards());

    int draw_count = MIN(count, (int)deck_cards.size());

    //--------------------------------
    // GET ZONE WIDTH
    //--------------------------------

    float zone_width = 5.0f;

    Area3D* zone_area = hand_zone->get_area();

    if (zone_area && zone_area->get_child_count() > 0) {

        CollisionShape3D* col =
            Object::cast_to<CollisionShape3D>(zone_area->get_child(0));

        if (col) {

            Ref<BoxShape3D> shape = col->get_shape();

            if (shape.is_valid())
                zone_width = shape->get_size().z;
        }
    }

    //--------------------------------
    // BASE TRANSFORMS
    //--------------------------------

    Transform3D deck_tf = deck->get_global_transform();
    Transform3D base = hand_zone->get_global_transform();

    //--------------------------------
    // CARD COUNT
    //--------------------------------

    const std::vector<Card*>& cards = hand_zone->get_cards();

    int start_count = cards.size();
    int final_count = start_count + draw_count;

    //--------------------------------
    // GET CARD WIDTH
    //--------------------------------

    float card_width = 1.0f;
    Card* width_card = nullptr;

    if (start_count > 0)
        width_card = cards[0];
    else if (!deck_cards.empty())
        width_card = deck_cards.back();

    if (width_card) {

        Area3D* area = width_card->get_area();

        if (area && area->get_child_count() > 0) {

            CollisionShape3D* col =
                Object::cast_to<CollisionShape3D>(area->get_child(0));

            if (col) {

                Ref<BoxShape3D> shape = col->get_shape();

                if (shape.is_valid())
                    card_width = shape->get_size().z;
            }
        }
    }

    //--------------------------------
    // SPACING
    //--------------------------------

    float spacing = card_width;

    if (final_count > 1) {

        float max_spacing =
            (zone_width - card_width) / (final_count - 1);

        spacing = MIN(spacing, max_spacing);
    }

    //--------------------------------
    // WIDTH
    //--------------------------------

    float total_width = spacing * (final_count - 1);
    float start_x = -total_width * 0.5f;

    //--------------------------------
    // CHECK OWNER
    //--------------------------------

    bool is_enemy_hand = false;

    if (start_count > 0) {

        Player* owner = cards[0]->get_player();
        GameController* gc = get_controller();

        if (gc && owner) {

            Player* enemy_player = gc->get_enemy_field_owner();

            if (owner == enemy_player)
                is_enemy_hand = true;
        }
    }

    //--------------------------------
    // 1 ARRANGE EXISTING CARDS FIRST
    //--------------------------------

    for (int i = 0; i < start_count; i++) {

        int index = i;

        if (!is_enemy_hand)
            index = final_count - 1 - i;

        Card* card = cards[i];

        Vector3 pos = base.origin;
        pos.z += start_x + spacing * index;

        //  THÊM: đảm bảo lá sau đè lên lá trước
        pos.y -= index * 0.001f;

        Ref<Tween> tween = card->create_tween();

        tween->tween_property(
            card,
            "global_transform:origin",
            pos,
            0.35
        );
    }

    //--------------------------------
    // 2 DRAW NEW CARDS
    //--------------------------------

    for (int i = 0; i < draw_count; i++) {

        Card* card = deck_cards.back();
        deck_cards.pop_back();

        deck->remove_card(card);

        if (card->get_parent())
            card->get_parent()->remove_child(card);

        hand_zone->add_child(card);
        hand_zone->add_card(card);

        card->set_zone(hand_zone);

        //--------------------------------
        // START FROM DECK
        //--------------------------------

        card->set_global_transform(deck_tf);

        //--------------------------------
        // SLOT INDEX
        //--------------------------------

        int future_index = start_count + i;
        int index = future_index;

        if (!is_enemy_hand)
            index = final_count - 1 - future_index;

        //--------------------------------
        // TARGET POSITION
        //--------------------------------
 if (!card) return;

    Vector3 local_rot = card->get_rotation_degrees();
    Vector3 global_rot = card->get_global_rotation_degrees();


    UtilityFunctions::print(
        "Local Rotation: (" +
        String::num(local_rot.x) + ", " +
        String::num(local_rot.y) + ", " +
        String::num(local_rot.z) + ")"
    );
    UtilityFunctions::print(
        "Global Rotation: (" +
        String::num(global_rot.x) + ", " +
        String::num(global_rot.y) + ", " +
        String::num(global_rot.z) + ")"
    );
   
        Vector3 pos = base.origin;
        pos.z += start_x + spacing * index;

        //  THÊM: đảm bảo lá sau đè lên lá trước
          pos.y -= index * 0.001f;
       

        //--------------------------------
        // TWEEN
        //--------------------------------

        Ref<Tween> tween = card->create_tween();

        tween->tween_interval(i * 0.15);

        tween->tween_property(
            card,
            "global_transform:origin",
            pos,
            0.45
        );

        tween->parallel()->tween_property(
            card,
            "rotation_degrees:x",
            180.0,
            0.45
        );
    }
}
void GameLogic::move_card_to_zone(Card* card, Zone* target_zone)
{
    if (!card || !target_zone) return;

    Zone* old_zone = card->get_zone();

    if (old_zone)
        old_zone->remove_card(card);

    if (card->get_parent())
        card->get_parent()->remove_child(card);

    target_zone->add_child(card);
    target_zone->add_card(card);

    card->set_zone(target_zone);
}

void GameLogic::send_card_to_grave(Card* card, Zone* grave)
{
    if (!card || !grave)
    {
        UtilityFunctions::print("❌ SEND TO GRAVE FAILED: NULL");
        return;
    }

    UtilityFunctions::print("=== SEND TO GRAVE START ===");

    //--------------------------------
    // REMOVE FROM OLD ZONE
    //--------------------------------
    Zone* old_zone = card->get_zone();
    if (old_zone)
    {
        old_zone->remove_card(card);
        UtilityFunctions::print("Removed from old zone");
    }

    if (card->get_parent())
    {
        card->get_parent()->remove_child(card);
        UtilityFunctions::print("Removed from old parent");
    }

    //--------------------------------
    // ADD TO GRAVE
    //--------------------------------
    grave->add_child(card);
    grave->add_card(card);
    card->set_zone(grave);
    UtilityFunctions::print("Added to grave");

    //--------------------------------
    // BASE TRANSFORM & SHAPE
    //--------------------------------
    Transform3D base_transform = grave->get_global_transform();

    Area3D* zone_area = grave->get_area();
    CollisionShape3D* col = nullptr;
    Ref<BoxShape3D> shape;

    if (zone_area && zone_area->get_child_count() > 0)
    {
        col = Object::cast_to<CollisionShape3D>(zone_area->get_child(0));
        if (col)
        {
            shape = col->get_shape();
        }
    }

    //--------------------------------
    // CARD HEIGHT
    //--------------------------------
    float card_height = 0.01f;
    Area3D* card_area = card->get_area();
    if (card_area && card_area->get_child_count() > 0)
    {
        CollisionShape3D* c = Object::cast_to<CollisionShape3D>(card_area->get_child(0));
        if (c)
        {
            Ref<BoxShape3D> s = c->get_shape();
            if (s.is_valid())
                card_height = s->get_size().y;
        }
    }

    //--------------------------------
    // CALC INDEX + POSITION
    //--------------------------------
    const std::vector<Card*>& cards = grave->get_cards();
    int index = cards.size() - 1;
    Vector3 target_pos = base_transform.origin;
    target_pos.y += index * card_height;

    //--------------------------------
    // TWEEN ROTATION SMART
    //--------------------------------
    Vector3 current_rot = card->get_rotation_degrees();
    Vector3 target_rot(180, 0, 0); // lật bài xuống

    // Normalize & shortest delta
    auto normalize_deg = [](float deg) -> float {
        float d = fmod(deg + 180.0f, 360.0f);
        if (d < 0) d += 360.0f;
        return d - 180.0f;
    };

    auto shortest_delta = [&](float curr, float tgt) -> float {
        float curr_n = normalize_deg(curr);
        float tgt_n = normalize_deg(tgt);
        float delta = fmod(tgt_n - curr_n + 180.0f, 360.0f);
        if (delta < 0) delta += 360.0f;
        delta -= 180.0f;
        return delta;
    };

    float delta_x = shortest_delta(current_rot.x, target_rot.x);
    float delta_y = shortest_delta(current_rot.y, target_rot.y);
    float delta_z = shortest_delta(current_rot.z, target_rot.z);

    bool diff_x = Math::abs(delta_x) > 0.01f;
    bool diff_y = Math::abs(delta_y) > 0.01f;
    bool diff_z = Math::abs(delta_z) > 0.01f;
    int diff_count = (int)diff_x + (int)diff_y + (int)diff_z;

    //--------------------------------
    // CREATE TWEEN
    //--------------------------------
    Ref<Tween> tween = card->create_tween();

    // Tween position
    tween->tween_property(card, "global_transform:origin", target_pos, 0.45);

    // Tween rotation thông minh
    if (diff_count == 1)
    {
        if (diff_x) tween->parallel()->tween_property(card, "rotation_degrees:x", target_rot.x, 0.45);
        if (diff_y) tween->parallel()->tween_property(card, "rotation_degrees:y", target_rot.y, 0.45);
        if (diff_z) tween->parallel()->tween_property(card, "rotation_degrees:z", target_rot.z, 0.45);
    }
    else if (diff_count > 1)
    {
        tween->parallel()->tween_property(card, "rotation_degrees", target_rot, 0.45);
    }
    else
    {
        UtilityFunctions::print("Rotation already correct, no tween needed");
    }

    tween->set_trans(Tween::TRANS_SINE);
    tween->set_ease(Tween::EASE_OUT);

    //--------------------------------
    // UPDATE GRAVE SHAPE
    //--------------------------------
    if (shape.is_valid())
    {
        Vector3 size = shape->get_size();
        size.y = ((index + 1) * card_height) + 0.05f;
        shape->set_size(size);

        if (zone_area)
        {
            Vector3 pos = zone_area->get_position();
            pos.y = size.y * 0.5f;
            zone_area->set_position(pos);
        }
    }

    UtilityFunctions::print("=== SEND TO GRAVE DONE ===");
}
void GameLogic::send_cards_to_grave(const std::vector<Card*>& cards, Zone* grave)
{
    if (!grave)
        return;

    UtilityFunctions::print("=== SEND CARDS TO GRAVE START ===");

    //--------------------------------
    // BASE TRANSFORM & SHAPE
    //--------------------------------
    Transform3D base_transform = grave->get_global_transform();

    Area3D* zone_area = grave->get_area();
    CollisionShape3D* col = nullptr;
    Ref<BoxShape3D> shape;
    if (zone_area && zone_area->get_child_count() > 0)
    {
        col = Object::cast_to<CollisionShape3D>(zone_area->get_child(0));
        if (col)
            shape = col->get_shape();
    }

    //--------------------------------
    // LOOP CARDS
    //--------------------------------
    int start_index = grave->get_cards().size();

    for (size_t i = 0; i < cards.size(); i++)
    {
        Card* card = cards[i];
        if (!card)
            continue;

        //--------------------------------
        // REMOVE FROM OLD ZONE
        //--------------------------------
        Zone* old_zone = card->get_zone();
        if (old_zone)
        {
            old_zone->remove_card(card);
            UtilityFunctions::print("Removed from old zone");
        }

        if (card->get_parent())
        {
            card->get_parent()->remove_child(card);
            UtilityFunctions::print("Removed from old parent");
        }

        //--------------------------------
        // ADD TO GRAVE
        //--------------------------------
        grave->add_child(card);
        grave->add_card(card);
        card->set_zone(grave);
        UtilityFunctions::print("Added to grave");

        //--------------------------------
        // CARD HEIGHT
        //--------------------------------
        float card_height = 0.01f;
        Area3D* card_area = card->get_area();
        if (card_area && card_area->get_child_count() > 0)
        {
            CollisionShape3D* c = Object::cast_to<CollisionShape3D>(card_area->get_child(0));
            if (c)
            {
                Ref<BoxShape3D> s = c->get_shape();
                if (s.is_valid())
                    card_height = s->get_size().y;
            }
        }

        //--------------------------------
        // CALC POSITION
        //--------------------------------
        int index = start_index + i;
        Vector3 target_pos = base_transform.origin;
        target_pos.y += index * card_height;

        //--------------------------------
        // SMART ROTATION
        //--------------------------------
        Vector3 current_rot = card->get_rotation_degrees();
        Vector3 target_rot(180, 0, 0); // lật bài xuống

        auto normalize_deg = [](float deg) -> float {
            float d = fmod(deg + 180.0f, 360.0f);
            if (d < 0) d += 360.0f;
            return d - 180.0f;
        };

        auto shortest_delta = [&](float curr, float tgt) -> float {
            float curr_n = normalize_deg(curr);
            float tgt_n = normalize_deg(tgt);
            float delta = fmod(tgt_n - curr_n + 180.0f, 360.0f);
            if (delta < 0) delta += 360.0f;
            delta -= 180.0f;
            return delta;
        };

        float delta_x = shortest_delta(current_rot.x, target_rot.x);
        float delta_y = shortest_delta(current_rot.y, target_rot.y);
        float delta_z = shortest_delta(current_rot.z, target_rot.z);

        bool diff_x = Math::abs(delta_x) > 0.01f;
        bool diff_y = Math::abs(delta_y) > 0.01f;
        bool diff_z = Math::abs(delta_z) > 0.01f;
        int diff_count = (int)diff_x + (int)diff_y + (int)diff_z;

        //--------------------------------
        // CREATE TWEEN
        //--------------------------------
        Ref<Tween> tween = card->create_tween();
        tween->tween_property(card, "global_transform:origin", target_pos, 0.45);

        if (diff_count == 1)
        {
            if (diff_x) tween->parallel()->tween_property(card, "rotation_degrees:x", target_rot.x, 0.45);
            if (diff_y) tween->parallel()->tween_property(card, "rotation_degrees:y", target_rot.y, 0.45);
            if (diff_z) tween->parallel()->tween_property(card, "rotation_degrees:z", target_rot.z, 0.45);
        }
        else if (diff_count > 1)
        {
            tween->parallel()->tween_property(card, "rotation_degrees", target_rot, 0.45);
        }

        tween->set_trans(Tween::TRANS_SINE);
        tween->set_ease(Tween::EASE_OUT);
    }

    //--------------------------------
    // UPDATE GRAVE SHAPE
    //--------------------------------
    if (shape.is_valid())
    {
        float total_height = (grave->get_cards().size()) * 0.01f;
        Vector3 size = shape->get_size();
        size.y = total_height + 0.01f;
        shape->set_size(size);

        if (zone_area)
        {
            Vector3 pos = zone_area->get_position();
            pos.y = size.y * 0.5f;
            zone_area->set_position(pos);
        }
    }

    UtilityFunctions::print("=== SEND CARDS TO GRAVE DONE ===");
}
void GameLogic::play_summon_animation(Card* card, Zone* zone)
{
    if (!card || !zone) return;

   Transform3D end = zone->get_global_transform();
UtilityFunctions::print("ZONE GLOBAL TRANSFORM: ", end);

//--------------------------------
// LẤY HEIGHT ZONE
//--------------------------------
float zone_height = 0.0f;
Area3D* zone_area = zone->get_area();

if (zone_area) {
    UtilityFunctions::print("ZONE AREA EXISTED");

    // In ra vị trí toàn cục của zone_area
    Transform3D zone_area_transform = zone_area->get_global_transform();
    Vector3 zone_area_position = zone_area_transform.origin;
    UtilityFunctions::print("ZONE AREA GLOBAL POSITION: ", zone_area_position);

    // In ra số lượng children
    int child_count = zone_area->get_child_count();
    UtilityFunctions::print("ZONE AREA CHILD COUNT: ", child_count);

    // Nếu có child là CollisionShape3D thì in size luôn
    if (child_count > 0) {
        if (CollisionShape3D* col = Object::cast_to<CollisionShape3D>(zone_area->get_child(0))) {
            Ref<BoxShape3D> shape = col->get_shape();
            if (shape.is_valid()) {
                zone_height = shape->get_size().y;
                UtilityFunctions::print("ZONE HEIGHT: ", zone_height);
            } else {
                UtilityFunctions::print("ZONE AREA CHILD SHAPE INVALID");
            }
        } else {
            UtilityFunctions::print("ZONE AREA CHILD 0 NOT CollisionShape3D");
        }
    }
} else {
    UtilityFunctions::print("ZONE AREA IS NULL");
}
//--------------------------------
// LẤY HEIGHT CARD
//--------------------------------
float card_height = 0.0f;
Area3D* card_area = card->get_area();
if (card_area && card_area->get_child_count() > 0)
{
    UtilityFunctions::print("CARD AREA CHILD COUNT: ", card_area->get_child_count());
    if (CollisionShape3D* col = Object::cast_to<CollisionShape3D>(card_area->get_child(0)))
    {
        Ref<BoxShape3D> shape = col->get_shape();
        if (shape.is_valid())
        {
            card_height = shape->get_size().y;
            UtilityFunctions::print("CARD HEIGHT: ", card_height);
        }
        else
        {
            UtilityFunctions::print("CARD SHAPE INVALID");
        }
    }
    else
    {
        UtilityFunctions::print("CARD CHILD 0 NOT CollisionShape3D");
    }
}
else
{
    UtilityFunctions::print("CARD AREA NULL OR NO CHILDREN");
}

    //--------------------------------
    // OFFSET Y (ĐẶT TRÊN MẶT ZONE)
    //--------------------------------
    Vector3 target_pos = end.origin;
    target_pos.y += zone_height + card_height;

    UtilityFunctions::print("=== PLAY SUMMON ANIMATION ===");
    UtilityFunctions::print("Current Position: " +
        String::num(card->get_global_transform().origin.x) + ", " +
        String::num(card->get_global_transform().origin.y) + ", " +
        String::num(card->get_global_transform().origin.z));
    UtilityFunctions::print("Target Position: " +
        String::num(target_pos.x) + ", " +
        String::num(target_pos.y) + ", " +
        String::num(target_pos.z));

    //--------------------------------
    // SMART ROTATION: normalize & shortest delta
    //--------------------------------
    Vector3 current_rot = card->get_rotation_degrees();
    Vector3 target_rot(180, 0, 0); // lật bài xuống

    auto normalize_deg = [](float deg) -> float {
        float d = fmod(deg + 180.0f, 360.0f);
        if (d < 0) d += 360.0f;
        return d - 180.0f;
    };

    auto shortest_delta = [&](float curr, float tgt) -> float {
        float curr_n = normalize_deg(curr);
        float tgt_n = normalize_deg(tgt);
        float delta = fmod(tgt_n - curr_n + 180.0f, 360.0f);
        if (delta < 0) delta += 360.0f;
        delta -= 180.0f;
        return delta;
    };

    float delta_x = shortest_delta(current_rot.x, target_rot.x);
    float delta_y = shortest_delta(current_rot.y, target_rot.y);
    float delta_z = shortest_delta(current_rot.z, target_rot.z);

    bool diff_x = Math::abs(delta_x) > 0.01f;
    bool diff_y = Math::abs(delta_y) > 0.01f;
    bool diff_z = Math::abs(delta_z) > 0.01f;

    int diff_count = (int)diff_x + (int)diff_y + (int)diff_z;

    UtilityFunctions::print("Different axes count: " + String::num_int64(diff_count));

    //--------------------------------
    // TWEEN (MOVE + ROTATE THÔNG MINH)
    //--------------------------------
    Ref<Tween> tween = card->create_tween();

    // Tween position
    tween->tween_property(card, "global_transform:origin", target_pos, 0.5);

    // Tween rotation thông minh
    if (diff_count == 1)
    {
        if (diff_x) tween->parallel()->tween_property(card, "rotation_degrees:x", target_rot.x, 0.5);
        if (diff_y) tween->parallel()->tween_property(card, "rotation_degrees:y", target_rot.y, 0.5);
        if (diff_z) tween->parallel()->tween_property(card, "rotation_degrees:z", target_rot.z, 0.5);
    }
    else if (diff_count > 1)
    {
        tween->parallel()->tween_property(card, "rotation_degrees", target_rot, 0.5);
    }
    else
    {
        UtilityFunctions::print("Rotation already correct, no tween needed");
    }

    tween->set_trans(Tween::TRANS_SINE);
    tween->set_ease(Tween::EASE_OUT);

    UtilityFunctions::print("Tween started.");
}


void GameLogic::play_xyz_summon_animation(Zone* zone, Card* card, SelectPositionType pos_type)
{
    if (!zone || !card) return;

    //--------------------------------
    // LẤY TRANSFORM ZONE
    //--------------------------------
    Transform3D end = zone->get_global_transform();

    //--------------------------------
    // LẤY HEIGHT ZONE
    //--------------------------------
    float zone_height = 0.0f;

    Area3D* zone_area = zone->get_area();
    if (zone_area && zone_area->get_child_count() > 0)
    {
        if (CollisionShape3D* col = Object::cast_to<CollisionShape3D>(zone_area->get_child(0)))
        {
            Ref<BoxShape3D> shape = col->get_shape();
            if (shape.is_valid())
                zone_height = shape->get_size().y;
        }
    }

    //--------------------------------
    // LẤY HEIGHT CARD
    //--------------------------------
    float card_height = 0.0f;

    Area3D* card_area = card->get_area();
    if (card_area && card_area->get_child_count() > 0)
    {
        if (CollisionShape3D* col = Object::cast_to<CollisionShape3D>(card_area->get_child(0)))
        {
            Ref<BoxShape3D> shape = col->get_shape();
            if (shape.is_valid())
                card_height = shape->get_size().y;
        }
    }

    //--------------------------------
    // 🔥 MATERIAL + CARD
    //--------------------------------
    std::vector<Card*> list_cards = card->get_materials();
    list_cards.push_back(card); // card chính ở cuối

    //--------------------------------
    // ROTATION CHO CARD CHÍNH
    //--------------------------------
    Vector3 main_target_rot;

    if (pos_type == SelectPositionType::ATTACK)
  {
        auto& stats = card->get_stats();

stats.current.position = CardPosition::ATTACK;
controller->get_changed_position_this_turn().insert(card);
main_target_rot = Vector3(180, 0, 0);
  }
    else if (pos_type == SelectPositionType::DEFENSE)
        {
            auto& stats = card->get_stats();
            stats.current.position = CardPosition::DEFENSE;
controller->get_changed_position_this_turn().insert(card);
            main_target_rot = Vector3(180, 90, 0);
        }
    else
        main_target_rot = Vector3(180, 0, 0);

    //--------------------------------
    // LOOP
    //--------------------------------
    for (int i = 0; i < list_cards.size(); i++)
    {
        Card* c = list_cards[i];
        if (!c) continue;

        //--------------------------------
        // TARGET POS
        //--------------------------------
        Vector3 target_pos = end.origin;
        target_pos.y += zone_height + (i * card_height);

        //--------------------------------
        // TWEEN RIÊNG
        //--------------------------------
        Ref<Tween> tween = c->create_tween();

        //--------------------------------
        // MOVE (TẤT CẢ)
        //--------------------------------
        tween->tween_property(c, "global_transform:origin", target_pos, 0.5);

        //--------------------------------
        // 🔥 ROTATION
        //--------------------------------
        Vector3 target_rot;

        if (c == card)
        {
            //  CHỈ CARD CHÍNH XOAY THEO POSITION
            target_rot = main_target_rot;
        }
        else
        {
            //  MATERIAL LUÔN FACE-DOWN
            target_rot = Vector3(180, 0, 0);
        }

        //--------------------------------
        // ROTATE (GIỮ LOGIC CỦA BẠN)
        //--------------------------------
        Vector3 current_rot = c->get_rotation_degrees();

        auto normalize_deg = [](float deg) -> float {
            float d = fmod(deg + 180.0f, 360.0f);
            if (d < 0) d += 360.0f;
            return d - 180.0f;
        };

        auto shortest_delta = [&](float curr, float tgt) -> float {
            float curr_n = normalize_deg(curr);
            float tgt_n = normalize_deg(tgt);
            float delta = fmod(tgt_n - curr_n + 180.0f, 360.0f);
            if (delta < 0) delta += 360.0f;
            delta -= 180.0f;
            return delta;
        };

        float delta_x = shortest_delta(current_rot.x, target_rot.x);
        float delta_y = shortest_delta(current_rot.y, target_rot.y);
        float delta_z = shortest_delta(current_rot.z, target_rot.z);

        bool diff_x = Math::abs(delta_x) > 0.01f;
        bool diff_y = Math::abs(delta_y) > 0.01f;
        bool diff_z = Math::abs(delta_z) > 0.01f;

        int diff_count = (int)diff_x + (int)diff_y + (int)diff_z;

        if (diff_count == 1)
        {
            if (diff_x) tween->parallel()->tween_property(c, "rotation_degrees:x", target_rot.x, 0.5);
            if (diff_y) tween->parallel()->tween_property(c, "rotation_degrees:y", target_rot.y, 0.5);
            if (diff_z) tween->parallel()->tween_property(c, "rotation_degrees:z", target_rot.z, 0.5);
        }
        else if (diff_count > 1)
        {
            tween->parallel()->tween_property(c, "rotation_degrees", target_rot, 0.5);
        }

        //--------------------------------
        // SETTING
        //--------------------------------
        tween->set_trans(Tween::TRANS_SINE);
        tween->set_ease(Tween::EASE_OUT);
    }

    UtilityFunctions::print("XYZ SUMMON DONE");
}
void GameLogic::play_set_spell_trap_animation(Card* card, Zone* zone)
{
    if (!card || !zone) return;

   Transform3D end = zone->get_global_transform();
UtilityFunctions::print("ZONE GLOBAL TRANSFORM: ", end);

//--------------------------------
// LẤY HEIGHT ZONE
//--------------------------------
float zone_height = 0.0f;
Area3D* zone_area = zone->get_area();

if (zone_area) {
    UtilityFunctions::print("ZONE AREA EXISTED");

    // In ra vị trí toàn cục của zone_area
    Transform3D zone_area_transform = zone_area->get_global_transform();
    Vector3 zone_area_position = zone_area_transform.origin;
    UtilityFunctions::print("ZONE AREA GLOBAL POSITION: ", zone_area_position);

    // In ra số lượng children
    int child_count = zone_area->get_child_count();
    UtilityFunctions::print("ZONE AREA CHILD COUNT: ", child_count);

    // Nếu có child là CollisionShape3D thì in size luôn
    if (child_count > 0) {
        if (CollisionShape3D* col = Object::cast_to<CollisionShape3D>(zone_area->get_child(0))) {
            Ref<BoxShape3D> shape = col->get_shape();
            if (shape.is_valid()) {
                zone_height = shape->get_size().y;
                UtilityFunctions::print("ZONE HEIGHT: ", zone_height);
            } else {
                UtilityFunctions::print("ZONE AREA CHILD SHAPE INVALID");
            }
        } else {
            UtilityFunctions::print("ZONE AREA CHILD 0 NOT CollisionShape3D");
        }
    }
} else {
    UtilityFunctions::print("ZONE AREA IS NULL");
}
//--------------------------------
// LẤY HEIGHT CARD
//--------------------------------
float card_height = 0.0f;
Area3D* card_area = card->get_area();
if (card_area && card_area->get_child_count() > 0)
{
    UtilityFunctions::print("CARD AREA CHILD COUNT: ", card_area->get_child_count());
    if (CollisionShape3D* col = Object::cast_to<CollisionShape3D>(card_area->get_child(0)))
    {
        Ref<BoxShape3D> shape = col->get_shape();
        if (shape.is_valid())
        {
            card_height = shape->get_size().y;
            UtilityFunctions::print("CARD HEIGHT: ", card_height);
        }
        else
        {
            UtilityFunctions::print("CARD SHAPE INVALID");
        }
    }
    else
    {
        UtilityFunctions::print("CARD CHILD 0 NOT CollisionShape3D");
    }
}
else
{
    UtilityFunctions::print("CARD AREA NULL OR NO CHILDREN");
}

    //--------------------------------
    // OFFSET Y (ĐẶT TRÊN MẶT ZONE)
    //--------------------------------
    Vector3 target_pos = end.origin;
    target_pos.y += zone_height + card_height;

    UtilityFunctions::print("=== PLAY SUMMON ANIMATION ===");
    UtilityFunctions::print("Current Position: " +
        String::num(card->get_global_transform().origin.x) + ", " +
        String::num(card->get_global_transform().origin.y) + ", " +
        String::num(card->get_global_transform().origin.z));
    UtilityFunctions::print("Target Position: " +
        String::num(target_pos.x) + ", " +
        String::num(target_pos.y) + ", " +
        String::num(target_pos.z));

    //--------------------------------
    // SMART ROTATION: normalize & shortest delta
    //--------------------------------
    Vector3 current_rot = card->get_rotation_degrees();
    Vector3 target_rot(0, 0, 0); // lật bài xuống

    auto normalize_deg = [](float deg) -> float {
        float d = fmod(deg + 180.0f, 360.0f);
        if (d < 0) d += 360.0f;
        return d - 180.0f;
    };

    auto shortest_delta = [&](float curr, float tgt) -> float {
        float curr_n = normalize_deg(curr);
        float tgt_n = normalize_deg(tgt);
        float delta = fmod(tgt_n - curr_n + 180.0f, 360.0f);
        if (delta < 0) delta += 360.0f;
        delta -= 180.0f;
        return delta;
    };

    float delta_x = shortest_delta(current_rot.x, target_rot.x);
    float delta_y = shortest_delta(current_rot.y, target_rot.y);
    float delta_z = shortest_delta(current_rot.z, target_rot.z);

    bool diff_x = Math::abs(delta_x) > 0.01f;
    bool diff_y = Math::abs(delta_y) > 0.01f;
    bool diff_z = Math::abs(delta_z) > 0.01f;

    int diff_count = (int)diff_x + (int)diff_y + (int)diff_z;

    UtilityFunctions::print("Different axes count: " + String::num_int64(diff_count));

    //--------------------------------
    // TWEEN (MOVE + ROTATE THÔNG MINH)
    //--------------------------------
    Ref<Tween> tween = card->create_tween();

    // Tween position
    tween->tween_property(card, "global_transform:origin", target_pos, 0.5);

    // Tween rotation thông minh
    if (diff_count == 1)
    {
        if (diff_x) tween->parallel()->tween_property(card, "rotation_degrees:x", target_rot.x, 0.5);
        if (diff_y) tween->parallel()->tween_property(card, "rotation_degrees:y", target_rot.y, 0.5);
        if (diff_z) tween->parallel()->tween_property(card, "rotation_degrees:z", target_rot.z, 0.5);
    }
    else if (diff_count > 1)
    {
        tween->parallel()->tween_property(card, "rotation_degrees", target_rot, 0.5);
    }
    else
    {
        UtilityFunctions::print("Rotation already correct, no tween needed");
    }

    tween->set_trans(Tween::TRANS_SINE);
    tween->set_ease(Tween::EASE_OUT);

    UtilityFunctions::print("Tween started.");
}
void GameLogic::play_set_animation(Card* card, Zone* zone)
{
    if (!card || !zone)
        return;

    //--------------------------------
    // LẤY END TRANSFORM
    //--------------------------------
    Transform3D end = zone->get_global_transform();

    //--------------------------------
    // LẤY HEIGHT ZONE (BOX SHAPE)
    //--------------------------------
    float zone_height = 0.0f;
    Area3D* zone_area = zone->get_area();
    if (zone_area && zone_area->get_child_count() > 0)
    {
        CollisionShape3D* col = Object::cast_to<CollisionShape3D>(zone_area->get_child(0));
        if (col)
        {
            Ref<BoxShape3D> shape = col->get_shape();
            if (shape.is_valid())
                zone_height = shape->get_size().y;
        }
    }

    //--------------------------------
    // LẤY HEIGHT CARD
    //--------------------------------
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

    //--------------------------------
    // TÍNH TARGET POSITION (TRÊN MẶT ZONE)
    //--------------------------------
 Vector3 target_pos = end.origin;
    target_pos.y += zone_height + card_height;

    //--------------------------------
    // CREATE TWEEN
    //--------------------------------
    Ref<Tween> tween = card->create_tween();

    // Tween move
    tween->tween_property(card, "global_transform:origin", target_pos, 0.5);

    //--------------------------------
    // SMART ROTATION (LẬT BÀI ÚP)
    //--------------------------------
    Vector3 current_rot = card->get_rotation_degrees();
    Vector3 target_rot(0, 90, 0); // rotation khi set bài

    // Hàm normalize + shortest delta
    auto normalize_deg = [](float deg) -> float {
        float d = fmod(deg + 180.0f, 360.0f);
        if (d < 0) d += 360.0f;
        return d - 180.0f;
    };

    auto shortest_delta = [&](float curr, float tgt) -> float {
        float curr_n = normalize_deg(curr);
        float tgt_n = normalize_deg(tgt);
        float delta = fmod(tgt_n - curr_n + 180.0f, 360.0f);
        if (delta < 0) delta += 360.0f;
        delta -= 180.0f;
        return delta;
    };

    float delta_x = shortest_delta(current_rot.x, target_rot.x);
    float delta_y = shortest_delta(current_rot.y, target_rot.y);
    float delta_z = shortest_delta(current_rot.z, target_rot.z);

    bool diff_x = Math::abs(delta_x) > 0.01f;
    bool diff_y = Math::abs(delta_y) > 0.01f;
    bool diff_z = Math::abs(delta_z) > 0.01f;

    int diff_count = (int)diff_x + (int)diff_y + (int)diff_z;

    // Tween rotation smart
    if (diff_count == 1)
    {
        if (diff_x) tween->parallel()->tween_property(card, "rotation_degrees:x", target_rot.x, 0.5);
        if (diff_y) tween->parallel()->tween_property(card, "rotation_degrees:y", target_rot.y, 0.5);
        if (diff_z) tween->parallel()->tween_property(card, "rotation_degrees:z", target_rot.z, 0.5);
    }
    else if (diff_count > 1)
    {
        tween->parallel()->tween_property(card, "rotation_degrees", target_rot, 0.5);
    }

    tween->set_trans(Tween::TRANS_SINE);
    tween->set_ease(Tween::EASE_OUT);

    //--------------------------------
    // UPDATE CARD STATUS
    //--------------------------------
  auto& stats = card->get_stats();

stats.current.face_state = CardFace::FACE_DOWN;
card->set_is_set(true);
stats.current.position = CardPosition::DEFENSE;

    UtilityFunctions::print("=== PLAY SET ANIMATION DONE ===");
}
void GameLogic::reset_zone_selection(const Array& zones, Field* field)
{
    for (int i = 0; i < zones.size(); i++)
    {
        Node* node = field->get_node_or_null(NodePath(zones[i]));

        if (!node) continue;

        Zone* z = Object::cast_to<Zone>(node);

        if (z)
            z->set_selected(false);
    }
}


void GameLogic::reset_card_selection(const Array& zones, Field* field)
{
    for (int i = 0; i < zones.size(); i++)
    {
        Node* node = field->get_node_or_null(NodePath(zones[i]));
        if (!node) continue;

        Zone* zone = Object::cast_to<Zone>(node);
        if (!zone) continue;

        const std::vector<Card*>& cards = zone->get_cards();

        for (Card* card : cards)
        {
            if (!card) continue;

            card->set_selected(false);
         
        }
    }
}
float GameLogic::get_zone_width(Zone* zone)
{
    float width = 5.0f;

    if (!zone) return width;

    Area3D* area = zone->get_area();

    if (!area) return width;

    if (area->get_child_count() == 0) return width;

    CollisionShape3D* col =
        Object::cast_to<CollisionShape3D>(area->get_child(0));

    if (!col) return width;

    Ref<BoxShape3D> shape = col->get_shape();

    if (!shape.is_valid()) return width;

    width = shape->get_size().z;

    return width;
}
void GameLogic::tween_rotation_smart(Card* card, const Vector3& target, float duration)
{
    if (!card)
    {
        UtilityFunctions::print("❌ TWEEN ROTATION FAILED: NULL CARD");
        return;
    }

    // Lấy rotation hiện tại
    Vector3 current = card->get_rotation_degrees();

    // Hàm normalize góc về [-180, 180]
    auto normalize_deg = [](float deg) -> float {
        float d = fmod(deg + 180.0f, 360.0f);
        if (d < 0) d += 360.0f;
        return d - 180.0f;
    };

    // Tính delta ngắn nhất giữa current và target
    auto shortest_delta = [&](float curr, float tgt) -> float {
        float curr_n = normalize_deg(curr);
        float tgt_n = normalize_deg(tgt);
        float delta = fmod(tgt_n - curr_n + 180.0f, 360.0f);
        if (delta < 0) delta += 360.0f;
        delta -= 180.0f;
        return delta;
    };

    // Delta từng trục
    float delta_x = shortest_delta(current.x, target.x);
    float delta_y = shortest_delta(current.y, target.y);
    float delta_z = shortest_delta(current.z, target.z);

    bool diff_x = Math::abs(delta_x) > 0.01f;
    bool diff_y = Math::abs(delta_y) > 0.01f;
    bool diff_z = Math::abs(delta_z) > 0.01f;

    int diff_count = (int)diff_x + (int)diff_y + (int)diff_z;

    UtilityFunctions::print("=== TWEEN ROTATION SMART START ===");
    UtilityFunctions::print(
        "Current Rot: (" +
        String::num(current.x) + ", " +
        String::num(current.y) + ", " +
        String::num(current.z) + ")"
    );
    UtilityFunctions::print(
        "Target Rot: (" +
        String::num(target.x) + ", " +
        String::num(target.y) + ", " +
        String::num(target.z) + ")"
    );
    UtilityFunctions::print(
        "Diff Count: " + String::num_int64(diff_count)
    );

    if (diff_count == 0)
    {
        UtilityFunctions::print("No rotation needed (current ≈ target)");
        return;
    }

    Ref<Tween> tween = card->create_tween();

    //--------------------------------
    // 1 TRỤC → tween riêng
    //--------------------------------
    if (diff_count == 1)
    {
        if (diff_x)
        {
            tween->tween_property(card, "rotation_degrees:x", current.x + delta_x, duration);
            UtilityFunctions::print("Tweening only X");
        }
        if (diff_y)
        {
            tween->tween_property(card, "rotation_degrees:y", current.y + delta_y, duration);
            UtilityFunctions::print("Tweening only Y");
        }
        if (diff_z)
        {
            tween->tween_property(card, "rotation_degrees:z", current.z + delta_z, duration);
            UtilityFunctions::print("Tweening only Z");
        }
    }
    //--------------------------------
    // NHIỀU TRỤC → tween vector
    //--------------------------------
    else
    {
        Vector3 final_rot(current.x + delta_x, current.y + delta_y, current.z + delta_z);
        tween->tween_property(card, "rotation_degrees", final_rot, duration);
        UtilityFunctions::print("Tweening full Vector3");
    }

    tween->set_trans(Tween::TRANS_SINE);
    tween->set_ease(Tween::EASE_OUT);

    UtilityFunctions::print("=== TWEEN ROTATION SMART DONE ===");
}

void GameLogic::setspelltrap(Card* card)
{
     UtilityFunctions::print("=== SET START ===");
auto list_select = std::make_shared<std::vector<Node*>>();
    if (!card || !controller) {
        UtilityFunctions::print("CARD OR CONTROLLER NULL");
        return;
    }

    Ref<CardData> data = card->get_stats().current.card_data;
    if (data.is_null()) {
        UtilityFunctions::print("CARD DATA NULL");
        return;
    }

   

  
  
    auto& stats = card->get_stats();
    stats.current.face_state = CardFace::FACE_DOWN;


  Player* player = card->get_player();
    if (!player) return;

 Field* field = player->get_player_field();
    if (!field) return;

    Array zones = field->get_spell_trap_zones();
    UtilityFunctions::print("ZONE COUNT: ", zones.size());
controller->set_selecting(true);
 list_select->clear();

        for (int i = 0; i < zones.size(); i++)
        {
            Node* node = field->get_node_or_null(NodePath(zones[i]));
            if (!node) continue;

            Zone* zone = Object::cast_to<Zone>(node);
            if (!zone) continue;
   // Kiểm tra xem zone có card chưa
    if (zone->get_card_count() != 0)
        continue; //
            zone->set_selected(true);

            zone->set_select_callback(
            [this, card,field, zones, player,list_select](Zone* z)
            {
                if (list_select->size() >= 1)
                    return;

                list_select->push_back(z);
                controller->set_selecting(false);

                reset_zone_selection(zones, field);
                move_card_to_zone(card, z);
   

             play_set_spell_trap_animation(card,z);
                Zone* hand_zone = field->get_hand_zone();
                if (hand_zone)
                {
                    float width = get_zone_width(hand_zone);
                    arrange_hand_cards(hand_zone, width);
                }

                UtilityFunctions::print("SET COMPLETE");
            });
        }


}

// -----------------------------
// Chuyển bài sang DEFENSE
// -----------------------------
void GameLogic::toDef(Card* card)
{
    if (!card) return;

    controller->get_changed_position_this_turn().insert(card);

    // dùng stats
    auto& stats = card->get_stats();
    stats.current.position = CardPosition::DEFENSE;
stats.current.face_state = CardFace::FACE_UP;
    tween_rotation_smart(card, Vector3(180, 90, 0), 0.45f);
}
// -----------------------------
// Chuyển bài sang ATTACK
// -----------------------------
void GameLogic::toAtk(Card* card)
{
    if (!card) return;

    controller->get_changed_position_this_turn().insert(card);

    auto& stats = card->get_stats();
    stats.current.position = CardPosition::ATTACK;
   stats.current.face_state = CardFace::FACE_UP;
    tween_rotation_smart(card, Vector3(180, 0, 0), 0.45f);
}

// -----------------------------
// Lật bài FACE_UP
// -----------------------------
void GameLogic::flipCard(Card* card)
{
    if (!card) return;

    auto& stats = card->get_stats();

    // lật bài
    stats.current.face_state = CardFace::FACE_UP;
    card->set_is_set(false);

    controller->get_changed_position_this_turn().insert(card);

    // flip thường sẽ về ATTACK (giống Yugioh)
    stats.current.position = CardPosition::ATTACK;

    tween_rotation_smart(card, Vector3(180, 0, 0), 0.45f);
}
// -----------------------------
// Xử lý summon card
// -----------------------------
void GameLogic::set( Card* card) {
auto list_select = std::make_shared<std::vector<Node*>>();
   UtilityFunctions::print("=== SUMMON START ===");

    if (!card || !controller) {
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
        list_select->clear();

        for (int i = 0; i < zones.size(); i++)
        {
            Node* node = field->get_node_or_null(NodePath(zones[i]));
            if (!node) continue;

            Zone* zone = Object::cast_to<Zone>(node);
            if (!zone) continue;
   // Kiểm tra xem zone có card chưa
    if (zone->get_card_count() != 0)
        continue; //
            zone->set_selected(true);

            zone->set_select_callback(
            [this, card,field, zones, player,list_select](Zone* z)
            {
                if (list_select->size() >= 1)
                    return;

                list_select->push_back(z);
                controller->set_selecting(false);

                reset_zone_selection(zones, field);
                move_card_to_zone(card, z);
   

               player->set_normal_summon_used(true);
               
               controller->get_changed_position_this_turn().insert(card);
//                 card-> set_face_enum(CardFace::FACE_DOWN);
//                 card-> set_is_set(true);       
//                 card->set_card_position_enum(CardPosition::DEFENSE);

//     Transform3D end = z->get_global_transform();

//  Ref<Tween> tween = card->create_tween();

// // Tween di chuyển vị trí (origin)
// tween->tween_property(
//     card,
//     "global_transform:origin",
//     end.origin,
//     0.5
// );

// // Tween xoay song song (rotation_degrees)
// tween->parallel()->tween_property(
//     card,
//     "rotation_degrees",
//     Vector3(0, 90, 0), // X, Y, Z theo độ
//     0.5
// );
 play_set_animation(card,z);
                Zone* hand_zone = field->get_hand_zone();
                if (hand_zone)
                {
                    float width = get_zone_width(hand_zone);
                    arrange_hand_cards(hand_zone, width);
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
        list_select->clear();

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
                [this, card,field, zones, player, list_select](Card* tribute,Vector3 pos)
                {
                    if (list_select->size() >= 1)
                        return;

                    list_select->push_back(tribute);

                    Zone* grave = field->get_graveyard();
                    if (!grave) return;
                    reset_card_selection(zones, field);
                    send_card_to_grave(tribute, grave);

                    list_select->clear();

                    for (int j = 0; j < zones.size(); j++)
                    {
                        Node* node = field->get_node_or_null(NodePath(zones[j]));
                        if (!node) continue;

                        Zone* summon_zone = Object::cast_to<Zone>(node);
                        if (!summon_zone) continue;
   // Kiểm tra xem zone có card chưa
    if (summon_zone->get_card_count() != 0)
        continue; //
                        summon_zone->set_selected(true);

                        summon_zone->set_select_callback(
                        [this, card, field, zones, player, &list_select](Zone* z)
                        {
                            controller->set_selecting(false);

                            reset_zone_selection(zones, field);

                            move_card_to_zone(card, z);
                        

                         player->set_normal_summon_used(true);
                         controller->get_changed_position_this_turn().insert(card);
//                                card-> set_face_enum(CardFace::FACE_DOWN);
//                 card-> set_is_set(true);
           
//                 card->set_card_position_enum(CardPosition::DEFENSE);
                        

//     Transform3D end = z->get_global_transform();

//  Ref<Tween> tween = card->create_tween();

// // Tween di chuyển vị trí (origin)
// tween->tween_property(
//     card,
//     "global_transform:origin",
//     end.origin,
//     0.5
// );

// // Tween xoay song song (rotation_degrees)
// tween->parallel()->tween_property(
//     card,
//     "rotation_degrees",
//     Vector3(0, 90, 0), // X, Y, Z theo độ
//     0.5
// );

 play_set_animation(card,z);
                         Zone* hand_zone = field->get_hand_zone();
                            if (hand_zone)
                            {
                                float width = get_zone_width(hand_zone);
                                arrange_hand_cards(hand_zone, width);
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
        list_select->clear();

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
                [this, card,  field, zones, player, list_select](Card* tribute,Vector3 pos)
                {
                    if (list_select->size() >= 2)
                        return;

                    list_select->push_back(tribute);

                    if (list_select->size() < 2)
                        return;

                    Zone* grave = field->get_graveyard();
                    if (!grave) return;
                    reset_card_selection(zones, field);
                    std::vector<Card*> tributes;

                    for (Node* n : *list_select)
                    {
                        Card* t = Object::cast_to<Card>(n);
                        if (t) tributes.push_back(t);
                    }

                   send_cards_to_grave(tributes, grave);

                    list_select->clear();

                    for (int j = 0; j < zones.size(); j++)
                    {
                        Node* node = field->get_node_or_null(NodePath(zones[j]));
                        if (!node) continue;

                        Zone* summon_zone = Object::cast_to<Zone>(node);
                        if (!summon_zone) continue;
   // Kiểm tra xem zone có card chưa
    if (summon_zone->get_card_count() != 0)
        continue; //
                        summon_zone->set_selected(true);

                        summon_zone->set_select_callback(
                        [this, card,  field, zones, player, &list_select](Zone* z)
                        {
                            controller->set_selecting(false);

                           reset_zone_selection(zones, field);

                            move_card_to_zone(card, z);
                           

                            player->set_normal_summon_used(true);
                            controller->get_changed_position_this_turn().insert(card);
//                                card-> set_face_enum(CardFace::FACE_DOWN);
//                 card-> set_is_set(true);

//                 card->set_card_position_enum(CardPosition::DEFENSE);
                              

//     Transform3D end = z->get_global_transform();

//    Ref<Tween> tween = card->create_tween();

// // Tween di chuyển vị trí (origin)
// tween->tween_property(
//     card,
//     "global_transform:origin",
//     end.origin,
//     0.5
// );

// // Tween xoay song song (rotation_degrees)
// tween->parallel()->tween_property(
//     card,
//     "rotation_degrees",
//     Vector3(0, 90, 0), 
//     0.5
// );    
 play_set_animation(card,z);       
      Zone* hand_zone = field->get_hand_zone();
                            if (hand_zone)
                            {
                                float width = get_zone_width(hand_zone);
                                arrange_hand_cards(hand_zone, width);
                            }
                        });
                    }
                });
            }
        }
    }

    UtilityFunctions::print("=== SUMMON END ===");
}

void GameLogic::attack(Card* card)
{
    UtilityFunctions::print("=== ATTACK START ===");

    if (!card || !controller) return;

    const auto& stats = card->get_stats();
    const CardStats& self = stats.current;

    Player* player = card->get_controller();
    if (!player) return;

    //--------------------------------
    // LẤY ĐỐI THỦ
    //--------------------------------
    Player* target_player = nullptr;

    if (player == controller->get_player_deck_owner())
        target_player = controller->get_enemy_field_owner();
    else
        target_player = controller->get_player_deck_owner();

    if (!target_player) return;

    Field* field = target_player->get_player_field();
    if (!field) return;

    Array zones = field->get_main_monster_zones();

    //--------------------------------
    // CHECK CÓ TARGET KHÔNG
    //--------------------------------
    bool has_target = false;

    for (int i = 0; i < zones.size(); i++)
    {
        Node* node = field->get_node_or_null(NodePath(zones[i]));
        if (!node) continue;

        Zone* zone = Object::cast_to<Zone>(node);
        if (!zone) continue;

        if (!zone->get_cards().empty() )
        {
            has_target = true;
            break;
        }
    }

    //--------------------------------
    // DIRECT ATTACK
    //--------------------------------
    if (!has_target)
    {
        int atk = self.atk;

        int lp = target_player->get_life_points() - atk;
        target_player->set_life_points(lp);

        controller->get_attacked_this_turn().insert(card);

        UtilityFunctions::print("DIRECT ATTACK: -" + String::num_int64(atk));
        return;
    }

    controller->set_selecting(true);

    //--------------------------------
    // LOOP TARGET
    //--------------------------------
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

            //--------------------------------
            // CHECK ĐÃ ĐÁNH CHƯA
            //--------------------------------
            auto& map = controller->get_attacked_targets_map();

            auto it = map.find(card);
            if (it != map.end())
            {
                auto& attacked_list = it->second;

                if (std::find(attacked_list.begin(), attacked_list.end(), c) != attacked_list.end())
                    continue;
            }

            //--------------------------------
            // SELECT TARGET
            //--------------------------------
            c->set_selected(true);

            c->set_select_callback(
            [this, card, field, zones, player](Card* target,Vector3 pos)
            {
                if (!target || !card) return;

                //--------------------------------
                // LẤY STATS
                //--------------------------------
                const CardStats& atkStats = card->get_stats().current;
                const CardStats& defStats = target->get_stats().current;

                //--------------------------------
                // LƯU TARGET ĐÃ ĐÁNH
                //--------------------------------
                controller->get_attacked_targets_map()[card].push_back(target);

                //--------------------------------
                // ATTACK POSITION
                //--------------------------------
                if (defStats.position == CardPosition::ATTACK)
                {
                    int atk1 = atkStats.atk;
                    int atk2 = defStats.atk;

                    //--------------------------------
                    // ATK > ATK
                    //--------------------------------
                    if (atk1 > atk2)
                    {
                        if (!defStats.immune_to_battle)
                        {
                            Zone* grave =target->get_player()->get_player_field()-> get_graveyard();
                            if (!grave) return;

                            reset_card_selection(zones, field);
                            send_card_to_grave(target, grave);
                        }

                        int lp = target->get_controller()->get_life_points() - (atk1 - atk2);
                       target->get_controller()->set_life_points(lp);
                    }
                    //--------------------------------
                    // ATK < ATK
                    //--------------------------------
                    else if (atk1 < atk2)
                    {
                        if (!atkStats.immune_to_battle)
                        {
                            Zone* grave =target->get_player()->get_player_field()-> get_graveyard();
                            if (!grave) return;

                            reset_card_selection(zones, field);
                            send_card_to_grave(card, grave);
                        }

                        int lp = player->get_life_points() - (atk2 - atk1);
                        player->set_life_points(lp);
                    }
                    //--------------------------------
                    // ATK == ATK
                    //--------------------------------
                    else
                    {
                         Zone* grave =target->get_player()->get_player_field()-> get_graveyard();
                        if (!grave) return;

                        if (!atkStats.immune_to_battle)
                            send_card_to_grave(card, grave);

                        if (!defStats.immune_to_battle)
                            send_card_to_grave(target, grave);
                    }
                }
                //--------------------------------
                // DEFENSE POSITION
                //--------------------------------
                else
                {
                    //--------------------------------
                    // FLIP
                    //--------------------------------
                    if (defStats.face_state == CardFace::FACE_DOWN)
                    {
                        target->get_stats().current.face_state = CardFace::FACE_UP;
                        target->set_is_set(false);

                        Ref<Tween> tween = target->create_tween();
                        tween->tween_property(
                            target,
                            "rotation_degrees",
                            Vector3(180, 0, 0),
                            0.45
                        );
                    }

                    int atk1 = atkStats.atk;
                    int def2 = defStats.def;

                    //--------------------------------
                    // ATK > DEF
                    //--------------------------------
                    if (atk1 > def2)
                    {
                        if (!defStats.immune_to_battle)
                        {
                              Zone* grave =target->get_player()->get_player_field()-> get_graveyard();
                            if (!grave) return;

                            reset_card_selection(zones, field);
                            send_card_to_grave(target, grave);
                        }
                    }
                    //--------------------------------
                    // ATK < DEF
                    //--------------------------------
                    else if (atk1 < def2)
                    {
                        int lp = player->get_life_points() - (def2 - atk1);
                        player->set_life_points(lp);
                    }
                }

                //--------------------------------
                // END
                //--------------------------------
                controller->set_selecting(false);
                controller->get_attacked_this_turn().insert(card);

                UtilityFunctions::print("=== ATTACK DONE ===");
            });
        }
    }
}
bool GameLogic::can_special_summon(Card* c) {
    if (!c || !controller) return false;

    Ref<CardData> data = c->get_stats().current.card_data;
    if (data.is_null()) {
        print_line("CARD DATA NULL");
        return false;
    }

    MonsterCard* monster = Object::cast_to<MonsterCard>(data.ptr());
    if (!monster) {
        print_line("NOT MONSTER");
        return false;
    }

    ConditionManager* cm = ConditionManager::get_singleton();
    if (!cm) {
        print_line("ConditionManager NULL");
        return false;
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
            StringName cond = summon->get_condition_type();

            // THÊM GAMEEVENT SAU
            if (cm->check(cond,std::vector<GameEvent*>{}, c, controller))
            {
                print_line(" -> CAN SPECIAL SUMMON");
                return true;
            }
        }
    }

    return false;
}
// void GameLogic::select_cards(int min, int max,SelectType select_type)
// {
//    controller->set_selecting(true);

//     select_min = min;
//     select_max = max;
// if(select_type== SelectType::CARD){
//  list_select_cards.clear();
// }
   

//     Field* field = controller->get_player_field();
//     if (!field)
//         return;

//     Array zones = field->get_main_monster_zones();

//     for (int i = 0; i < zones.size(); i++)
//     {
//         NodePath path = zones[i];
//         Node* node = field->get_node_or_null(path);

//         Zone* zone = Object::cast_to<Zone>(node);
//         if (!zone)
//             continue;

//         const std::vector<Card*>& cards = zone->get_cards();

//         for (Card* card : cards)
//         {
//             if (!card)
//                 continue;

//             card->set_selected(true);

//             //--------------------------------
//             // callback khi card được click
//             //--------------------------------

//             card->set_select_callback([this](Card* c)
//             {

//                 auto it = std::find(list_select_cards.begin(), list_select_cards.end(), c);

//                 if (it == list_select_cards.end())
//                 {
//                     if (list_select_cards.size() >= select_max)
//                         return;

//                     c->set_selected(true);

//                     list_select_cards.push_back(c);
//                 }
//                 else
//                 {
//                     c->set_selected(false);

//                     list_select_cards.erase(it);
//                 }

//                 //--------------------------------

//                 if (list_select_cards.size() >= select_min)
//                 {
//                     selecting = false;

//                     // kết thúc select
//                     print_line("Select finished");
//                 }

//             });

//         }
//     }
// }