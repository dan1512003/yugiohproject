#include "deck.h"
#include "carddata.h"
void DeckEntry::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_card", "card"), &DeckEntry::set_card);
    ClassDB::bind_method(D_METHOD("get_card"), &DeckEntry::get_card);

    ClassDB::bind_method(D_METHOD("set_count", "count"), &DeckEntry::set_count);
    ClassDB::bind_method(D_METHOD("get_count"), &DeckEntry::get_count);

    ADD_PROPERTY(
        PropertyInfo(Variant::OBJECT, "card", PROPERTY_HINT_RESOURCE_TYPE, "CardData"),
        "set_card",
        "get_card"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "count"),
        "set_count",
        "get_count"
    );
}



void DeckEntry::set_card(Ref<CardData> p_card) {
    card = p_card;
}

Ref<CardData> DeckEntry::get_card() const {
    return card;
}

void DeckEntry::set_count(int p_count) {
    count = p_count;
}

int DeckEntry::get_count() const {
    return count;
}