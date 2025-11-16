// EventBus.h
module;
#include <iostream>
#include <vector>
#include <map>
#include <functional>
#include <typeinfo>

export module scenebus;
// Base class for all events
export struct Event {};

// A specific event type
export struct StartGameEvent : Event {};

export class EventBus {
public:
    // Subscriber registers a callback function for a specific event type.
    template <typename T>
    void subscribe(std::function<void()> callback) {
        // T is the event type (e.g., StartGameEvent)
        // We cast T to a void* to use it as a key
        callbacks[typeid(T).hash_code()].push_back(callback);
    }

    // Publisher publishes an event.
    template <typename T>
    void publish() {
        // Find the list of callbacks for this event type
        auto it = callbacks.find(typeid(T).hash_code());
        if (it != callbacks.end()) {
            // Call each registered function
            for (const auto& callback : it->second) {
                callback();
            }
        }
    }

private:
    std::map<size_t, std::vector<std::function<void()>>> callbacks;
};
