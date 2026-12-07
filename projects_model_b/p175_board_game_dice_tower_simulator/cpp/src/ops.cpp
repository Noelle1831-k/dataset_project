#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::initialize_session(Registry &registry, Journal &journal, i64 &sequence,
                                          const map<string, i64> &values) {
    Config config;
    if (!build_config(values, config)) {
        return {"ERR RANGE"};
    }
    registry.reset(config);
    journal.clear();
    sequence = 0;
    string line = "OK INIT seed=" + to_string(config.seed) +
                  " players=" + to_string(config.players) +
                  " dice=" + to_string(config.dice) +
                  " sides=" + to_string(config.sides);
    return {line};
}

vector<string> engine::perform_roll(Registry &registry, Journal &journal, i64 &sequence) {
    if (!registry.is_ready()) {
        return {"ERR STATE"};
    }
    const Config &config = registry.config;
    i64 before = registry.seed;
    vector<int> values;
    i64 after = 0;
    roll_values(before, config.dice, config.sides, values, after);
    ++sequence;
    int player = player_id(sequence, config.players);
    Roll record = make_roll(sequence, player, config.players, values, after);
    record.seed_before = before;
    registry.add_roll(record);
    journal.record(record);
    string dice;
    for (size_t index = 0; index < values.size(); ++index) {
        if (index > 0) {
            dice += ",";
        }
        dice += to_string(values[index]);
    }
    string line = "OK ROLL seq=" + to_string(record.seq) +
                  " player=" + to_string(record.player) +
                  " round=" + to_string(record.round) +
                  " dice=" + dice +
                  " total=" + to_string(record.total);
    return {line};
}

vector<string> engine::perform_undo(Registry &registry, Journal &journal, i64 &sequence) {
    Roll checkpoint;
    if (!journal.undo(checkpoint)) {
        return {"ERR EMPTY"};
    }
    Roll actual = registry.undo_roll();
    --sequence;
    return {"OK UNDO seq=" + to_string(actual.seq) +
            " restored_seed=" + to_string(registry.seed)};
}

vector<string> engine::render_state(const Registry &registry) {
    if (!registry.is_ready()) {
        return {"ERR STATE"};
    }
    const Config &config = registry.config;
    string line = "OK STATE seed=" + to_string(registry.seed) +
                  " players=" + to_string(config.players) +
                  " dice=" + to_string(config.dice) +
                  " sides=" + to_string(config.sides) +
                  " rolls=" + to_string(registry.count()) +
                  " player=" + to_string(registry.next_player()) +
                  " round=" + to_string(registry.next_round()) +
                  " scores=" + registry.score_text();
    return {line};
}
