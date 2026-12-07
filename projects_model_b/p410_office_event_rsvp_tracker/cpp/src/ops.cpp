#include "common.hpp"

namespace engine {

Mutation create_event(Registry& registry, const std::string& id, i64 capacity) {
    Mutation mutation;
    mutation.status = registry.create(id, capacity);
    return mutation;
}

Mutation apply_rsvp(Registry& registry, const std::string& id, const std::string& guest,
                    const std::string& status) {
    Mutation mutation;
    Event* event = registry.get(id);
    if (event == nullptr) {
        mutation.status = Status::NotFound;
        return mutation;
    }
    mutation.has_snapshot = true;
    mutation.snapshot = *event;
    const auto previous = event->guests.find(guest);
    const bool was_yes = previous != event->guests.end() && previous->second == "yes";
    if (status == "yes" && !was_yes && confirmed_full(*event)) {
        mutation.status = Status::Full;
        mutation.has_snapshot = false;
        return mutation;
    }
    event->guests[guest] = status;
    return mutation;
}

Mutation cancel_rsvp(Registry& registry, const std::string& id, const std::string& guest) {
    Mutation mutation;
    Event* event = registry.get(id);
    if (event == nullptr || event->guests.find(guest) == event->guests.end()) {
        mutation.status = Status::NotFound;
        return mutation;
    }
    mutation.has_snapshot = true;
    mutation.snapshot = *event;
    event->guests.erase(guest);
    return mutation;
}

}  // namespace engine
