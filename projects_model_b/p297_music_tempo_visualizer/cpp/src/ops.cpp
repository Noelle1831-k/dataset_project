#include "common.hpp"

namespace engine {
using namespace std;

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

bool OperationEngine::load(const Args& args, string& output, Status& status) {
    const string& id = args.at("id");
    if (!lex_is_track_id(id)) {
        status = Status::BadArg;
        return false;
    }
    i64 base = 0;
    i64 bars_value = 0;
    if (!lex_parse_int(args.at("bpm"), 40, 240, base, status) ||
        !lex_parse_int(args.at("bars"), 4, 32, bars_value, status)) {
        return false;
    }
    const string& style = args.at("style");
    if (!dom_valid_style(style)) {
        status = Status::BadArg;
        return false;
    }
    Track track = dom_create_track(id, base, static_cast<int>(bars_value), style);
    if (!registry_.add(track)) {
        status = Status::Duplicate;
        return false;
    }
    ostringstream line;
    line << "LOAD id=" << id << " bars=" << bars_value << " base=" << base
         << " style=" << style;
    output = line.str();
    status = Status::Ok;
    return true;
}

bool OperationEngine::set_tempo(const Args& args, string& output, Status& status) {
    const string& id = args.at("id");
    Track* track = registry_.find(id);
    if (track == nullptr) {
        status = Status::NotFound;
        return false;
    }
    i64 bar = 0;
    i64 tempo = 0;
    if (!lex_parse_int(args.at("bar"), 0, 31, bar, status) ||
        !lex_parse_int(args.at("bpm"), 20, 300, tempo, status)) {
        return false;
    }
    if (bar >= track->bars) {
        status = Status::BadArg;
        return false;
    }
    i64 old_value = track->values[static_cast<size_t>(bar)];
    track->values[static_cast<size_t>(bar)] = tempo;
    journal_.record(track->id, static_cast<int>(bar), old_value);
    ostringstream line;
    line << "SET id=" << track->id << " bar=" << bar << " old=" << old_value
         << " new=" << tempo;
    output = line.str();
    status = Status::Ok;
    return true;
}

bool OperationEngine::rollback(const Args& args, string& output, Status& status) {
    const string& id = args.at("id");
    Track* track = registry_.find(id);
    if (track == nullptr) {
        status = Status::NotFound;
        return false;
    }
    int bar = 0;
    i64 value = 0;
    if (!journal_.pop(track->id, bar, value)) {
        status = Status::Empty;
        return false;
    }
    track->values[static_cast<size_t>(bar)] = value;
    ostringstream line;
    line << "ROLLBACK id=" << track->id << " bar=" << bar << " bpm=" << value;
    output = line.str();
    status = Status::Ok;
    return true;
}
}
