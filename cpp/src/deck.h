#ifndef DECK_H
#define DECK_H
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/resource.hpp>


#include "carddata.h"

using namespace godot;
class CardData;
class DeckEntry : public Resource {
    GDCLASS(DeckEntry, Resource);

private:
    Ref<CardData> card;
    int count = 1;

protected:
    static void _bind_methods();

public:
    // setter / getter
    void set_card(Ref<CardData> p_card);
    Ref<CardData> get_card() const;

    void set_count(int p_count);
    int get_count() const;
};

#endif // DECK_H