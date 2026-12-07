#include "common.hpp"

using namespace std;
using namespace engine;

i64 Journal::current_step() const {
    return entries.empty() ? 0 : entries.back().step;
}

void Journal::record(i64 step, const Registry &registry) {
    entries.push_back(Revision{step, registry});
}

bool Journal::restore(i64 step, Registry &out) {
    if (step == 0) {
        entries.clear();
        out = Registry();
        return true;
    }
    for (size_t index = 0; index < entries.size(); ++index) {
        if (entries[index].step == step) {
            out = entries[index].state;
            entries.erase(entries.begin() + static_cast<long>(index) + 1, entries.end());
            return true;
        }
    }
    return false;
}

bool Journal::replay(i64 step, Registry &out) {
    return restore(step, out);
}
