#include "common.hpp"

using namespace std;
using namespace engine;

static bool known_update_key(const string &key) {
    return key == "color" || key == "opacity" ||
           key == "position" || key == "direction";
}

string engine::ops_alert(const Entity &entity) {
    if (entity.opacity == 0) return "TRANSPARENT";
    if (entity.opacity == 10000) return "OPAQUE";
    if (entity.position == 0) return "LEADING";
    if (entity.position == 10000) return "TRAILING";
    return "NORMAL";
}

Changes engine::ops_parse_changes(const vector<string> &tokens) {
    if (tokens.empty()) {
        throw Failure("NO_CHANGES");
    }
    Changes changes;
    for (const string &token : tokens) {
        pair<string, string> pair = lex_pair(token);
        const string &key = pair.first;
        const string &value = pair.second;
        if (!known_update_key(key)) {
            throw Failure("BAD_KEY");
        }
        if (changes.find(key) != changes.end()) {
            throw Failure("DUP_KEY");
        }
        if (key == "direction") {
            lex_direction(value);
            changes[key] = value;
        } else if (key == "opacity" || key == "position") {
            lex_int(value, 0, 10000);
            changes[key] = value;
        } else {
            changes[key] = value;
        }
    }
    return changes;
}

OperationEngine::OperationEngine(Registry &store) : registry(store), journal() {}

string OperationEngine::create(const vector<string> &tokens) {
    if (tokens.size() != 5) {
        throw Failure("BAD_ARITY");
    }
    i64 opacity = lex_int(tokens[2], 0, 10000);
    i64 position = lex_int(tokens[3], 0, 10000);
    Entity entity = dom_build(tokens[0], tokens[1], opacity, position, tokens[4]);
    registry.add(entity);
    journal.record("create", entity, nullptr);
    return "CREATED id=" + entity.ident + " strength=" +
           to_string(dom_strength(entity)) + " alert=" + ops_alert(entity);
}

string OperationEngine::update(const vector<string> &tokens) {
    if (tokens.size() < 2) {
        throw Failure("BAD_ARITY");
    }
    Entity current = registry.get(tokens[0]);
    vector<string> pairs(tokens.begin() + 1, tokens.end());
    Entity updated = dom_with_changes(current, ops_parse_changes(pairs));
    if (dom_same(current, updated)) {
        throw Failure("NOCHANGE");
    }
    registry.replace(updated);
    journal.record("update", updated, &current);
    return "UPDATED id=" + updated.ident + " strength=" +
           to_string(dom_strength(updated)) + " alert=" + ops_alert(updated);
}

string OperationEngine::remove(const vector<string> &tokens) {
    if (tokens.size() != 1) {
        throw Failure("BAD_ARITY");
    }
    Entity entity = registry.get(tokens[0]);
    registry.remove(entity.ident);
    journal.record("remove", entity, &entity);
    return "REMOVED id=" + entity.ident + " remaining=" +
           to_string(registry.size());
}

string OperationEngine::rollback(const vector<string> &tokens) {
    if (tokens.size() != 1) {
        throw Failure("BAD_ARITY");
    }
    i64 amount = lex_int(tokens[0], 0, 1000000);
    i64 applied = journal.rollback(registry, amount);
    return "ROLLBACK applied=" + to_string(applied) + " remaining=" +
           to_string(journal.remaining());
}
