#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &repository, Journal &journal)
    : repository_(repository), journal_(journal) {}

i64 OperationEngine::tick() const {
    return tick_;
}

Registry &OperationEngine::repository() {
    return repository_;
}

const Registry &OperationEngine::repository() const {
    return repository_;
}

vector<string> OperationEngine::addCard(const vector<string> &args) {
    Card card = buildCard(args);
    repository_.add(card);
    journal_.record("register", card.id);
    tick_ += 1;
    return {"OK REGISTER id=" + card.id + " tick=" + to_string(tick_)};
}

vector<string> OperationEngine::updateCard(const vector<string> &args) {
    if (args.size() != 3) {
        throw Failure{"SYNTAX"};
    }
    Card oldCard = repository_.requireCard(args[0]);
    Card changed = applyField(oldCard, args[1], args[2]);
    repository_.replace(changed);
    journal_.record("update", oldCard.id, oldCard);
    tick_ += 1;
    return {"OK UPDATE id=" + oldCard.id + " tick=" + to_string(tick_)};
}

vector<string> OperationEngine::removeCard(const vector<string> &args) {
    if (args.size() != 1) {
        throw Failure{"SYNTAX"};
    }
    Card removed = repository_.remove(args[0]);
    journal_.record("remove", removed.id, removed);
    tick_ += 1;
    return {"OK REMOVE id=" + removed.id + " tick=" + to_string(tick_)};
}

void OperationEngine::undo(const JournalEntry &entry) {
    if (entry.kind == "register") {
        repository_.remove(entry.cardId);
    } else if (entry.kind == "update" && entry.hasCard) {
        repository_.replace(entry.card);
    } else if (entry.kind == "remove" && entry.hasCard) {
        repository_.add(entry.card);
    } else {
        throw Failure{"STATE"};
    }
}

vector<string> OperationEngine::rollback(const vector<string> &args) {
    if (args.size() != 1) {
        throw Failure{"SYNTAX"};
    }
    i64 steps = decodeInt(args[0], 1, 100000);
    if (journal_.depth() == 0) {
        throw Failure{"EMPTY"};
    }
    if (static_cast<size_t>(steps) > journal_.depth()) {
        throw Failure{"STATE"};
    }
    for (const JournalEntry &entry : journal_.replay(static_cast<size_t>(steps))) {
        undo(entry);
    }
    tick_ = max<i64>(0, tick_ - steps);
    return {"OK ROLLBACK steps=" + to_string(steps) + " tick=" + to_string(tick_)};
}
