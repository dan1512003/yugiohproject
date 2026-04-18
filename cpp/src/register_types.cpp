
#include "register_types.h"
#include "gamecontroller.h"
#include "zone.h"
#include "field.h"
#include "carddata.h"
#include "card.h"
#include "conditionmanager.h"
#include "effect.h"
#include "eventlistener.h"
#include "gameaction.h"
#include "gameevent.h"
#include "gamelogic.h"
#include "monstercarddata.h"
#include "operationmanager.h"
#include "spellcarddata.h"
#include "summon.h"
#include "summonmanager.h"
#include "trapcarddata.h"
#include "turnphasecontroller.h"
#include "cardinfo.h"
#include "cardselect.h"
#include "uiselect.h"
#include "player.h"
#include "actionnode.h"
#include "deck.h"
#include "effectmanager.h"
#include "uibase.h"
#include "uicontroller.h"
#include "uiselectposition.h"
#include "uiconfirm.h"
#include "trackermanager.h"
#include "uiselecteffect.h"
#include "effectselect.h"
#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

void initialize_example_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
GDREGISTER_RUNTIME_CLASS(UIController);
	GDREGISTER_RUNTIME_CLASS(GameController);
		GDREGISTER_RUNTIME_CLASS(Zone);
	GDREGISTER_RUNTIME_CLASS(Field);

	GDREGISTER_RUNTIME_CLASS(TurnPhaseController);
	GDREGISTER_RUNTIME_CLASS(Card);
	GDREGISTER_RUNTIME_CLASS(CardData);
	GDREGISTER_RUNTIME_CLASS(ConditionManager);
	GDREGISTER_RUNTIME_CLASS(IEventListener);
	GDREGISTER_RUNTIME_CLASS(Effect);
	GDREGISTER_RUNTIME_CLASS(EventManager);
	GDREGISTER_RUNTIME_CLASS(ActionSystem);
	// GDREGISTER_RUNTIME_CLASS(GameEvent);
	GDREGISTER_RUNTIME_CLASS(GameLogic);
	GDREGISTER_RUNTIME_CLASS(MonsterCard);
	GDREGISTER_RUNTIME_CLASS(OperationManager);
	GDREGISTER_RUNTIME_CLASS(SpellCard);
	GDREGISTER_RUNTIME_CLASS(Summon);
	GDREGISTER_RUNTIME_CLASS(SummonManager);
	GDREGISTER_RUNTIME_CLASS(TrapCard);
    GDREGISTER_RUNTIME_CLASS(CardInfo);
    GDREGISTER_RUNTIME_CLASS(CardSelect);
	GDREGISTER_RUNTIME_CLASS(EffectSelect);
	GDREGISTER_RUNTIME_CLASS(UIBase);
	GDREGISTER_RUNTIME_CLASS(UISelect);
	GDREGISTER_RUNTIME_CLASS(UISelectPosition);
	GDREGISTER_RUNTIME_CLASS(UIConfirm);
	GDREGISTER_RUNTIME_CLASS(UISelectEffect);
    GDREGISTER_RUNTIME_CLASS(TrackerManager);
	GDREGISTER_RUNTIME_CLASS(Player);
	GDREGISTER_RUNTIME_CLASS(EffectManager);
	GDREGISTER_RUNTIME_CLASS(ActionNode);
	GDREGISTER_RUNTIME_CLASS(DeckEntry);

	
}

void uninitialize_example_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}

extern "C" {
// Initialization.
GDExtensionBool GDE_EXPORT example_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
	godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

	init_obj.register_initializer(initialize_example_module);
	init_obj.register_terminator(uninitialize_example_module);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

	return init_obj.init();
}
}