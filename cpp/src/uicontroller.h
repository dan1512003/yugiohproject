#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/typed_array.hpp>

using namespace godot;

class UIBase;

class UIController : public Node {
    GDCLASS(UIController, Node);

private:
    // dùng NodePath giống Field
    TypedArray<NodePath> ui_paths;

protected:
    static void _bind_methods();

public:
    UIController();
    ~UIController();

    // setter getter
    void set_ui_paths(const TypedArray<NodePath>& paths);
    TypedArray<NodePath> get_ui_paths() const;

    
    // void hide_all();
    // void show_all();
    // void trigger_all();
};