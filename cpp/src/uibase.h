#pragma once

#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <functional>

using namespace godot;

class UIBase : public CanvasLayer {
    GDCLASS(UIBase, CanvasLayer);

protected:
    static void _bind_methods();

private:
    // callback private
    std::function<void(UIBase*)> select_callback;

public:
    UIBase();
    ~UIBase();

    // setter
    void set_select_callback(std::function<void(UIBase*)> cb);

    //  trigger callback
    void trigger_select();
};