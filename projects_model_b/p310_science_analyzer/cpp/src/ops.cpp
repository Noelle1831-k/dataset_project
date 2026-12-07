#include "common.hpp"

namespace engine {

using namespace std;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::register_sample(const map<string, string> &pairs) {
    lex_ensure_keys(pairs, {"id", "group", "value"}, {"weight"});
    string id = lex_parse_identifier(pairs.at("id"), 32);
    string group = lex_parse_identifier(pairs.at("group"), 24);
    i64 value = lex_parse_int(pairs.at("value"), VALUE_MIN, VALUE_MAX);
    i64 weight = pairs.count("weight") != 0
                     ? lex_parse_int(pairs.at("weight"), WEIGHT_MIN, WEIGHT_MAX)
                     : 1;
    if (registry_.contains(id)) fail(Status::Duplicate);
    Sample sample = dom_make_sample(id, group, value, weight);
    if (!registry_.add(sample)) fail(Status::Duplicate);
    journal_.record_register(sample);
    return "OK REGISTERED id=" + id + " score=" + to_string(sample.score());
}

string OperationEngine::update_sample(const map<string, string> &pairs) {
    lex_ensure_keys(pairs, {"id"}, {"value", "weight"});
    if (pairs.count("value") == 0 && pairs.count("weight") == 0) fail(Status::BadArg);
    string id = lex_parse_identifier(pairs.at("id"), 32);
    optional<Sample> current = registry_.get(id);
    if (!current.has_value()) fail(Status::NotFound);
    i64 value = current->value;
    i64 weight = current->weight;
    if (pairs.count("value") != 0) value = lex_parse_int(pairs.at("value"), VALUE_MIN, VALUE_MAX);
    if (pairs.count("weight") != 0) weight = lex_parse_int(pairs.at("weight"), WEIGHT_MIN, WEIGHT_MAX);
    Sample replacement = dom_changed_sample(*current, value, weight);
    if (!registry_.replace(replacement)) fail(Status::NotFound);
    journal_.record_update(*current, replacement);
    return "OK UPDATED id=" + id + " value=" + to_string(replacement.value) +
           " weight=" + to_string(replacement.weight) +
           " score=" + to_string(replacement.score());
}

string OperationEngine::remove_sample(const map<string, string> &pairs) {
    lex_ensure_keys(pairs, {"id"});
    string id = lex_parse_identifier(pairs.at("id"), 32);
    optional<Sample> current = registry_.get(id);
    if (!current.has_value()) fail(Status::NotFound);
    if (!registry_.remove(id)) fail(Status::NotFound);
    journal_.record_remove(*current);
    return "OK REMOVED id=" + id;
}

string OperationEngine::rollback(const map<string, string> &pairs) {
    lex_ensure_keys(pairs, {"n"});
    i64 count = lex_parse_int(pairs.at("n"), 1, 100000);
    size_t available = journal_.length();
    if (available == 0) fail(Status::Empty);
    if (static_cast<size_t>(count) > available) fail(Status::Rollback);
    size_t undone = journal_.replay_undo(static_cast<size_t>(count), registry_);
    return "OK ROLLBACK undone=" + to_string(undone) + " count=" + to_string(registry_.size());
}

}  // namespace engine
