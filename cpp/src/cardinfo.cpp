#include "cardinfo.h"

void CardInfo::_bind_methods() {

    // NAME LABEL
    ClassDB::bind_method(D_METHOD("set_name_label","label"), &CardInfo::set_name_label);
    ClassDB::bind_method(D_METHOD("get_name_label"), &CardInfo::get_name_label);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::OBJECT,
            "name_label",
            PROPERTY_HINT_NODE_TYPE,
            "Label3D"
        ),
        "set_name_label",
        "get_name_label"
    );


    // DESCRIPTION LABEL
   ClassDB::bind_method(D_METHOD("set_description_label", "label"), &CardInfo::set_description_label);
    ClassDB::bind_method(D_METHOD("get_description_label"), &CardInfo::get_description_label);

      ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "description_label", PROPERTY_HINT_NODE_TYPE, "Label"),
        "set_description_label", "get_description_label");


    // IMAGE
    ClassDB::bind_method(D_METHOD("set_img","mesh"), &CardInfo::set_img);
    ClassDB::bind_method(D_METHOD("get_img"), &CardInfo::get_img);

    ADD_PROPERTY(
        PropertyInfo(
            Variant::OBJECT,
            "img",
            PROPERTY_HINT_NODE_TYPE,
            "MeshInstance3D"
        ),
        "set_img",
        "get_img"
    );
}

CardInfo::CardInfo() {}
CardInfo::~CardInfo() {}

void CardInfo::set_name_label(Label3D* label) {
    name_label = label;
}

Label3D* CardInfo::get_name_label() const {
    return name_label;
}

void CardInfo::set_description_label(Label* label) {
    description_label = label;
}

Label* CardInfo::get_description_label() const {
    return description_label;
}
void CardInfo::set_img(MeshInstance3D* mesh) {
    img = mesh;
}

MeshInstance3D* CardInfo::get_img() const {
    return img;
}