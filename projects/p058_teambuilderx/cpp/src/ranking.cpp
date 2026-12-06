#include "app.hpp"

std::vector<RankRow> ranking_rows(State &state, const std::string &sport,
                                  int limit) {
    std::vector<RankRow> candidates;
    for (std::size_t index = 0; index < state.teams.size(); ++index) {
        Team &team = state.teams[index];
        if (sport != "ALL" && team.sport != sport) {
            continue;
        }
        RankRow row;
        row.team = &team;
        row.points = team_points(team);
        row.power = team_power(state, team);
        candidates.push_back(row);
    }
    std::sort(candidates.begin(), candidates.end(),
              [](const RankRow &left, const RankRow &right) {
        if (left.points != right.points) {
            return left.points > right.points;
        }
        if (left.team->wins != right.team->wins) {
            return left.team->wins > right.team->wins;
        }
        if (left.power != right.power) {
            return left.power > right.power;
        }
        return left.team->id < right.team->id;
    });
    std::vector<RankRow> selected;
    int index = 0;
    while (index < static_cast<int>(candidates.size()) && index < limit) {
        RankRow row = candidates[static_cast<std::size_t>(index)];
        row.position = index + 1;
        selected.push_back(row);
        index += 1;
    }
    return selected;
}
