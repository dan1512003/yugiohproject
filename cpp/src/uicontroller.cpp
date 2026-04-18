#include "uicontroller.h"
#include "uibase.h"

#include <godot_cpp/core/class_db.hpp>


using namespace godot;

UIController::UIController() {}
UIController::~UIController() {}

void UIController::_bind_methods() {

    ClassDB::bind_method(D_METHOD("set_ui_paths", "paths"), &UIController::set_ui_paths);
    ClassDB::bind_method(D_METHOD("get_ui_paths"), &UIController::get_ui_paths);

    ADD_PROPERTY(
        PropertyInfo(Variant::ARRAY, "ui_paths",
            PROPERTY_HINT_TYPE_STRING, "NodePath:UIBase"),
        "set_ui_paths",
        "get_ui_paths"
    );
}

// setter
void UIController::set_ui_paths(const TypedArray<NodePath>& paths) {
    ui_paths = paths;
}

// getter
TypedArray<NodePath> UIController::get_ui_paths() const {
    return ui_paths;
}