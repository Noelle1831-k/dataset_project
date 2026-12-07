#include "common.hpp"

namespace engine {

bool dom_token(const std::string &field, const std::string &value, std::string &out) {
    static const std::vector<std::string> roots{"C", "D", "E", "F", "G", "A", "B"};
    static const std::vector<std::string> qualities{
        "maj", "min", "dom7", "dim", "aug", "sus2", "sus4"};
    if (field == "chord") {
        if (std::find(roots.begin(), roots.end(), value) == roots.end()) {
            return false;
        }
        out = value;
        return true;
    }
    if (field == "quality") {
        if (std::find(qualities.begin(), qualities.end(), value) == qualities.end()) {
            return false;
        }
        out = value;
        return true;
    }
    return false;
}

bool dom_number(const std::string &field, const std::string &text, i64 &out) {
    if (field == "id") {
        return lex_parse_int(text, 1, 9999, out);
    }
    if (field == "beats") {
        return lex_parse_int(text, 1, 16, out);
    }
    if (field == "velocity") {
        return lex_parse_int(text, 40, 120, out);
    }
    return false;
}

EventResult dom_build(const Args &args) {
    if (args.size() != 5 || args.count("id") == 0 || args.count("chord") == 0
        || args.count("quality") == 0 || args.count("beats") == 0
        || args.count("velocity") == 0) {
        return EventResult{Status::BadArg, std::nullopt};
    }
    i64 id = 0;
    i64 beats = 0;
    i64 velocity = 0;
    std::string chord;
    std::string quality;
    if (!dom_number("id", args.at("id"), id)
        || !dom_number("beats", args.at("beats"), beats)
        || !dom_number("velocity", args.at("velocity"), velocity)
        || !dom_token("chord", args.at("chord"), chord)
        || !dom_token("quality", args.at("quality"), quality)) {
        return EventResult{Status::BadArg, std::nullopt};
    }
    return EventResult{Status::Ok, Event{id, chord, quality, beats, velocity}};
}

EventResult dom_patch(const Event &base, const Args &patch) {
    if (patch.empty()) {
        return EventResult{Status::BadArg, std::nullopt};
    }
    Event changed = base;
    for (const auto &pair : patch) {
        if (pair.first == "chord") {
            if (!dom_token("chord", pair.second, changed.chord)) {
                return EventResult{Status::BadArg, std::nullopt};
            }
        } else if (pair.first == "quality") {
            if (!dom_token("quality", pair.second, changed.quality)) {
                return EventResult{Status::BadArg, std::nullopt};
            }
        } else if (pair.first == "beats") {
            if (!dom_number("beats", pair.second, changed.beats)) {
                return EventResult{Status::BadArg, std::nullopt};
            }
        } else if (pair.first == "velocity") {
            if (!dom_number("velocity", pair.second, changed.velocity)) {
                return EventResult{Status::BadArg, std::nullopt};
            }
        } else {
            return EventResult{Status::BadArg, std::nullopt};
        }
    }
    return EventResult{Status::Ok, changed};
}

std::string dom_fields(const Event &event) {
    return "id=" + std::to_string(event.id) + " chord=" + event.chord
        + " quality=" + event.quality + " beats=" + std::to_string(event.beats)
        + " velocity=" + std::to_string(event.velocity);
}

std::string dom_render(const Event &event) {
    return "EVENT " + dom_fields(event);
}

}  // namespace engine
