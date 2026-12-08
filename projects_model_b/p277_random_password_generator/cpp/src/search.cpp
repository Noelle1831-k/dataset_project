#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> FILTER_KEYS = {
    "id", "min_len", "max_len", "generated", "min_score",
    "has_symbols", "ambiguous"
};

}  // namespace

vector<Recipe> engine::filterRecipes(const Registry& registry,
                                     const map<string, string>& values) {
    rejectUnknown(values, FILTER_KEYS);
    string wantedId = parseId(values, "id", false);
    int minLength = parseInteger(values, "min_len", 0, 128, false, 0);
    int maxLength = parseInteger(values, "max_len", 0, 128, false, 128);
    int minScore = parseInteger(values, "min_score", 0, 1000000000, false, 0);
    int generated = parseBool(values, "generated", false, -1);
    int hasSymbols = parseBool(values, "has_symbols", false, -1);
    int ambiguous = parseBool(values, "ambiguous", false, -1);
    if (minLength > maxLength) {
        fail(Status::Range, "min_len exceeds max_len");
    }
    vector<Recipe> matches;
    for (const Recipe& recipe : registry.allRecipes()) {
        if (!wantedId.empty() && recipe.rid != wantedId) {
            continue;
        }
        if (recipe.length < minLength || recipe.length > maxLength) {
            continue;
        }
        if (generated >= 0 && (recipe.generated ? 1 : 0) != generated) {
            continue;
        }
        if (minScore > 0 && recipe.score < minScore) {
            continue;
        }
        if (hasSymbols >= 0 && recipe.symbols != hasSymbols) {
            continue;
        }
        if (ambiguous >= 0 && recipe.ambiguous != ambiguous) {
            continue;
        }
        matches.push_back(recipe);
    }
    return matches;
}

vector<Recipe> engine::rankRecipes(const Registry& registry, int limit) {
    vector<Recipe> recipes = registry.allRecipes();
    if (recipes.empty()) {
        fail(Status::Empty, "no recipes to rank");
    }
    sort(recipes.begin(), recipes.end(), [](const Recipe& left, const Recipe& right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.length != right.length) {
            return left.length > right.length;
        }
        return left.rid < right.rid;
    });
    if (static_cast<int>(recipes.size()) > limit) {
        recipes.resize(static_cast<size_t>(limit));
    }
    return recipes;
}

vector<string> engine::scanIds(const Registry& registry, const string& prefix) {
    vector<string> found;
    for (const Recipe& recipe : registry.allRecipes()) {
        if (recipe.rid.rfind(prefix, 0) == 0) {
            found.push_back(recipe.rid);
        }
    }
    return found;
}
