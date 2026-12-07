#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
namespace {
const size_t JOURNAL_LIMIT = 512;
}

void jrn_record(Context &context) {
    context.history.push_back(reg_snapshot(context));
    if (context.history.size() > JOURNAL_LIMIT) {
        context.history.erase(context.history.begin());
    }
}

Outcome jrn_rollback(Context &context, i64 count) {
    if (count < 1 || count > static_cast<i64>(context.history.size())) {
        return Outcome{false, "HISTORY", ""};
    }
    for (i64 index = 0; index < count; ++index) {
        vector<Loop> snapshot = std::move(context.history.back());
        context.history.pop_back();
        reg_restore(context, snapshot);
    }
    return Outcome{true, "",
                   "OK ROLLBACK n=" + to_string(count) +
                       " depth=" + to_string(context.history.size())};
}
}  // namespace engine
