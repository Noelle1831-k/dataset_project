#include "common.hpp"
using namespace std;
namespace engine {
void Journal::start(i64 budget, i64 seats) {
    budget_ = budget;
    seats_ = seats;
    active_ = true;
    events_.clear();
}

void Journal::record(const Tokens &tokens) {
    events_.push_back(tokens);
}

i64 Journal::rollback(i64 count) {
    if (!active_) throw Error("NO_INIT");
    if (count < 1 || count > static_cast<i64>(events_.size())) throw Error("RANGE");
    events_.erase(events_.end() - static_cast<size_t>(count), events_.end());
    return static_cast<i64>(events_.size());
}

pair<i64, i64> Journal::baseline() const {
    if (!active_) throw Error("NO_INIT");
    return {budget_, seats_};
}
} // namespace engine
