#include "common.hpp"

using namespace std;
using namespace engine;

static const set<string> kUpdateKeys = {
    "field", "difficulty", "depth", "title"
};

Concept OperationEngine::register_concept(const vector<string> &tokens) {
    if (tokens.size() != 6) throw ProtocolError("ARGS");
    Concept concept = make_concept(tokens[1], tokens[2], tokens[3], tokens[4],
                                   tokens[5], registry_.allocate_seq());
    registry_.add(concept);
    journal_.record("register", concept.concept_id, nullptr);
    return concept;
}

Concept OperationEngine::update(const vector<string> &tokens) {
    if (tokens.size() < 3) throw ProtocolError("ARGS");
    string concept_id = normalize_id(tokens[1]);
    Concept current;
    if (!registry_.get(concept_id, current)) throw ProtocolError("NOT_FOUND");
    vector<string> tail(tokens.begin() + 2, tokens.end());
    Pairs pairs = parse_pairs(tail, kUpdateKeys);
    if (pairs.empty()) throw ProtocolError("ARGS");
    Concept updated = with_updates(current, pairs);
    registry_.put(updated);
    journal_.record("update", concept_id, &current);
    return updated;
}

Concept OperationEngine::remove(const vector<string> &tokens) {
    if (tokens.size() != 2) throw ProtocolError("ARGS");
    string concept_id = normalize_id(tokens[1]);
    Concept removed;
    if (!registry_.remove(concept_id, removed)) throw ProtocolError("NOT_FOUND");
    journal_.record("remove", concept_id, &removed);
    return removed;
}

i64 OperationEngine::rollback(const vector<string> &tokens) {
    if (tokens.size() != 2) throw ProtocolError("ARGS");
    i64 count = 0;
    if (!parse_int(tokens[1], count) || count <= 0 || count > 100000) {
        throw ProtocolError("BAD_ARG");
    }
    if (journal_.is_empty()) throw ProtocolError("EMPTY");
    if (static_cast<size_t>(count) > journal_.size()) throw ProtocolError("RANGE");
    i64 reverted = 0;
    while (reverted < count) {
        JournalEntry entry;
        if (!journal_.pop_last(entry)) break;
        if (entry.has_before) {
            registry_.put(entry.before);
        } else {
            Concept discarded;
            registry_.remove(entry.concept_id, discarded);
        }
        reverted += 1;
    }
    return reverted;
}
