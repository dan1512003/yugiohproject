#include "uibase.h"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

UIBase::UIBase() {
}

UIBase::~UIBase() {
}

void UIBase::_bind_methods() {
    // Nếu muốn expose ra Godot editor thì bind ở đây
}

void UIBase::set_select_callback(std::function<void(UIBase*)> cb) {
    select_callback = cb;
}

void UIBase::trigger_select() {
    if (select_callback) {
        select_callback(this);
    }
}