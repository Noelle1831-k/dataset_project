#include "app.hpp"

std::vector<std::string> cmdStats(TeamState& state, const std::vector<std::string>& tokens) {
    if (!arity(tokens, 1)) {
        return {"ERR ARG"};
    }
    const std::vector<Player>& players = state.players;
    int count = static_cast<int>(players.size());
    int skillTotal = 0;
    int fatigueTotal = 0;
    int skillMax = 0;
    for (std::size_t i = 0; i < players.size(); i += 1) {
        skillTotal += players[i].skill;
        fatigueTotal += players[i].fatigue;
        if (players[i].skill > skillMax) {
            skillMax = players[i].skill;
        }
    }
    int skillAvg = 0;
    int fatigueAvg = 0;
    if (count > 0) {
        skillAvg = skillTotal / count;
        fatigueAvg = fatigueTotal / count;
    }
    std::vector<std::string> lines;
    lines.push_back("STATS tick=" + std::to_string(state.tick) +
                    " budget=" + std::to_string(state.budget) +
                    " players=" + std::to_string(count) +
                    " points=" + std::to_string(state.points));
    lines.push_back("STATS skill total=" + std::to_string(skillTotal) +
                    " avg=" + std::to_string(skillAvg) +
                    " max=" + std::to_string(skillMax) +
                    " power=" + std::to_string(teamPower(state)) +
                    " fatigue_avg=" + std::to_string(fatigueAvg));
    lines.push_back("STATS roles gk=" + std::to_string(roleCount(state, "gk")) +
                    " def=" + std::to_string(roleCount(state, "def")) +
                    " mid=" + std::to_string(roleCount(state, "mid")) +
                    " fwd=" + std::to_string(roleCount(state, "fwd")));
    lines.push_back("END STATS");
    return lines;
}
