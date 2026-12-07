#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
Loop *reg_find(Context &context, const string &id) {
    for (Loop &loop : context.loops) {
        if (loop.id == id) {
            return &loop;
        }
    }
    return nullptr;
}

const Loop *reg_find(const Context &context, const string &id) {
    for (const Loop &loop : context.loops) {
        if (loop.id == id) {
            return &loop;
        }
    }
    return nullptr;
}

bool reg_add(Context &context, const Loop &loop) {
    if (reg_find(context, loop.id) != nullptr) {
        return false;
    }
    context.loops.push_back(loop);
    return true;
}

vector<const Loop *> reg_all(const Context &context) {
    vector<const Loop *> result;
    result.reserve(context.loops.size());
    for (const Loop &loop : context.loops) {
        result.push_back(&loop);
    }
    sort(result.begin(), result.end(),
         [](const Loop *left, const Loop *right) { return left->id < right->id; });
    return result;
}

vector<Loop> reg_snapshot(const Context &context) {
    return context.loops;
}

void reg_restore(Context &context, const vector<Loop> &snapshot) {
    context.loops = snapshot;
}
}  // namespace engine
