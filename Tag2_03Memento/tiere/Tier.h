#pragma once

/// Gemeinsame Basisklasse der Tiere (virtueller Destruktor, weil polymorph genutzt).
class Tier {
public:
    Tier() = default;
    virtual ~Tier() = default;
};
