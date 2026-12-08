#pragma once

namespace math {

    /**
     * Gemeinsames Interface (die "Component" im Decorator-Pattern).
     *
     * Sowohl die echte Implementierung als auch alle Decorators implementieren
     * dieses Interface. Der Client kennt nur diesen Typ und weiß nicht, ob er
     * gerade mit dem "Kern" oder mit einer Kette aus Decorators spricht.
     */
    class Calculator {
    public:
        // Virtueller Destruktor: Pflicht, sobald man Objekte über einen
        // Basisklassen-Zeiger (hier unique_ptr<Calculator>) löscht.
        virtual ~Calculator() = default;

        virtual auto add(double a, double b) -> double = 0;
        virtual auto sub(double a, double b) -> double = 0;
    };

} // namespace math
