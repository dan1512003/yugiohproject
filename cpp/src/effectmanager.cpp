#include "effectmanager.h"
#include "card.h"
#include "eventmanager.h"
using namespace godot;

EffectManager* EffectManager::singleton = nullptr;

//--------------------------------
// bind methods
//--------------------------------
void EffectManager::_bind_methods()
{
   
}

//--------------------------------
// singleton
//--------------------------------
EffectManager::EffectManager()
{
    singleton = this;
}

EffectManager::~EffectManager()
{
    if (singleton == this)
        singleton = nullptr;
}

EffectManager* EffectManager::get_singleton()
{
    return singleton;
}

//--------------------------------
// register / remove
//--------------------------------
void EffectManager::register_effect(EffectInstance* e)
{
    effect_list.push_back(e);
}

void EffectManager::remove_effect(EffectInstance* e)
{
    effect_list.erase(
        std::remove(effect_list.begin(), effect_list.end(), e),
        effect_list.end()
    );
}


//register/remove spa effect
void EffectManager::register_spaeffect(std::unique_ptr<SPAEffect> e){
   spa_effects.push_back(std::move(e));   
}
void EffectManager::remove_spaeffect(SPAEffect* e)
{
    spa_effects.erase(
        std::remove_if(
            spa_effects.begin(),
            spa_effects.end(),
            [&](const std::unique_ptr<SPAEffect>& ptr)
            {
                return ptr.get() == e;
            }
        ),
        spa_effects.end()
    );
}


//--------------------------------
// collect by layer
//--------------------------------
std::array<std::vector<EffectInstance*>, static_cast<size_t>(EffectLayer::LAYER_MAX)>
EffectManager::collect_by_layer(std::vector<EffectInstance*> list)
{
    std::array<std::vector<EffectInstance*>, static_cast<size_t>(EffectLayer::LAYER_MAX)> layered_effects;

    for (EffectInstance* e : list)
    {
        layered_effects[static_cast<size_t>(e->layer)].push_back(e);
    }

    return layered_effects;
}

//--------------------------------
// apply layer
//--------------------------------
void EffectManager::apply_layer(EffectLayer layer, std::vector<Card*>& field)
{
    for (Card* c : field)
    {
        if (!c)
            continue;



        auto list = collect_by_layer(effect_list);
        auto& effects = list[(size_t)layer];

        // std::stable_sort(
        //     effects.begin(),
        //     effects.end(),
        //     [](EffectInstance* a, EffectInstance* b)
        //     {
        //         return a->timestamp < b->timestamp;
        //     }
        // );

        for (EffectInstance* e : effects)
        {
            if (e->condition && !e->condition(c))
                continue;

          if (e->operation)
          e->operation(c);
        }
    }
}
    FieldState EffectManager::get_stats_moidfied(const std::vector<Card*>& field)
{
    FieldState s;

    for (Card* c : field)
    {
        if (!c) continue;

        s.stats.push_back(c->get_stats().modified);
    }

    return s;
}
    FieldState EffectManager::get_stats_base(const std::vector<Card*>& field)
{
    FieldState s;

    for (Card* c : field)
    {
        if (!c) continue;

        s.stats.push_back(c->get_stats().base);
    }

    return s;
}

//--------------------------------
// apply all
//--------------------------------


void EffectManager::apply_all(std::vector<Card*>& field)
{
    std::vector<FieldState> history;


        //--------------------------------
        //1. RESET MODIFIED TO BASE
        //--------------------------------
      
        for (Card* c : field)
        {
            if (!c) continue;
            c->reset_stats_modified();
        }
    FieldState current_state = get_stats_moidfied(field);
    FieldState new_state;

    int loop = 0;
    const int MAX_LOOP = 100; // bạn muốn >100 thì set ở đây

    do
    {
        
        trigger_continus.clear();
        //--------------------------------
        // 2. APPLY LAYERS
        //--------------------------------
        apply_layer(EffectLayer::LAYER_0_CONTROL, field);
        apply_layer(EffectLayer::LAYER_1_ARCHETYPE, field);
        apply_layer(EffectLayer::LAYER_2_STATUS, field);
        apply_layer(EffectLayer::LAYER_3_STATS, field);

     

        //--------------------------------
        //3. BUILD NEW STATE
        //--------------------------------
        new_state = get_stats_moidfied(field);

        //--------------------------------
        // CHECK STABLE
        //--------------------------------
        if (new_state == current_state)
        {
            return; 
        }

        //--------------------------------
        // 4.CHECK LOOP (cycle)
        //--------------------------------
        if (std::find(history.begin(), history.end(), new_state) != history.end())
        {
            return; 
        }

        //--------------------------------
        // 5.SAVE HISTORY
        //--------------------------------
        history.push_back(current_state);

        //--------------------------------
        // 6.NEXT
        //--------------------------------
        current_state = new_state;

        loop++;

    } while (loop < MAX_LOOP);


//--------------------------------
// 7.REMOVE INVALID EFFECTS (SAU LOOP)
//--------------------------------
std::vector<EffectInstance*> to_remove_instance;

for (EffectInstance* e : effect_list)
{
    if (e->reset())
    {
        to_remove_instance.push_back(e);
    }
}

// Remove sau khi mark
for (EffectInstance* e : to_remove_instance)
{
    remove_effect(e);
}
   
//8. PUSH EVENT TO CHAINCONTEX->EVENTQUEUE AND TRIGGE_EVETN


 EventManager::get_singleton()->get_chaincontext()->event_queue.insert( EventManager::get_singleton()->get_chaincontext()->event_queue.end(), trigger_continus.begin(), trigger_continus.end());
 EventManager::get_singleton()->trigger_events.insert( EventManager::get_singleton()->trigger_events.end(), trigger_continus.begin(), trigger_continus.end());

}


void EffectManager::update(std::vector<Card*>& field) {
    // -------------------------------
    // Update SPAEffect (Runtime-like)
    // -------------------------------
    std::vector<SPAEffect*> to_remove_spa;

    for (auto& spa_ptr : spa_effects) {
        SPAEffect* e = spa_ptr.get();

        bool condition_met = e->condition ? e->condition() : true;

        if (condition_met) {
            if (e->on_apply) e->on_apply();
        
        } 
    }
  for (auto& spa_ptr : spa_effects) {
        SPAEffect* e = spa_ptr.get();

    

        if (!e->is_valid) {
            to_remove_spa.push_back(e);
        
        } 
    }

      
    // Remove SPAEffect đã mark
    spa_effects.erase(
        std::remove_if(
            spa_effects.begin(),
            spa_effects.end(),
            [&](const std::unique_ptr<SPAEffect>& e_ptr) {
                return std::find(to_remove_spa.begin(), to_remove_spa.end(), e_ptr.get()) != to_remove_spa.end();
            }
        ),
        spa_effects.end()
    );

    
}