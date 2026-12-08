#pragma once

namespace math {

    /**
     * Opakes Memento-Interface: Es hat absichtlich keine Methoden.
     * Von außen kann man ein Memento nur aufbewahren und zurückgeben, aber
     * nicht hineinsehen. Den Inhalt kennt nur der Calculator (siehe dort).
     */
    class CalculatorMemento {
    public:
        virtual ~CalculatorMemento() = default;
    };

} // namespace math
