#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const string UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const string LOWER = "abcdefghijklmnopqrstuvwxyz";
const string DIGITS = "0123456789";
const string SYMBOLS = "!@#$%^&*()-_=+[]{};:,.?/";
const string AMBIGUOUS = "O0oIl1|2Z5S8B";

}  // namespace

int engine::classCount(const Recipe& recipe) {
    return recipe.upper + recipe.lower + recipe.digits + recipe.symbols;
}

vector<pair<string, string>> engine::enabledPools(const Recipe& recipe) {
    vector<pair<string, string>> pools;
    if (recipe.upper) {
        pools.push_back({"upper", UPPER});
    }
    if (recipe.lower) {
        pools.push_back({"lower", LOWER});
    }
    if (recipe.digits) {
        pools.push_back({"digits", DIGITS});
    }
    if (recipe.symbols) {
        pools.push_back({"symbols", SYMBOLS});
    }
    return pools;
}

string engine::cleanAlphabet(const string& text, int ambiguous) {
    if (!ambiguous) {
        return text;
    }
    string cleaned;
    for (char ch : text) {
        if (AMBIGUOUS.find(ch) == string::npos) {
            cleaned.push_back(ch);
        }
    }
    return cleaned;
}

int engine::poolSize(const Recipe& recipe) {
    int total = 0;
    for (const auto& pair : enabledPools(recipe)) {
        total += static_cast<int>(cleanAlphabet(pair.second, recipe.ambiguous).size());
    }
    return total;
}

int engine::ilog2(int value) {
    int bits = 0;
    while (value > 1) {
        value /= 2;
        bits += 1;
    }
    return bits;
}

Recipe engine::cloneRecipe(const Recipe& recipe) {
    Recipe copy = recipe;
    return copy;
}

int engine::signedScore(const Recipe& recipe) {
    if (!recipe.generated) {
        return 0;
    }
    int entropy = recipe.length * max(1, ilog2(poolSize(recipe)));
    return entropy + 100 * classCount(recipe) +
           (recipe.symbols ? 25 : 0) + (recipe.digits ? 10 : 0);
}

void engine::invalidate(Recipe& recipe) {
    recipe.generated = false;
    recipe.password.clear();
    recipe.score = 0;
    recipe.entropy = 0;
    recipe.version += 1;
}

void engine::validatePolicy(int length, int upper, int lower, int digits,
                            int symbols) {
    int classes = upper + lower + digits + symbols;
    if (classes == 0) {
        fail(Status::BadArg, "at least one class must be enabled");
    }
    if (length < classes) {
        fail(Status::Range, "length cannot cover enabled classes");
    }
}

Recipe engine::buildRecipe(const map<string, string>& values) {
    Recipe recipe;
    recipe.rid = parseId(values, "id", true);
    recipe.length = parseInteger(values, "len", 4, 128, true);
    recipe.upper = parseBool(values, "upper", true);
    recipe.lower = parseBool(values, "lower", true);
    recipe.digits = parseBool(values, "digits", true);
    recipe.symbols = parseBool(values, "symbols", true);
    recipe.ambiguous = parseBool(values, "ambiguous", true);
    recipe.seed = parseInteger(values, "seed", 1, 2147483647, true);
    validatePolicy(recipe.length, recipe.upper, recipe.lower, recipe.digits,
                   recipe.symbols);
    return recipe;
}
