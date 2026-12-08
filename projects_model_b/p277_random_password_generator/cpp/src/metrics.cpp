#include "common.hpp"

using namespace std;
using namespace engine;

int engine::meanLength(const vector<Recipe>& recipes) {
    if (recipes.empty()) {
        return 0;
    }
    int total = 0;
    for (const Recipe& recipe : recipes) {
        total += recipe.length;
    }
    return total / static_cast<int>(recipes.size());
}

int engine::medianLength(const vector<Recipe>& recipes) {
    if (recipes.empty()) {
        return 0;
    }
    vector<int> lengths;
    for (const Recipe& recipe : recipes) {
        lengths.push_back(recipe.length);
    }
    sort(lengths.begin(), lengths.end());
    size_t middle = lengths.size() / 2;
    if (lengths.size() % 2 == 1) {
        return lengths[middle];
    }
    return (lengths[middle - 1] + lengths[middle]) / 2;
}

int engine::maxScore(const vector<Recipe>& recipes) {
    int best = 0;
    for (const Recipe& recipe : recipes) {
        if (recipe.score > best) {
            best = recipe.score;
        }
    }
    return best;
}

int engine::outlierCount(const vector<Recipe>& recipes) {
    int total = 0;
    for (const Recipe& recipe : recipes) {
        if (recipe.generated && recipe.score == 0) {
            total += 1;
        }
    }
    return total;
}

vector<string> engine::renderFilter(const vector<Recipe>& recipes) {
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(recipes.size()) +
                    " avg_len=" + to_string(meanLength(recipes)) +
                    " median_len=" + to_string(medianLength(recipes)) +
                    " max_score=" + to_string(maxScore(recipes)));
    for (const Recipe& recipe : recipes) {
        lines.push_back("REC id=" + recipe.rid +
                        " len=" + to_string(recipe.length) +
                        " classes=" + to_string(classCount(recipe)) +
                        " generated=" + string(recipe.generated ? "1" : "0") +
                        " score=" + to_string(recipe.score));
    }
    return lines;
}

vector<string> engine::renderRank(const vector<Recipe>& ordered, int total) {
    vector<string> lines;
    lines.push_back("RANK count=" + to_string(ordered.size()) +
                    " total=" + to_string(total));
    int position = 1;
    for (const Recipe& recipe : ordered) {
        lines.push_back("TOP rank=" + to_string(position) +
                        " id=" + recipe.rid +
                        " score=" + to_string(recipe.score) +
                        " len=" + to_string(recipe.length));
        position += 1;
    }
    return lines;
}
