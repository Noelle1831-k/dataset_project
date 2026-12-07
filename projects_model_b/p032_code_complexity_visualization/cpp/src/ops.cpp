#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string map_error_code(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::Syntax: return "SYNTAX";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Duplicate: return "DUP_ID";
        case Status::Unknown: return "CMD";
        default: return "ARG";
    }
}

void apply_register(Registry& registry, Journal& journal,
                    const unordered_map<string, string>& pairs,
                    vector<string>& output) {
    lex_ensure_keys(pairs, {"id", "lang", "loc", "cyclo", "depth", "dup"},
                    {"id", "lang", "loc", "cyclo", "depth", "dup"});
    string ident = pairs.at("id");
    if (!dom_valid_id(ident)) throw CliError(Status::BadArg);
    string lang = lex_parse_choice(pairs.at("lang"), {"c", "cpp", "js", "py"});
    MetricUpdate values = lex_parse_metrics(pairs);
    if (values.dup > values.loc) throw CliError(Status::BadArg);
    if (registry.contains(ident)) throw CliError(Status::Duplicate);
    Snippet snippet = dom_build(ident, lang, values.loc, values.cyclo,
                                values.depth, values.dup, registry.next_seq());
    registry.put(snippet);
    journal.record("register", ident, nullptr);
    output.push_back("OK REGISTER id=" + ident + " risk=" +
                     to_string(snippet.risk) + " grade=" + snippet.grade);
}

void apply_update(Registry& registry, Journal& journal,
                  const unordered_map<string, string>& pairs,
                  vector<string>& output) {
    lex_ensure_keys(pairs, {"id", "loc", "cyclo", "depth", "dup"}, {"id"});
    string ident = pairs.at("id");
    if (!dom_valid_id(ident)) throw CliError(Status::BadArg);
    Snippet* current = registry.find(ident);
    if (current == nullptr) throw CliError(Status::NotFound);
    MetricUpdate changes = lex_parse_metrics(pairs, true);
    i64 merged_loc = changes.has_loc ? changes.loc : current->loc;
    i64 merged_dup = changes.has_dup ? changes.dup : current->dup;
    if (merged_dup > merged_loc) throw CliError(Status::BadArg);
    Snippet before = *current;
    Snippet revised = dom_revised(before, changes);
    registry.put(revised);
    journal.record("update", ident, &before);
    output.push_back("OK UPDATE id=" + ident + " risk=" +
                     to_string(revised.risk) + " grade=" + revised.grade);
}

void apply_remove(Registry& registry, Journal& journal,
                  const unordered_map<string, string>& pairs,
                  vector<string>& output) {
    lex_ensure_keys(pairs, {"id"}, {"id"});
    string ident = pairs.at("id");
    if (!dom_valid_id(ident)) throw CliError(Status::BadArg);
    const Snippet* current = registry.find(ident);
    if (current == nullptr) throw CliError(Status::NotFound);
    Snippet before = *current;
    registry.remove(ident);
    journal.record("remove", ident, &before);
    output.push_back("OK REMOVE id=" + ident);
}

void apply_rollback(Registry& registry, Journal& journal,
                    const unordered_map<string, string>& pairs,
                    vector<string>& output) {
    lex_ensure_keys(pairs, {"steps"});
    i64 steps = pairs.count("steps") == 0 ? 1 : lex_parse_uint(pairs.at("steps"), 1, 1000);
    if (journal.depth() == 0) throw CliError(Status::Empty);
    i64 reverted = journal.rollback(registry, steps);
    output.push_back("OK ROLLBACK reverted=" + to_string(reverted) +
                     " remaining=" + to_string(journal.depth()));
}

void apply_filter(Registry& registry,
                  const unordered_map<string, string>& pairs,
                  vector<string>& output) {
    FilterSpec spec = srch_build_filter(pairs);
    vector<Snippet> chosen = srch_filter(registry.all(), spec);
    output = met_filter(chosen);
}

void apply_leaderboard(Registry& registry,
                       const unordered_map<string, string>& pairs,
                       vector<string>& output) {
    LeaderSpec spec = srch_build_leader(pairs);
    vector<Snippet> chosen = srch_rank(registry.all(), spec);
    output = met_leaderboard(chosen, spec);
}

void apply_report(Registry& registry,
                  const unordered_map<string, string>& pairs,
                  vector<string>& output) {
    lex_ensure_keys(pairs, {});
    output = met_report(registry.all());
}
}  // namespace

bool Engine::execute(const ParsedLine& line, std::vector<std::string>& output) {
    try {
        if (line.command == "REGISTER") {
            apply_register(registry, journal, line.pairs, output);
        } else if (line.command == "UPDATE") {
            apply_update(registry, journal, line.pairs, output);
        } else if (line.command == "REMOVE") {
            apply_remove(registry, journal, line.pairs, output);
        } else if (line.command == "ROLLBACK") {
            apply_rollback(registry, journal, line.pairs, output);
        } else if (line.command == "FILTER") {
            apply_filter(registry, line.pairs, output);
        } else if (line.command == "LEADERBOARD") {
            apply_leaderboard(registry, line.pairs, output);
        } else if (line.command == "REPORT") {
            apply_report(registry, line.pairs, output);
        } else {
            output.push_back("ERR CMD");
            return false;
        }
        return true;
    } catch (const CliError& error) {
        output.push_back("ERR " + map_error_code(error.code));
        return false;
    } catch (const std::exception&) {
        output.push_back("ERR ARG");
        return false;
    }
}
