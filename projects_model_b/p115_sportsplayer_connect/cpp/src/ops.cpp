#include "common.hpp"
using namespace std;
using namespace engine;

static string upper_copy(const string& source) {
    string result = source;
    transform(result.begin(), result.end(), result.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    return result;
}

static vector<string> op_register(Registry& registry, Journal& journal,
                                  const vector<string>& args) {
    Athlete athlete;
    string error;
    if (!decode_athlete(args, athlete, error)) {
        return {"ERR " + error};
    }
    if (registry.get(athlete.id) != nullptr) {
        return {"ERR EXISTS"};
    }
    journal.record(registry.snapshot());
    registry.add(athlete);
    ostringstream out;
    out << "OK REGISTER " << athlete.id << ' ' << athlete.name << ' '
        << athlete.sport << ' ' << athlete.skill << ' ' << athlete.avail;
    return {out.str()};
}

static vector<string> op_update(Registry& registry, Journal& journal,
                                const vector<string>& args) {
    if (args.size() != 2) {
        return {"ERR SYNTAX"};
    }
    i64 aid = 0;
    string field;
    string raw;
    if (!parse_int(args[0], 1, 9999, aid) ||
        !parse_assignment(args[1], field, raw)) {
        return {"ERR ARG"};
    }
    Athlete* athlete = registry.get(aid);
    if (athlete == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    Athlete candidate = *athlete;
    string error;
    if (!apply_field(candidate, field, raw, error)) {
        return {"ERR " + error};
    }
    journal.record(registry.snapshot());
    athlete->name = candidate.name;
    athlete->sport = candidate.sport;
    athlete->skill = candidate.skill;
    athlete->avail = candidate.avail;
    return {"OK UPDATE " + to_string(aid) + " " + field + "=" + raw};
}

static vector<string> op_remove(Registry& registry, Journal& journal,
                                const vector<string>& args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    i64 aid = 0;
    if (!parse_int(args[0], 1, 9999, aid)) {
        return {"ERR ARG"};
    }
    if (registry.get(aid) == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    journal.record(registry.snapshot());
    registry.remove(aid);
    return {"OK REMOVE " + to_string(aid)};
}

static vector<string> op_match(Registry& registry, Journal& journal,
                               const vector<string>& args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    i64 aid = 0;
    if (!parse_int(args[0], 1, 9999, aid)) {
        return {"ERR ARG"};
    }
    Athlete* subject = registry.get(aid);
    if (subject == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    MatchChoice choice = best_partner(registry, *subject);
    if (!choice.found) {
        return {"ERR EMPTY"};
    }
    i64 score = max<i64>(0, 1000 - 40 * choice.skill_gap - 8 * choice.avail_gap);
    journal.record(registry.snapshot());
    subject->matches += 1;
    registry.get(choice.partner)->matches += 1;
    ostringstream out;
    out << "MATCH " << subject->id << ' ' << choice.partner
        << " avail_gap=" << choice.avail_gap << " skill_gap=" << choice.skill_gap
        << " score=" << score;
    return {out.str()};
}

static vector<string> op_filter(Registry& registry, const vector<string>& args) {
    FilterSpec spec;
    if (!parse_filter(args, spec)) {
        return {"ERR ARG"};
    }
    vector<Athlete> rows = filter_rows(registry, spec);
    vector<string> lines = {"FILTER " + to_string(rows.size())};
    for (const Athlete& athlete : rows) {
        ostringstream out;
        out << "ROW " << athlete.id << ' ' << athlete.name << ' ' << athlete.sport
            << ' ' << athlete.skill << ' ' << athlete.avail << ' ' << athlete.matches;
        lines.push_back(out.str());
    }
    return lines;
}

static vector<string> op_rollback(Registry& registry, Journal& journal,
                                  const vector<string>& args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    i64 steps = 0;
    if (!parse_int(args[0], 1, 1000, steps)) {
        return {"ERR ARG"};
    }
    if (!journal.rollback(registry, steps)) {
        return {"ERR EMPTY"};
    }
    return {"ROLLBACK " + to_string(steps) + " " + to_string(journal.size())};
}

static vector<string> op_inspect(Registry& registry, const vector<string>& args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    i64 aid = 0;
    if (!parse_int(args[0], 1, 9999, aid)) {
        return {"ERR ARG"};
    }
    const Athlete* athlete = registry.get(aid);
    if (athlete == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    return {athlete_line(*athlete)};
}

static vector<string> op_stats(Registry& registry, const vector<string>& args) {
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    return render_stats(registry);
}

vector<string> engine::execute(Registry& registry, Journal& journal,
                               const vector<string>& tokens, bool& stop) {
    stop = false;
    if (tokens.empty()) {
        return {};
    }
    string command = upper_copy(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return {};
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "REGISTER") return op_register(registry, journal, args);
    if (command == "UPDATE") return op_update(registry, journal, args);
    if (command == "REMOVE") return op_remove(registry, journal, args);
    if (command == "MATCH") return op_match(registry, journal, args);
    if (command == "FILTER") return op_filter(registry, args);
    if (command == "ROLLBACK") return op_rollback(registry, journal, args);
    if (command == "INSPECT") return op_inspect(registry, args);
    if (command == "STATS") return op_stats(registry, args);
    return {"ERR SYNTAX"};
}
