#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Track *require_track(Registry& registry, const string& ident) {
    Track *track = registry.get(ident);
    if (track == nullptr) throw Fault{"NOT_FOUND"};
    return track;
}

const Track *require_track(const Registry& registry, const string& ident) {
    const Track *track = registry.get(ident);
    if (track == nullptr) throw Fault{"NOT_FOUND"};
    return track;
}

vector<string> OperationEngine::register_track(const Args& args) {
    string ident = parse_id(args);
    if (!has_key(args, "style") || !has_key(args, "instrument")) {
        throw Fault{"SYNTAX"};
    }
    i64 tempo = parse_int(args, "tempo", false, 120, 40, 240);
    Track track = build_track(ident, args.at("style"), args.at("instrument"), tempo);
    if (registry_.exists(ident)) throw Fault{"EXISTS"};
    registry_.create(track);
    ostringstream out;
    out << "OK REGISTERED id=" << ident << " style=" << track.style
        << " instrument=" << track.instrument << " tempo=" << track.tempo;
    return {out.str()};
}

vector<string> OperationEngine::append_note(const Args& args) {
    string ident = parse_id(args);
    Track *track = require_track(registry_, ident);
    if (!has_key(args, "note")) throw Fault{"SYNTAX"};
    i64 dur = parse_int(args, "dur", true, 0, 1, 8);
    i64 vel = parse_int(args, "vel", true, 0, 1, 127);
    Note note = build_note(args.at("note"), static_cast<int>(dur),
                           static_cast<int>(vel));
    if (track->notes.size() >= 64) throw Fault{"LIMIT"};
    journal_.capture(*track);
    track->notes.push_back(note);
    ostringstream out;
    out << "OK APPENDED id=" << ident << " index=" << track->notes.size()
        << " note=" << note.name << " midi=" << note.midi << " dur=" << note.dur
        << " vel=" << note.vel << " beats=" << track_beats(*track);
    return {out.str()};
}

vector<string> OperationEngine::update_note(const Args& args) {
    string ident = parse_id(args);
    Track *track = require_track(registry_, ident);
    i64 index = parse_int(args, "index", true, 0, 1,
                          static_cast<i64>(track->notes.size()));
    bool has_dur = has_key(args, "dur");
    bool has_vel = has_key(args, "vel");
    if (!has_dur && !has_vel) throw Fault{"SYNTAX"};
    i64 dur = has_dur ? parse_int(args, "dur", false, 0, 1, 8) : -1;
    i64 vel = has_vel ? parse_int(args, "vel", false, 0, 1, 127) : -1;
    Note& note = track->notes[static_cast<size_t>(index - 1)];
    journal_.capture(*track);
    if (has_dur) note.dur = static_cast<int>(dur);
    if (has_vel) note.vel = static_cast<int>(vel);
    ostringstream out;
    out << "OK UPDATED id=" << ident << " index=" << index << " dur=" << note.dur
        << " vel=" << note.vel << " beats=" << track_beats(*track);
    return {out.str()};
}

vector<string> OperationEngine::remove_notes(const Args& args) {
    string ident = parse_id(args);
    Track *track = require_track(registry_, ident);
    bool use_all = has_key(args, "all");
    bool has_index = has_key(args, "index");
    if (use_all == has_index) throw Fault{"SYNTAX"};
    i64 index = 0;
    if (use_all) {
        if (args.at("all") != "1") throw Fault{"ARG"};
    } else {
        index = parse_int(args, "index", true, 0, 1,
                          static_cast<i64>(track->notes.size()));
    }
    journal_.capture(*track);
    if (use_all) {
        track->notes.clear();
        return {"OK REMOVED id=" + ident + " all notes=0"};
    }
    track->notes.erase(track->notes.begin() + static_cast<size_t>(index - 1));
    ostringstream out;
    out << "OK REMOVED id=" << ident << " index=" << index
        << " notes=" << track->notes.size();
    return {out.str()};
}

vector<string> OperationEngine::rollback_track(const Args& args) {
    string ident = parse_id(args);
    require_track(registry_, ident);
    Track restored;
    if (!journal_.rollback(ident, restored)) throw Fault{"EMPTY"};
    registry_.replace(restored);
    ostringstream out;
    out << "OK ROLLBACK id=" << ident << " notes=" << restored.notes.size()
        << " beats=" << track_beats(restored);
    return {out.str()};
}

}  // namespace engine
