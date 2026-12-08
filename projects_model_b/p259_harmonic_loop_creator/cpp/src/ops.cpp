#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::create(const string &loop_id, int tempo, int key) {
    if (registry_.exists(loop_id)) {
        throw EngineError(Status::Exists, "ERR EXISTS");
    }
    registry_.insert(create_loop(loop_id, tempo, key));
    ostringstream out;
    out << "OK CREATED " << loop_id << " tempo=" << tempo << " key=" << key;
    return out.str();
}

string OperationEngine::set_chord(const string &loop_id, int slot, int degree,
                                  const string &quality, int beats) {
    Loop *loop = registry_.get_mutable(loop_id);
    if (loop == nullptr) {
        throw EngineError(Status::NotFound, "ERR NOT_FOUND");
    }
    journal_.record(*loop);
    loop->chords[slot] = create_chord(degree, quality, beats);
    ostringstream out;
    out << "OK SET " << loop_id << " slot=" << slot
        << " chords=" << loop->chords.size();
    return out.str();
}

string OperationEngine::remove_chord(const string &loop_id, int slot) {
    Loop *loop = registry_.get_mutable(loop_id);
    if (loop == nullptr) {
        throw EngineError(Status::NotFound, "ERR NOT_FOUND");
    }
    if (loop->chords.find(slot) == loop->chords.end()) {
        throw EngineError(Status::NotFound, "ERR NOT_FOUND");
    }
    journal_.record(*loop);
    loop->chords.erase(slot);
    ostringstream out;
    out << "OK REMOVED " << loop_id << " slot=" << slot
        << " chords=" << loop->chords.size();
    return out.str();
}

string OperationEngine::rollback(const string &loop_id, int steps) {
    if (registry_.get(loop_id) == nullptr) {
        throw EngineError(Status::NotFound, "ERR NOT_FOUND");
    }
    Loop snapshot = journal_.rollback(loop_id, steps);
    registry_.replace(snapshot);
    ostringstream out;
    out << "OK ROLLBACK " << loop_id << " steps=" << steps
        << " chords=" << snapshot.chords.size();
    return out.str();
}

int OperationEngine::remaining_history(const string &loop_id) const {
    return journal_.depth(loop_id);
}
