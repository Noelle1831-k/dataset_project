#include "app.hpp"

namespace app {

Record::Record(long long key, long long day, long long move, long long rest,
               long long food, long long tension)
    : id(key), date(day), steps(move), sleep(rest),
      calories(food), stress(tension) {
}

int Record::score() const {
    long long stepPoints = std::min(steps, 10000LL) * 30LL / 10000LL;
    long long sleepPoints = 0;
    if (sleep <= 480LL) {
        sleepPoints = sleep * 30LL / 480LL;
    } else {
        sleepPoints = 30LL - (sleep - 480LL) * 30LL / 480LL;
        if (sleepPoints < 0LL) {
            sleepPoints = 0LL;
        }
    }
    long long caloriePoints = 0;
    if (calories <= 2000LL) {
        caloriePoints = calories * 20LL / 2000LL;
    } else {
        caloriePoints = 20LL - (calories - 2000LL) * 20LL / 2000LL;
        if (caloriePoints < 0LL) {
            caloriePoints = 0LL;
        }
    }
    long long stressPoints = (10LL - stress) * 20LL / 9LL;
    return static_cast<int>(stepPoints + sleepPoints +
                            caloriePoints + stressPoints);
}

Record *State::get(long long id) {
    auto found = records.find(id);
    if (found == records.end()) {
        return nullptr;
    }
    return &found->second;
}

bool State::contains(long long id) const {
    return records.find(id) != records.end();
}

void State::put(const Record &record) {
    records[record.id] = record;
}

bool State::remove(long long id) {
    return records.erase(id) > 0;
}

std::size_t State::count() const {
    return records.size();
}

std::vector<Record> State::allRecords() const {
    std::vector<Record> result;
    result.reserve(records.size());
    for (const auto &entry : records) {
        result.push_back(entry.second);
    }
    return result;
}

}
