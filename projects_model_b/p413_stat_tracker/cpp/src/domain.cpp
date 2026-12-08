#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const char* const SPORTS[] = {"soccer", "basketball", "hockey"};
const char* const ROLES[] = {"forward", "guard", "goalie", "midfielder",
                             "center", "winger"};

template <size_t N>
bool contains(const char* const (&values)[N], const string& raw) {
    for (size_t index = 0; index < N; ++index) {
        if (raw == values[index]) {
            return true;
        }
    }
    return false;
}

}  // namespace

bool domainValidSport(const string& value) {
    return contains(SPORTS, value);
}

bool domainValidRole(const string& value) {
    return contains(ROLES, value);
}

i64 domainScore(const Player& player) {
    return player.goals * 5 + player.assists * 3 + player.saves * 2;
}

Player domainMakePlayer(const string& pid, const string& name,
                        const string& sport, const string& role) {
    Player player;
    player.pid = pid;
    player.name = name;
    player.sport = sport;
    player.role = role;
    return player;
}

i64 domainMetric(const Player& player, const string& metric) {
    if (metric == "score") {
        return domainScore(player);
    }
    if (metric == "goals") {
        return player.goals;
    }
    if (metric == "assists") {
        return player.assists;
    }
    if (metric == "saves") {
        return player.saves;
    }
    return 0;
}

}  // namespace engine
