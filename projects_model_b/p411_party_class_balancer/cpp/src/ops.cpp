#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine::ops {

Lines register_class(Registry &registry, JournalLog &journal, const Lines &tokens) {
    if (!lex::token_count(tokens, 6)) {
        return {"ERR SYNTAX"};
    }
    const string &id = tokens[1];
    const string &role = tokens[2];
    if (!lex::valid_id(id) || !dom::is_role(role)) {
        return {"ERR BAD_ARG"};
    }
    i64 power = 0;
    i64 synergy = 0;
    i64 cost = 0;
    if (!lex::decode_int(tokens[3], 0, MAX_POWER, power)
            || !lex::decode_int(tokens[4], 0, MAX_SYNERGY, synergy)
            || !lex::decode_int(tokens[5], MIN_COST, MAX_COST, cost)) {
        return {"ERR BAD_ARG"};
    }
    if (registry.find(id) != nullptr) {
        return {"ERR DUP_ID"};
    }
    journal.record(registry, "register " + id);
    registry.add(dom::build_entry(id, role, power, synergy, cost));
    return {"OK REGISTER " + id};
}

Lines update_class(Registry &registry, JournalLog &journal, const Lines &tokens) {
    if (!lex::token_count(tokens, 4)) {
        return {"ERR SYNTAX"};
    }
    const string &id = tokens[1];
    string field = lex::lower_word(tokens[2]);
    const string &raw = tokens[3];
    if (!lex::valid_id(id)) {
        return {"ERR BAD_ARG"};
    }
    if (field != "role" && field != "power" && field != "synergy" && field != "cost") {
        return {"ERR SYNTAX"};
    }
    const CharacterClass *found = registry.find(id);
    if (found == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    CharacterClass updated = *found;
    string rendered_value = raw;
    if (field == "role") {
        if (!dom::is_role(raw)) {
            return {"ERR BAD_ARG"};
        }
        updated.role = raw;
    } else {
        i64 value = 0;
        i64 high = field == "power" ? MAX_POWER : (field == "synergy" ? MAX_SYNERGY : MAX_COST);
        i64 low = field == "cost" ? MIN_COST : 0;
        if (!lex::decode_int(raw, low, high, value)) {
            return {"ERR BAD_ARG"};
        }
        rendered_value = to_string(value);
        if (field == "power") {
            updated.power = value;
        } else if (field == "synergy") {
            updated.synergy = value;
        } else {
            updated.cost = value;
        }
    }
    journal.record(registry, "update " + id);
    registry.replace(updated);
    return {"OK UPDATE " + id + " " + field + " " + rendered_value};
}

Lines remove_class(Registry &registry, JournalLog &journal, const Lines &tokens) {
    if (!lex::token_count(tokens, 2)) {
        return {"ERR SYNTAX"};
    }
    const string &id = tokens[1];
    if (!lex::valid_id(id)) {
        return {"ERR BAD_ARG"};
    }
    if (registry.find(id) == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    journal.record(registry, "remove " + id);
    registry.erase(id);
    return {"OK REMOVE " + id};
}

Lines rollback(Registry &registry, JournalLog &journal, const Lines &tokens) {
    if (!lex::token_count(tokens, 2)) {
        return {"ERR SYNTAX"};
    }
    i64 amount = 0;
    if (!lex::decode_int(tokens[1], 1, 1000000, amount)) {
        return {"ERR BAD_ARG"};
    }
    if (journal.depth() == 0) {
        return {"ERR EMPTY_JOURNAL"};
    }
    size_t applied = journal.rollback(registry, static_cast<size_t>(amount));
    return {"OK ROLLBACK " + to_string(applied)};
}

} // namespace engine::ops
