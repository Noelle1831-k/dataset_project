#include "common.hpp"

using namespace std;
using namespace engine;

string engine::op_register(Registry &registry, Journal &journal,
                           const string &player_id, const string &game_code,
                           i64 skill_bp, Strategy strategy) {
    if (registry.has(player_id)) {
        return "ERR DUP";
    }
    Player *player = registry.add(player_id, game_code, skill_bp, strategy);
    if (player == nullptr) {
        return "ERR DUP";
    }
    journal.record_register(player_id);
    return "OK REGISTER " + player_id + " " + game_code;
}

string engine::op_record(Registry &registry, Journal &journal,
                         const string &player_id, i64 score, i64 table_size) {
    Player *player = registry.find(player_id);
    if (player == nullptr) {
        return "ERR NOTFOUND";
    }
    i64 old_matches = player->matches;
    i64 old_total = player->total;
    i64 old_best = player->best;
    i64 old_last = player->last;
    if (!apply_score(*player, score, table_size)) {
        return "ERR RANGE";
    }
    registry.append_score(player->game_code, score);
    journal.record_score(player->player_id, player->game_code, score,
                         old_matches, old_total, old_best, old_last);
    i64 average = player->total / player->matches;
    return "OK RECORD " + player->player_id + " " + to_string(score) +
           " matches=" + to_string(player->matches) +
           " avg=" + to_string(average);
}

string engine::op_predict(Registry &registry, const string &player_id,
                          i64 table_size) {
    Player *player = registry.find(player_id);
    if (player == nullptr) {
        return "ERR NOTFOUND";
    }
    if (table_size < 2 || table_size > 8) {
        return "ERR RANGE";
    }
    return "PREDICT " + player_id + " " + player->game_code + " " +
           to_string(projection(*player, table_size));
}
