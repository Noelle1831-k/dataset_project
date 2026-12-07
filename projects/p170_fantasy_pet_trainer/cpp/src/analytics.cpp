#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

int medianValue(const vector<int> &values) {
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    int count = static_cast<int>(ordered.size());
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

string summarize(const vector<const Pet *> &pets) {
    if (pets.empty()) {
        return "STATS 0 0 0 0 0 -";
    }
    vector<int> scores;
    int total = 0;
    for (size_t i = 0; i < pets.size(); i += 1) {
        int score = overallScore(*pets[i]);
        scores.push_back(score);
        total += score;
    }
    int count = static_cast<int>(scores.size());
    int average = total / count;
    int median = medianValue(scores);
    int maximum = *max_element(scores.begin(), scores.end());
    string topId = rankPets(pets)[0]->petId;
    return "STATS " + to_string(count) + " " + to_string(total) + " " +
        to_string(average) + " " + to_string(median) + " " +
        to_string(maximum) + " " + topId;
}

vector<string> runStats(Game &game, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    string species;
    if (!parseSpecies(args[0], true, species)) {
        lines.push_back("ERR SPECIES");
        return lines;
    }
    vector<const Pet *> chosen = selectPets(game.view(), species, 0, false);
    lines.push_back(summarize(chosen));
    return lines;
}
