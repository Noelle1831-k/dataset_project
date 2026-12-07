#include "common.hpp"

namespace engine {
using namespace std;

string resolveSport(const string &token) {
    string word = token;
    for (char &ch : word) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    if (word == "*") {
        return word;
    }
    if (!isSport(word)) {
        throw EngineError("SPORT");
    }
    return word;
}

i64 scoreOf(const Athlete &athlete) {
    return techniqueScore(athlete);
}

bool passes(const Athlete &athlete, const string &sport, i64 minScore) {
    if (sport != "*" && athlete.sport != sport) {
        return false;
    }
    return scoreOf(athlete) >= minScore;
}

bool athleteLess(const Athlete *left, const Athlete *right) {
    i64 leftScore = scoreOf(*left);
    i64 rightScore = scoreOf(*right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    return left->aid < right->aid;
}

vector<Athlete *> filterAthletes(Registry &repo, const string &sport, i64 minScore) {
    vector<Athlete *> matches;
    for (Athlete *athlete : repo.allAthletes()) {
        if (passes(*athlete, sport, minScore)) {
            matches.push_back(athlete);
        }
    }
    std::sort(matches.begin(), matches.end(), athleteLess);
    return matches;
}

vector<Athlete *> leaderboard(Registry &repo, i64 limit) {
    vector<Athlete *> ranked;
    for (Athlete *athlete : repo.allAthletes()) {
        if (!athlete->samples.empty()) {
            ranked.push_back(athlete);
        }
    }
    std::sort(ranked.begin(), ranked.end(), athleteLess);
    if (static_cast<i64>(ranked.size()) > limit) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

vector<string> renderFilter(Registry &repo, const string &sport, i64 minScore) {
    vector<Athlete *> matches = filterAthletes(repo, sport, minScore);
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(matches.size()));
    for (Athlete *athlete : matches) {
        lines.push_back(renderRow(athlete->aid, evaluateMetrics(*athlete)));
    }
    return lines;
}

vector<string> renderLeaderboard(Registry &repo, i64 limit) {
    vector<Athlete *> ranked = leaderboard(repo, limit);
    vector<string> lines;
    lines.push_back("OK LEADERBOARD k=" + to_string(limit) + " count=" + to_string(ranked.size()));
    i64 position = 1;
    for (Athlete *athlete : ranked) {
        lines.push_back(renderRank(position, athlete->aid, scoreOf(*athlete)));
        position += 1;
    }
    return lines;
}

}  // namespace engine
