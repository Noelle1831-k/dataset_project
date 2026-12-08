#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
constexpr i64 kMaxBps = 10000;
}

bool Task::is_complete() const {
    return spent >= estimate;
}

string Task::status() const {
    if (spent <= 0) return "OPEN";
    if (is_complete()) return "DONE";
    return "ACTIVE";
}

i64 Task::progress_bps() const {
    if (estimate <= 0) return 0;
    i64 result = spent * kMaxBps / estimate;
    return result > kMaxBps ? kMaxBps : result;
}

i64 Task::remaining() const {
    return spent >= estimate ? 0 : estimate - spent;
}
