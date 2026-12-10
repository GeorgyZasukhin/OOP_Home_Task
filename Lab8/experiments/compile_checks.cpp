#include "Catalog.h"

struct Immovable
{
    Immovable() = default;
    Immovable(const Immovable&) = delete;
    Immovable(Immovable&&) = delete;
};

Catalog<Immovable> rejected;
