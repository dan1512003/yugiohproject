
#pragma once

#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

class IEventListener : public Resource {
    GDCLASS(IEventListener, Resource);
protected:
    static void _bind_methods();

};