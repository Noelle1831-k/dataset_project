#include "common.hpp"

namespace engine {

using namespace std;

OperationEngine::OperationEngine(Registry &registry, Journal &log)
    : repository(&registry), journal(&log) {}

string OperationEngine::registerPlayer(const map<string, string> &fields) {
    allowOnly(fields, {"name", "theme", "difficulty"});
    const string name = validateName(requireField(fields, "name"));
    const string theme = validateTheme(requireField(fields, "theme"));
    const string difficulty =
        validateDifficulty(requireField(fields, "difficulty"));
    if (repository->find(name) != nullptr) {
        throw ProtocolError("DUPLICATE");
    }
    journal->record(*repository, "REGISTER");
    repository->add(makePlayer(name, theme, difficulty));
    return "OK REGISTER name=" + name + " theme=" + theme +
           " difficulty=" + difficulty;
}

string OperationEngine::update(const map<string, string> &fields) {
    allowOnly(fields, {"name", "theme", "difficulty"});
    const string name = validateName(requireField(fields, "name"));
    if (fields.count("theme") == 0 && fields.count("difficulty") == 0) {
        throw ProtocolError("ARG");
    }
    const string theme = fields.count("theme") > 0
        ? validateTheme(fields.at("theme")) : "";
    const string difficulty = fields.count("difficulty") > 0
        ? validateDifficulty(fields.at("difficulty")) : "";
    Player *player = repository->find(name);
    if (player == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    journal->record(*repository, "UPDATE");
    if (!theme.empty()) {
        player->theme = theme;
    }
    if (!difficulty.empty()) {
        player->difficulty = difficulty;
    }
    return "OK UPDATE name=" + name + " theme=" + player->theme +
           " difficulty=" + player->difficulty;
}

string OperationEngine::remove(const map<string, string> &fields) {
    allowOnly(fields, {"name"});
    const string name = validateName(requireField(fields, "name"));
    if (repository->find(name) == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    journal->record(*repository, "REMOVE");
    repository->remove(name);
    return "OK REMOVE name=" + name;
}

string OperationEngine::play(const map<string, string> &fields) {
    allowOnly(fields, {"player", "moves", "matches", "time_ms"});
    const string name = validateName(requireField(fields, "player"));
    const i64 moves = parseUint(requireField(fields, "moves"));
    const i64 matches = parseUint(requireField(fields, "matches"));
    const i64 timeMs = parseUint(requireField(fields, "time_ms"));
    Player *player = repository->find(name);
    if (player == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    validateGame(*player, moves, matches, timeMs);
    const i64 score = scoreGame(moves, matches, timeMs, player->difficulty);
    journal->record(*repository, "PLAY");
    player->games += 1;
    player->totalMoves += moves;
    player->totalMatches += matches;
    player->totalTimeMs += timeMs;
    if (matches == targetPairs(player->difficulty)) {
        player->completedGames += 1;
    }
    player->lastScore = score;
    const i64 newBest = score > player->bestScore ? 1 : 0;
    if (newBest == 1) {
        player->bestScore = score;
    }
    return "OK PLAY name=" + name + " score=" + to_string(score) +
           " best=" + to_string(player->bestScore) +
           " new_best=" + to_string(newBest);
}

} // namespace engine
