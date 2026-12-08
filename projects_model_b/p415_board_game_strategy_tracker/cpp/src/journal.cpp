#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine::jrn {
static vector<Snapshot> &stackRef(unordered_map<string, vector<Snapshot>> &stacks,
                                  const string &ident) {
  return stacks[ident];
}

void reset(unordered_map<string, vector<Snapshot>> &stacks,
           const string &ident, const Snapshot &snap) {
  stackRef(stacks, ident) = vector<Snapshot>{snap};
}

void record(unordered_map<string, vector<Snapshot>> &stacks,
            const string &ident, const Snapshot &snap) {
  stackRef(stacks, ident).push_back(snap);
}

Snapshot undo(unordered_map<string, vector<Snapshot>> &stacks,
              const string &ident, i64 count) {
  auto &stack = stackRef(stacks, ident);
  for (i64 i = 0; i < count; ++i) stack.pop_back();
  return stack.back();
}
}
