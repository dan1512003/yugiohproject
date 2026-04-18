#pragma once
#include <functional>
#include <vector>
#include <algorithm>
#include <array>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include "enums.h"
#include "structs.h"
#include "eventmanager.h"

using namespace godot;

class Card;
class CardStats;
class EffectInstance
{
public:
    EffectLayer layer;
    // EffectCode code;

    Card* owner = nullptr;

    int expire_turn = -1;
    // bool expire_end_of_chain = false;

    // int timestamp = 0;

    // bool is_valid =false;
    std::function<bool()> reset;
    std::function<void(Card*)> operation;
    std::function<bool(Card*)> condition;  
    EffectInstance(EffectLayer p_layer,
                //    EffectCode p_code,
                   Card* p_owner = nullptr)
    {
        layer = p_layer;
        // code = p_code;
        owner = p_owner;
    }
};


struct FieldState
{
    std::vector<CardStats> stats;
bool operator==(const FieldState& other) const
{
    if (stats.size() != other.stats.size())
        return false;

    for (size_t i = 0; i < stats.size(); ++i)
    {
        const auto& a = stats[i];
        const auto& b = other.stats[i];

        if (a.card_data != b.card_data) return false;
        if (a.archetypes != b.archetypes) return false;

        if (a.atk != b.atk) return false;
        if (a.def != b.def) return false;
        if (a.level != b.level) return false;
        if (a.race != b.race) return false;
        if (a.attribute != b.attribute) return false;

        if (a.can_tribute != b.can_tribute) return false;
        // number_tribute là function -> không nên so sánh trực tiếp

        if (a.canot_negate_activate_card != b.canot_negate_activate_card) return false;
        if (a.canot_neagate_activate_effect != b.canot_neagate_activate_effect) return false;

        if (a.can_activate_card != b.can_activate_card) return false;
        if (a.can_activate_effect != b.can_activate_effect) return false;

        if (a.is_negated != b.is_negated) return false;
        if (a.is_attack != b.is_attack) return false;
        if (a.special != b.special) return false;
        if (a.normal != b.normal) return false;

        if (a.immune_to_battle != b.immune_to_battle) return false;
        if (a.immune_to_effect != b.immune_to_effect) return false;
        if (a.cannot_be_targeted != b.cannot_be_targeted) return false;
        if (a.unaffected_by_effects != b.unaffected_by_effects) return false;
        if (a.cannot_be_targeted_by_effects != b.cannot_be_targeted_by_effects) return false;
        if (a.cannot_be_attack_target != b.cannot_be_attack_target) return false;

        if (a.can_attack != b.can_attack) return false;
        if (a.can_direct_attack != b.can_direct_attack) return false;

        if (a.position != b.position) return false;
        if (a.face_state != b.face_state) return false;
    }

    return true;
}
};



class SPAEffect
{
public:
    Card* source = nullptr;
    Card* target = nullptr;

    bool is_valid=false;
    int expire_turn = -1;

    std::function<bool()> condition;  
    std::function<void()> on_apply;
};

class EffectManager : public Node   
{
    GDCLASS(EffectManager, Node);

private:
    std::vector<EffectInstance*> effect_list;
    std::vector<std::unique_ptr<SPAEffect>> spa_effects;
    std::vector<GameEvent*> trigger_continus;
    static EffectManager* singleton;

protected:
    static void _bind_methods();

public:
    EffectManager();
    ~EffectManager();

    static EffectManager* get_singleton();

     void register_spaeffect(std::unique_ptr<SPAEffect> e);
      void remove_spaeffect(SPAEffect* e);

    void register_effect(EffectInstance* e);
    void remove_effect(EffectInstance* e);
    std::vector<std::function<void()>> pending_ops;
    std::array<std::vector<EffectInstance*>, static_cast<size_t>(EffectLayer::LAYER_MAX)>
    collect_by_layer(std::vector<EffectInstance*> list);

    void apply_layer(EffectLayer layer, std::vector<Card*>& field);
    void apply_all(std::vector<Card*>& field);
     FieldState get_stats_moidfied(const std::vector<Card*>& field);
    FieldState get_stats_base(const std::vector<Card*>& field);


    void update(std::vector<Card*>& field);

};