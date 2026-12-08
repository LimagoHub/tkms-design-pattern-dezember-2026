//
// Created by JoachimWagner on 08.12.2026.
//

#pragma once
#include <any>
#include <functional>
#include <string>

struct PropertyChangedEventArgs {
    const std::any sender;
    const std::string propertyName;
    const std::any oldValue;
    const std::any newValue;
};

class PropertyChangedEvent {

public:
    using Handler = std::function<void(const PropertyChangedEventArgs &)>;

    // Beobachter anmelden.
    auto subscribe(Handler handler) -> void {
        handlers_.emplace_back(std::move(handler));
    }

    // Alle angemeldeten Beobachter benachrichtigen, in der Reihenfolge der Anmeldung.
    auto fire(const PropertyChangedEventArgs &args) -> void {
        for (auto &handler : handlers_) {
            handler(args);
        }
    }

private:
    std::vector<Handler> handlers_;
};
