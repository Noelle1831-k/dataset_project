#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::reset(const Config &fresh) {
    config = fresh;
    ready = true;
    seed = fresh.seed;
    rolls.clear();
    scores.assign(static_cast<size_t>(fresh.players), 0);
}

bool Registry::is_ready() const {
    return ready;
}

void Registry::add_roll(const Roll &record) {
    rolls.push_back(record);
    seed = record.seed_after;
    scores[static_cast<size_t>(record.player - 1)] += record.total;
}

Roll Registry::undo_roll() {
    Roll record = rolls.back();
    rolls.pop_back();
    seed = record.seed_before;
    scores[static_cast<size_t>(record.player - 1)] -= record.total;
    return record;
}

size_t Registry::count() const {
    return rolls.size();
}

int Registry::next_player() const {
    return static_cast<int>(rolls.size() % static_cast<size_t>(config.players)) + 1;
}

i64 Registry::next_round() const {
    return static_cast<i64>(rolls.size() / static_cast<size_t>(config.players)) + 1;
}

string Registry::score_text() const {
    string text;
    for (size_t index = 0; index < scores.size(); ++index) {
        if (index > 0) {
            text += ",";
        }
        text += to_string(scores[index]);
    }
    return text;
}
