#pragma once

namespace composite {
    class Konto;
    class KontoGruppe;
}

namespace composite::visitor {

    /**
     * Visitor-Interface für den Konten-Baum.
     * Neben visit() gibt es zwei Hooks: init() vor dem Durchlauf und dispose()
     * danach. Sie erlauben Visitors mit Zustand (z. B. eine Summe, die vor dem
     * Start auf 0 gesetzt und am Ende ausgegeben wird).
     */
    class konto_visitor {
    public:
        virtual ~konto_visitor() = default;

        virtual auto init() -> void = 0;
        virtual auto dispose() -> void = 0;
        virtual auto visit(Konto &konto) -> void = 0;
        virtual auto visit(KontoGruppe &kontoGruppe) -> void = 0;
    };

} // namespace composite::visitor
