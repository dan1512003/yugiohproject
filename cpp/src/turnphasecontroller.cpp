#include "turnphasecontroller.h"
TurnPhaseController *TurnPhaseController::singleton = nullptr;




TurnPhaseController::TurnPhaseController(){
     singleton = this;
}
TurnPhaseController::~TurnPhaseController(){
    if (singleton == this)
        singleton = nullptr;
}
void TurnPhaseController::_bind_methods() {

    ADD_SIGNAL(MethodInfo("phase_changed",
        PropertyInfo(Variant::INT, "phase")));

}

void TurnPhaseController::_ready() {

     

}
  void TurnPhaseController::draw_phase(){
    emit_signal("phase_changed", (int)Phase::DRAW);
}

void TurnPhaseController::standby_phase(){
    emit_signal("phase_changed", (int)Phase::STANDBY);
}

void TurnPhaseController::main1_phase(){
    emit_signal("phase_changed", (int)Phase::MAIN1);
}

void TurnPhaseController::battle_phase(){
    emit_signal("phase_changed", (int)Phase::BATTLE);
}

void TurnPhaseController::main2_phase(){
    emit_signal("phase_changed", (int)Phase::MAIN2);
}

void TurnPhaseController::end_phase(){
    emit_signal("phase_changed", (int)Phase::END);
}
