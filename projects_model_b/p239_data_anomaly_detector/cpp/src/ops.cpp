#include "common.hpp"
using namespace std;
using namespace engine;

static const i64 kIntMin = -1000000;
static const i64 kIntMax = 1000000;

vector<string> Engine::execute(const string &command, const Pairs &pairs) {
    try {
        if (command == "REGISTER") {
            require_keys(pairs, {"id", "name", "baseline", "threshold"});
            string ident = decode_id(pairs.values.at("id"));
            string name = decode_name(pairs.values.at("name"));
            i64 baseline = decode_int(pairs.values.at("baseline"), kIntMin, kIntMax);
            i64 threshold = decode_int(pairs.values.at("threshold"), 1, kIntMax);
            if (registry.has(ident)) return {"ERR DUPLICATE"};
            if (registry.size() >= 100) return {"ERR LIMIT"};
            snapshot("REGISTER");
            registry.add(make_entity(ident, name, baseline, threshold));
            return {"OK REGISTERED " + ident};
        }
        if (command == "ADD") {
            require_keys(pairs, {"id", "value"});
            string ident = decode_id(pairs.values.at("id"));
            i64 value = decode_int(pairs.values.at("value"), kIntMin, kIntMax);
            Entity *entity = registry.get(ident);
            if (entity == nullptr) return {"ERR NOT_FOUND"};
            if (entity->points.size() >= 64) return {"ERR LIMIT"};
            snapshot("ADD");
            entity->add_point(value);
            registry.mark_mutation();
            return {"OK APPENDED " + ident + " points=" + to_string(entity->points.size())};
        }
        if (command == "UPDATE") {
            allow_keys(pairs, {"id"}, {"name", "baseline", "threshold"});
            string ident = decode_id(pairs.values.at("id"));
            Entity *entity = registry.get(ident);
            if (entity == nullptr) return {"ERR NOT_FOUND"};
            if (pairs.values.size() == 1) return {"ERR BAD_ARG"};
            string name = pairs.values.count("name") ? decode_name(pairs.values.at("name")) : entity->name;
            i64 baseline = pairs.values.count("baseline") ? decode_int(pairs.values.at("baseline"), kIntMin, kIntMax) : entity->baseline;
            i64 threshold = pairs.values.count("threshold") ? decode_int(pairs.values.at("threshold"), 1, kIntMax) : entity->threshold;
            snapshot("UPDATE");
            entity->name = name;
            entity->baseline = baseline;
            entity->threshold = threshold;
            ++entity->revision;
            registry.mark_mutation();
            return {"OK UPDATED " + ident};
        }
        if (command == "REMOVE") {
            require_keys(pairs, {"id"});
            string ident = decode_id(pairs.values.at("id"));
            if (!registry.has(ident)) return {"ERR NOT_FOUND"};
            snapshot("REMOVE");
            registry.remove(ident);
            return {"OK REMOVED " + ident};
        }
        if (command == "ROLLBACK") {
            require_keys(pairs, {});
            string operation;
            Registry restored;
            if (!journal.rollback(operation, restored)) return {"ERR EMPTY"};
            registry = restored;
            return {"OK ROLLBACK " + operation + " depth=" + to_string(journal.depth())};
        }
        if (command == "ANALYZE") {
            require_keys(pairs, {"id"});
            string ident = decode_id(pairs.values.at("id"));
            Entity *entity = registry.get(ident);
            if (entity == nullptr) return {"ERR NOT_FOUND"};
            return {render_analysis(*entity)};
        }
        if (command == "LIST") return list_entities(registry, pairs);
    } catch (const LexError &error) {
        return {"ERR " + status_text(error.code)};
    }
    return {"ERR SYNTAX"};
}
