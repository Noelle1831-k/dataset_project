#include "app.hpp"

#include <algorithm>
#include <sstream>

long long meanOf(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

long long medianOf(const std::vector<Game>& rows) {
    if (rows.empty()) {
        return 0;
    }
    std::vector<long long> values;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        values.push_back(rows[i].goals);
    }
    std::sort(values.begin(), values.end());
    std::size_t n = values.size();
    std::size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

std::vector<Game> collectAll(App& app) {
    return app.store.all();
}

std::vector<Game> collectTeam(App& app, const std::string& team) {
    return app.store.byTeam(team);
}

std::string bestTeam(const std::vector<Game>& rows) {
    if (rows.empty()) {
        return "-";
    }
    std::map<std::string, long long> totals;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        totals[rows[i].team] += rows[i].points();
    }
    std::string chosen;
    long long value = -1;
    for (std::map<std::string, long long>::iterator it = totals.begin();
         it != totals.end(); ++it) {
        if (it->second > value) {
            value = it->second;
            chosen = it->first;
        }
    }
    if (chosen.empty()) {
        return "-";
    }
    return chosen;
}

std::string formatStats(const std::vector<Game>& rows, const std::string& label,
                        bool scoped) {
    long long count = 0;
    long long goals = 0;
    long long assists = 0;
    long long shots = 0;
    long long poss = 0;
    long long points = 0;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        count += 1;
        goals += rows[i].goals;
        assists += rows[i].assists;
        shots += rows[i].shots;
        poss += rows[i].possession;
        points += rows[i].points();
    }
    std::ostringstream out;
    out << "STATS scope=" << (scoped ? label : "*");
    out << " games=" << count;
    out << " goals=" << goals;
    out << " assists=" << assists;
    out << " shots=" << shots;
    out << " poss=" << meanOf(poss, count);
    out << " points=" << points;
    out << " median=" << medianOf(rows);
    out << " best=" << bestTeam(rows);
    return out.str();
}

std::string formatRank(int pos, const Game& game) {
    std::ostringstream out;
    out << "RANK " << pos << " " << game.gid << " " << game.team << " "
        << game.goals << " " << game.points();
    return out.str();
}

std::string formatGame(const Game& game) {
    std::ostringstream out;
    out << "GAME " << game.gid << " " << game.team << " " << game.goals
        << " " << game.assists << " " << game.shots << " "
        << game.possession << " " << game.points();
    return out.str();
}

long long improvement(const std::vector<Game>& rows) {
    if (rows.size() < 2) {
        return 0;
    }
    return rows[rows.size() - 1].goals - rows[rows.size() - 2].goals;
}
