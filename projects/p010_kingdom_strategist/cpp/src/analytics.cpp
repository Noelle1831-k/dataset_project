#include "app.hpp"

#include <algorithm>

using namespace std;

array<int, 4> player_army(const App &app) {
    const Kingdom &player = app.kingdoms[0];
    return {player.army[0], player.army[1], player.army[2], player.army[3]};
}

vector<int> score_board(const App &app) {
    vector<int> values;
    for (int index = 0; index < app.count; index += 1) {
        values.push_back(score(app.kingdoms[index]));
    }
    sort(values.begin(), values.end());
    return values;
}

StatsSummary summary(const App &app) {
    vector<int> values = score_board(app);
    int total = 0;
    for (int value : values) {
        total += value;
    }
    StatsSummary result;
    result.mean = total / static_cast<int>(values.size());
    result.median = (values[2] + values[3]) / 2;
    result.high = values.back();
    result.low = values.front();
    return result;
}

vector<string> stats_lines(const App &app) {
    array<int, 4> army = player_army(app);
    int total = 0;
    for (int value : army) {
        total += value;
    }
    StatsSummary figures = summary(app);
    string first = "STATS ARMY " + to_string(army[0]) + " " + to_string(army[1]) + " " +
                   to_string(army[2]) + " " + to_string(army[3]) + " " +
                   to_string(total);
    string second = "STATS SCORE " + to_string(figures.mean) + " " +
                    to_string(figures.median) + " " + to_string(figures.high) + " " +
                    to_string(figures.low);
    return {first, second};
}
