#include "common.hpp"
using namespace std;
using namespace engine;

Operations::Operations(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

string Operations::register_colony(const vector<string> &tokens) {
    if (tokens.size() != 6) return "ERR ARG";
    if (!lex::parse_id(tokens[1])) return "ERR SYNTAX";
    PlanetKind kind;
    if (!lex::parse_kind(tokens[2], kind)) return "ERR SYNTAX";
    int values[3];
    for (int index = 0; index < 3; ++index) {
        ParsedInt parsed = lex::parse_int(tokens[static_cast<size_t>(index + 3)], 0, 100);
        if (!parsed.ok) return parsed.error == Status::Range ? "ERR RANGE" : "ERR SYNTAX";
        values[index] = parsed.value;
    }
    if (registry_.find(tokens[1]) != nullptr) return "ERR EXISTS";
    Planet planet = dom::make_planet(tokens[1], kind, values[0], values[1], values[2]);
    if (!registry_.add(planet)) return "ERR CAPACITY";
    journal_.record(registry_);
    return "OK REGISTER " + planet.pid + " " + dom::status_of(planet);
}

string Operations::upgrade(const vector<string> &tokens) {
    if (tokens.size() != 4) return "ERR ARG";
    if (!lex::parse_id(tokens[1])) return "ERR SYNTAX";
    Field field;
    if (!lex::parse_field(tokens[2], field) || field == Field::Score) return "ERR SYNTAX";
    ParsedInt parsed = lex::parse_int(tokens[3], 1, 20);
    if (!parsed.ok) return parsed.error == Status::Range ? "ERR RANGE" : "ERR SYNTAX";
    Planet *planet = registry_.find(tokens[1]);
    if (planet == nullptr) return "ERR NOT_FOUND";
    int proposed = 0;
    if (!dom::upgrade_proposal(*planet, field, parsed.value, proposed)) return "ERR RANGE";
    dom::assign_field(*planet, field, proposed);
    journal_.record(registry_);
    return "OK UPGRADE " + planet->pid + " " + tokens[2] + " "
        + to_string(proposed) + " " + dom::status_of(*planet);
}

string Operations::remove(const vector<string> &tokens) {
    if (tokens.size() != 2) return "ERR ARG";
    if (!lex::parse_id(tokens[1])) return "ERR SYNTAX";
    if (!registry_.remove(tokens[1])) return "ERR NOT_FOUND";
    journal_.record(registry_);
    return "OK REMOVE " + tokens[1];
}

string Operations::rollback(const vector<string> &tokens) {
    if (tokens.size() != 2) return "ERR ARG";
    ParsedInt parsed = lex::parse_int(tokens[1], 1, 1000);
    if (!parsed.ok) return parsed.error == Status::Range ? "ERR RANGE" : "ERR SYNTAX";
    int restored = journal_.rollback(parsed.value, registry_);
    if (restored < 0) return "ERR HISTORY";
    return "OK ROLLBACK " + to_string(parsed.value) + " " + to_string(restored);
}
