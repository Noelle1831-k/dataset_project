#include "common.hpp"

namespace engine {

using namespace std;

void Journal::record(const Registry &repository, const string &operation) {
    entries.push_back(JournalEntry{operation, repository.copyState()});
}

size_t Journal::size() const {
    return entries.size();
}

i64 Journal::rollback(Registry &repository, i64 steps) {
    if (entries.empty()) {
        throw ProtocolError("EMPTY");
    }
    if (steps > static_cast<i64>(entries.size())) {
        throw ProtocolError("RANGE");
    }
    const size_t target = entries.size() - static_cast<size_t>(steps);
    repository.restore(entries[target].snapshot);
    entries.resize(target);
    return steps;
}

string Journal::handle(const map<string, string> &fields,
                       Registry &repository) {
    allowOnly(fields, {"steps"});
    const i64 steps = parseUint(requireField(fields, "steps"));
    if (steps < 1) {
        throw ProtocolError("ARG");
    }
    const i64 reverted = rollback(repository, steps);
    return "OK ROLLBACK steps=" + to_string(steps) +
           " reverted=" + to_string(reverted) +
           " players=" + to_string(repository.count());
}

} // namespace engine
