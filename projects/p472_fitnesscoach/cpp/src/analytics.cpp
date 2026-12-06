#include "app.hpp"

struct MuscleRow {
    std::string muscle;
    int minutes = 0;
    int calories = 0;
};

static std::vector<MuscleRow> aggregate(User &user) {
    std::vector<MuscleRow> rows;
    for (std::size_t i = 0; i < user.sessions.size(); ++i) {
        Session &session = user.sessions[i];
        bool found = false;
        for (std::size_t j = 0; j < rows.size(); ++j) {
            if (rows[j].muscle == session.muscle) {
                rows[j].minutes += session.minutes;
                rows[j].calories += session.calories;
                found = true;
                break;
            }
        }
        if (!found) {
            MuscleRow row;
            row.muscle = session.muscle;
            row.minutes = session.minutes;
            row.calories = session.calories;
            rows.push_back(row);
        }
    }
    return rows;
}

static bool breakdownBefore(const MuscleRow &left, const MuscleRow &right) {
    if (left.calories != right.calories) {
        return left.calories > right.calories;
    }
    return left.muscle < right.muscle;
}

static std::string topMuscle(const std::vector<MuscleRow> &rows) {
    std::string best = "-";
    int bestCal = -1;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (rows[i].calories > bestCal) {
            best = rows[i].muscle;
            bestCal = rows[i].calories;
        } else if (rows[i].calories == bestCal && rows[i].muscle < best) {
            best = rows[i].muscle;
        }
    }
    return best;
}

std::vector<std::string> cmdStat(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR ARG"};
    }
    User *user = findUser(state, args[1]);
    if (user == nullptr) {
        return {"ERR NOUSER"};
    }
    std::vector<MuscleRow> rows = aggregate(*user);
    int sessions = static_cast<int>(user->sessions.size());
    int average = 0;
    if (sessions > 0) {
        average = user->totalCal / sessions;
    }
    std::vector<std::string> lines;
    lines.push_back("STAT " + user->uid + " " + std::to_string(sessions) + " " +
                    std::to_string(user->totalMin) + " " + std::to_string(user->totalCal) + " " +
                    std::to_string(average) + " " + topMuscle(rows) + " " +
                    std::to_string(rows.size()));
    std::sort(rows.begin(), rows.end(), breakdownBefore);
    for (std::size_t i = 0; i < rows.size(); ++i) {
        lines.push_back("MUSCLE " + rows[i].muscle + " " + std::to_string(rows[i].minutes) +
                        " " + std::to_string(rows[i].calories));
    }
    return lines;
}
