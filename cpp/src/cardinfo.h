#pragma once

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/label3d.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

class CardInfo : public Node3D {
    GDCLASS(CardInfo, Node3D);

private:

    Label3D* name_label = nullptr;
    Label* description_label = nullptr; 
    MeshInstance3D* img = nullptr;

protected:
    static void _bind_methods();

public:

    CardInfo();
    ~CardInfo();

    void set_name_label(Label3D* label);
    Label3D* get_name_label() const;

     void set_description_label(Label* label);
    Label* get_description_label() const;

    void set_img(MeshInstance3D* mesh);
    MeshInstance3D* get_img() const;
};