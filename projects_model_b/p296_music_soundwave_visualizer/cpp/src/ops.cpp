#include "common.hpp"

#include <map>

using namespace std;

namespace engine {

static std::map<string, string> decode_fields(const vector<string> &args,
                                              size_t start) {
    if (start >= args.size()) throw CliError("ARG");
    vector<string> rest(args.begin() + static_cast<long>(start), args.end());
    vector<Pair> pairs = lex_assignments(rest);
    std::map<string, string> assigned;
    for (const Pair &pair : pairs) {
        if (pair.key != "bpm" && pair.key != "duration" &&
            pair.key != "style" && pair.key != "color" &&
            pair.key != "zoom") {
            throw CliError("ARG");
        }
        assigned[pair.key] = pair.value;
    }
    if (assigned.empty()) throw CliError("ARG");
    return assigned;
}

OperationEngine::OperationEngine(Registry &repository, JournalLog &journal)
    : repository_(repository), journal_(journal) {}

string OperationEngine::op_register(const vector<string> &args) {
    if (args.empty() || !lex_valid_id(args[0])) return "ERR ARG";
    if (repository_.find(args[0]) != nullptr) return "ERR DUPLICATE";
    try {
        std::map<string, string> assigned = decode_fields(args, 1);
        if (assigned.count("bpm") == 0 || assigned.count("duration") == 0 ||
            assigned.count("style") == 0 || assigned.count("color") == 0) {
            throw CliError("ARG");
        }
        i64 bpm = lex_int(assigned["bpm"], 40, 240);
        i64 duration = lex_int(assigned["duration"], 1000, 600000);
        string zoom_text = assigned.count("zoom") ? assigned["zoom"] : "100";
        i64 zoom = lex_int(zoom_text, 50, 200);
        Track track = dom_make_track(args[0], bpm, duration, assigned["style"],
                                     assigned["color"], zoom);
        journal_.capture(repository_);
        repository_.add(track);
        return "OK REGISTER id=" + track.id;
    } catch (const CliError &error) {
        return "ERR " + error.code;
    }
}

string OperationEngine::op_update(const vector<string> &args) {
    if (args.size() < 2 || !lex_valid_id(args[0])) return "ERR ARG";
    const Track *found = repository_.find(args[0]);
    if (found == nullptr) return "ERR NOT_FOUND";
    Track current = *found;
    try {
        std::map<string, string> assigned = decode_fields(args, 1);
        if (assigned.count("bpm")) current.bpm = lex_int(assigned["bpm"], 40, 240);
        if (assigned.count("duration")) {
            current.duration = lex_int(assigned["duration"], 1000, 600000);
        }
        if (assigned.count("zoom")) current.zoom = lex_int(assigned["zoom"], 50, 200);
        if (assigned.count("style")) current.style = assigned["style"];
        if (assigned.count("color")) current.color = assigned["color"];
        Track updated = dom_make_track(current.id, current.bpm, current.duration,
                                       current.style, current.color,
                                       current.zoom);
        journal_.capture(repository_);
        repository_.put(updated);
        return "OK UPDATE id=" + args[0] + " changes=" +
               to_string(assigned.size());
    } catch (const CliError &error) {
        return "ERR " + error.code;
    }
}

string OperationEngine::op_remove(const vector<string> &args) {
    if (args.size() != 1 || !lex_valid_id(args[0])) return "ERR ARG";
    if (repository_.find(args[0]) == nullptr) return "ERR NOT_FOUND";
    journal_.capture(repository_);
    repository_.remove(args[0]);
    return "OK REMOVE id=" + args[0];
}

string OperationEngine::op_rollback(const vector<string> &args) {
    if (args.size() != 1) return "ERR ARG";
    i64 steps = 0;
    try {
        steps = lex_int(args[0], 1, 100000);
    } catch (const CliError &error) {
        return "ERR " + error.code;
    }
    int remaining = journal_.rollback(steps, repository_);
    if (remaining < 0) return "ERR ROLLBACK_DEPTH";
    return "OK ROLLBACK steps=" + to_string(steps) +
           " remaining=" + to_string(remaining);
}

}
