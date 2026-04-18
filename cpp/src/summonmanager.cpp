#include "summonmanager.h"
#include "gamecontroller.h"
#include "gamelogic.h"
#include "monstercarddata.h"
#include "zone.h"
#include "field.h"
#include "player.h"
#include "operationmanager.h"
using namespace godot;

SummonManager* SummonManager::singleton = nullptr;

SummonManager::SummonManager() {
    singleton = this;

summons[TypeSummon::NORMAL] =
[this](StringName name,
        std::vector<GameEvent*> e,
       Card* card,
       GameController* controller,
       GameLogic* gamelogic)
{
   
  
    OperationManager::get_singleton()->execute(
        "summon_normal",
        e,
        card,
        controller,
        gamelogic
    );
};

summons[TypeSummon::SPECIAL] =
[](StringName name,std::vector<GameEvent*>, Card*, GameController*, GameLogic*) {};

summons[TypeSummon::SYNCHRO] =
[](StringName name,std::vector<GameEvent*>, Card*, GameController*, GameLogic*) {};

summons[TypeSummon::XYZ] =
[](StringName name,std::vector<GameEvent*> e, Card* card, GameController* controller, GameLogic* gamelogic) {

    OperationManager::get_singleton()->execute(
name,
e,
card,
controller,
gamelogic

    );
    
};

}

SummonManager::~SummonManager() {
    if (singleton == this)
        singleton = nullptr;
}

SummonManager* SummonManager::get_singleton() {
    return singleton;
}

void SummonManager::_bind_methods() {}

void SummonManager::execute(
    TypeSummon type,
    StringName name,
    std::vector<GameEvent*> event,
    Card* card,
    GameController* controller,
    GameLogic* gamelogic)
{
    if (summons.count(type))
        summons[type](name,event, card, controller, gamelogic);
}