#include "common.hpp"

using namespace std;

namespace engine {

vector<string> inspect_track(const Registry &registry, const vector<string> &tokens) {
    string ident;
    if (tokens.size() == 1 && tokens[0].find('=') == string::npos) {
        ident = tokens[0];
    } else {
        Args args;
        if (!to_pairs(tokens, args) || !reject_unknown(args, {"id"})) {
            return {"ERR SYNTAX"};
        }
        if (!has_key(args, "id")) {
            return {"ERR ARG"};
        }
        ident = args.at("id");
    }
    if (!validate_id(ident)) {
        return {"ERR ARG"};
    }
    const Track *track = registry.get(ident);
    if (track == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    Profile profile = compute_profile(*track);
    ostringstream head;
    head << "TRACK " << track->ident << " key=" << track->key << " tempo=" << track->tempo
         << " instr=" << track->instr << " harm=" << track->harm << " loud=" << track->loud;
    return {head.str(), render_profile(profile), "OK INSPECT " + track->ident};
}

vector<string> dispatch(OperationEngine &engine, const Registry &registry,
                        const string &verb, const vector<string> &tokens) {
    if (verb == "REGISTER" || verb == "UPDATE" || verb == "REMOVE" || verb == "ROLLBACK") {
        return engine.run(verb, tokens);
    }
    if (verb == "FILTER") {
        return filter_tracks(registry, tokens);
    }
    if (verb == "LEADERBOARD") {
        return leaderboard(registry, tokens);
    }
    if (verb == "INSPECT") {
        return inspect_track(registry, tokens);
    }
    if (verb == "REPORT") {
        return bucket_report(registry, tokens);
    }
    return {"ERR SYNTAX"};
}

int run(istream &input, ostream &output) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(input, raw)) {
        if (is_blank(raw)) {
            continue;
        }
        ParsedLine parsed = parse_command(raw);
        if (parsed.verb.empty()) {
            continue;
        }
        if (parsed.verb == "EXIT" || parsed.verb == "QUIT") {
            if (!parsed.tokens.empty()) {
                output << "ERR SYNTAX\n";
                continue;
            }
            output << "BYE\n";
            return 0;
        }
        for (const string &line : dispatch(engine, registry, parsed.verb, parsed.tokens)) {
            output << line << "\n";
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run(cin, cout);
}
