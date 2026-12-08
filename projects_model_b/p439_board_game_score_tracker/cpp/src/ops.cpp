#include "common.hpp"

using namespace std;

namespace engine {

vector<string> OperationEngine::register_player(const vector<string>& tokens) {
    expect_arity(tokens, 4, 4);
    i64 pid = decode_id(tokens[1]);
    string name = decode_name(tokens[2]);
    string game = decode_game(tokens[3]);
    if (registry.get(pid) != nullptr) {
        throw LexError{"DUP", "id", to_string(pid)};
    }
    registry.add(make_player(pid, name, game));
    journal.record_register(pid);
    return {"OK REGISTER id=" + to_string(pid) + " name=" + name + " game=" + game +
            " score=0 plays=0"};
}

vector<string> OperationEngine::update(const vector<string>& tokens) {
    expect_arity(tokens, 3, 3);
    i64 pid = decode_id(tokens[1]);
    i64 delta = decode_delta(tokens[2]);
    Player* player = registry.get(pid);
    if (player == nullptr) {
        throw LexError{"NOTFOUND", "id", to_string(pid)};
    }
    journal.record_update(pid, player->score, player->plays);
    i64 clamped = 0;
    i64 alert = 0;
    apply_delta(*player, delta, clamped, alert);
    registry.updates += 1;
    return {"OK UPDATE id=" + to_string(pid) + " score=" + to_string(player->score) +
            " delta=" + to_string(delta) + " plays=" + to_string(player->plays) +
            " clamped=" + to_string(clamped) + " alert=" + to_string(alert)};
}

vector<string> OperationEngine::remove_player(const vector<string>& tokens) {
    expect_arity(tokens, 2, 2);
    i64 pid = decode_id(tokens[1]);
    Player* player = registry.get(pid);
    if (player == nullptr) {
        throw LexError{"NOTFOUND", "id", to_string(pid)};
    }
    string game = player->game;
    i64 score = player->score;
    journal.record_remove(*player);
    registry.remove(pid, nullptr);
    return {"OK REMOVE id=" + to_string(pid) + " game=" + game + " score=" +
            to_string(score) + " removed=1"};
}

vector<string> OperationEngine::rollback(const vector<string>& tokens) {
    expect_arity(tokens, 2, 2);
    i64 count = decode_limit(tokens[1], 1, 100, "count");
    i64 reverted = journal.revert(count, registry);
    return {"OK ROLLBACK requested=" + to_string(count) + " reverted=" +
            to_string(reverted) + " players=" + to_string(registry.total())};
}

}  // namespace engine
