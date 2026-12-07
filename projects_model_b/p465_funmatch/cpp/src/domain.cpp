#include "common.hpp"

namespace engine {

using namespace std;

string validateName(const string &raw) {
    const string value = lowerCopy(trim(raw));
    if (value.empty() || value.size() > 24) {
        throw ProtocolError("NAME");
    }
    for (const char character : value) {
        const bool alpha = character >= 'a' && character <= 'z';
        const bool digit = character >= '0' && character <= '9';
        if (!alpha && !digit && character != '_' && character != '-') {
            throw ProtocolError("NAME");
        }
    }
    return value;
}

string validateTheme(const string &raw) {
    const string value = lowerCopy(raw);
    if (value != "animals" && value != "sports" && value != "emojis") {
        throw ProtocolError("THEME");
    }
    return value;
}

string validateDifficulty(const string &raw) {
    const string value = lowerCopy(raw);
    if (value != "easy" && value != "normal" && value != "hard") {
        throw ProtocolError("DIFFICULTY");
    }
    return value;
}

Player makePlayer(const string &name, const string &theme,
                  const string &difficulty) {
    Player player;
    player.name = name;
    player.theme = theme;
    player.difficulty = difficulty;
    return player;
}

i64 targetPairs(const string &difficulty) {
    if (difficulty == "easy") {
        return 6;
    }
    if (difficulty == "normal") {
        return 10;
    }
    return 15;
}

i64 difficultyMultiplier(const string &difficulty) {
    if (difficulty == "easy") {
        return 1;
    }
    if (difficulty == "normal") {
        return 2;
    }
    return 3;
}

i64 scoreGame(i64 moves, i64 matches, i64 timeMs,
              const string &difficulty) {
    const i64 target = targetPairs(difficulty);
    i64 base = matches * 100;
    if (matches == target) {
        base += 400;
    }
    const i64 idleMoves = moves > matches ? moves - matches : 0;
    const i64 penalty = idleMoves * 6 + (timeMs / 1000) * 2;
    const i64 score = (base - penalty) * difficultyMultiplier(difficulty);
    return score > 0 ? score : 0;
}

void validateGame(const Player &player, i64 moves, i64 matches, i64 timeMs) {
    if (moves < 1 || moves > 1000) {
        throw ProtocolError("MOVES");
    }
    if (matches < 0 || matches > targetPairs(player.difficulty)) {
        throw ProtocolError("MATCHES");
    }
    if (timeMs < 1 || timeMs > 3600000) {
        throw ProtocolError("TIME");
    }
}

} // namespace engine
