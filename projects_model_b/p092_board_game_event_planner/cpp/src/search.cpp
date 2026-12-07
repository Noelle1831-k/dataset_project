#include "common.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

vector<Game> SearchEngine::eligibleGames(const Repository &repository,
                                         const Event &event,
                                         i64 maxComplexity,
                                         i64 maxMinutes) const {
    const i64 players = static_cast<i64>(event.attendees.size());
    vector<Game> games;
    for (const auto &entry : repository.games()) {
        const Game &game = entry.second;
        bool planned = false;
        for (const Plan &plan : event.plans) {
            if (plan.gameId == game.id) {
                planned = true;
                break;
            }
        }
        if (planned || players < game.minPlayers || players > game.maxPlayers) {
            continue;
        }
        if (game.complexity > maxComplexity || game.minutes > maxMinutes ||
            game.minutes > event.duration) {
            continue;
        }
        games.push_back(game);
    }
    sort(games.begin(), games.end(), [](const Game &left, const Game &right) {
        if (left.complexity != right.complexity) {
            return left.complexity < right.complexity;
        }
        if (left.minutes != right.minutes) {
            return left.minutes < right.minutes;
        }
        return left.id < right.id;
    });
    return games;
}

vector<Plan> SearchEngine::topSessions(const Event &event, size_t limit) const {
    vector<Plan> plans = event.plans;
    sort(plans.begin(), plans.end(), [](const Plan &left, const Plan &right) {
        if (left.complexity != right.complexity) {
            return left.complexity > right.complexity;
        }
        if (left.minutes != right.minutes) {
            return left.minutes > right.minutes;
        }
        return left.gameId < right.gameId;
    });
    if (plans.size() > limit) {
        plans.resize(limit);
    }
    return plans;
}

vector<string> SearchEngine::renderRecommendations(
    const string &eventId, const vector<Game> &games) const {
    vector<string> lines;
    lines.push_back("REC " + eventId + " count=" + to_string(games.size()));
    for (const Game &game : games) {
        lines.push_back("GAME " + game.id + " players=" +
                        to_string(game.minPlayers) + "-" +
                        to_string(game.maxPlayers) + " minutes=" +
                        to_string(game.minutes) + " complexity=" +
                        to_string(game.complexity));
    }
    return lines;
}

vector<string> SearchEngine::renderTop(const string &eventId,
                                       const vector<Plan> &plans) const {
    vector<string> lines;
    lines.push_back("TOP " + eventId + " count=" + to_string(plans.size()));
    for (const Plan &plan : plans) {
        lines.push_back("SESSION " + to_string(plan.seq) + " game=" +
                        plan.gameId + " players=" + to_string(plan.players) +
                        " minutes=" + to_string(plan.minutes) +
                        " complexity=" + to_string(plan.complexity));
    }
    return lines;
}
