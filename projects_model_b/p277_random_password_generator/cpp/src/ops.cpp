#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const vector<string> CREATE_KEYS = {
    "id", "len", "upper", "lower", "digits", "symbols", "ambiguous", "seed"
};
const vector<string> UPDATE_KEYS = CREATE_KEYS;

}  // namespace

OperationEngine::OperationEngine(Registry& registry, JournalLog& log)
    : registry_(registry), log_(log) {}

int OperationEngine::commit(const string& kind, const Recipe& recipe,
                            const Recipe* before) {
    registry_.put(recipe);
    int revision = registry_.revision() + 1;
    log_.record(kind, recipe.rid, before, registry_.revision());
    registry_.setRevision(revision);
    return revision;
}

vector<string> OperationEngine::create(const map<string, string>& values) {
    rejectUnknown(values, CREATE_KEYS);
    Recipe recipe = buildRecipe(values);
    if (registry_.exists(recipe.rid)) {
        fail(Status::Duplicate, "id already exists");
    }
    int revision = commit("create", recipe, nullptr);
    return {"OK CREATE id=" + recipe.rid + " rev=" + to_string(revision)};
}

vector<string> OperationEngine::update(const map<string, string>& values) {
    rejectUnknown(values, UPDATE_KEYS);
    string rid = parseId(values, "id", true);
    Recipe* current = registry_.get(rid);
    if (current == nullptr) {
        fail(Status::NotFound, "unknown id");
    }
    int changed = 0;
    for (const string& key : UPDATE_KEYS) {
        if (key != "id" && values.count(key) > 0) {
            changed += 1;
        }
    }
    if (changed == 0) {
        fail(Status::BadArg, "update needs a policy field");
    }
    Recipe before = cloneRecipe(*current);
    int length = parseInteger(values, "len", 4, 128, false, current->length);
    int upper = parseBool(values, "upper", false, current->upper);
    int lower = parseBool(values, "lower", false, current->lower);
    int digits = parseBool(values, "digits", false, current->digits);
    int symbols = parseBool(values, "symbols", false, current->symbols);
    int ambiguous = parseBool(values, "ambiguous", false, current->ambiguous);
    int seed = parseInteger(values, "seed", 1, 2147483647, false,
                            static_cast<int>(current->seed));
    validatePolicy(length, upper, lower, digits, symbols);
    current->length = length;
    current->upper = upper;
    current->lower = lower;
    current->digits = digits;
    current->symbols = symbols;
    current->ambiguous = ambiguous;
    current->seed = seed;
    invalidate(*current);
    int revision = commit("update", *current, &before);
    return {"OK UPDATE id=" + rid + " rev=" + to_string(revision) +
            " version=" + to_string(current->version)};
}

vector<string> OperationEngine::remove(const map<string, string>& values) {
    rejectUnknown(values, {"id"});
    string rid = parseId(values, "id", true);
    Recipe* current = registry_.get(rid);
    if (current == nullptr) {
        fail(Status::NotFound, "unknown id");
    }
    Recipe before = cloneRecipe(*current);
    registry_.remove(rid);
    int revision = registry_.revision() + 1;
    log_.record("remove", rid, &before, registry_.revision());
    registry_.setRevision(revision);
    return {"OK REMOVE id=" + rid + " rev=" + to_string(revision)};
}

vector<string> OperationEngine::generate(const map<string, string>& values) {
    rejectUnknown(values, {"id"});
    string rid = parseId(values, "id", true);
    Recipe* recipe = registry_.get(rid);
    if (recipe == nullptr) {
        fail(Status::NotFound, "unknown id");
    }
    Recipe before = cloneRecipe(*recipe);
    recipe->password = materialize(*recipe);
    recipe->generated = true;
    recipe->entropy = recipe->length * max(1, ilog2(poolSize(*recipe)));
    recipe->score = signedScore(*recipe);
    recipe->version += 1;
    int revision = commit("generate", *recipe, &before);
    return {"PASSWORD id=" + rid + " value=" + recipe->password +
            " len=" + to_string(recipe->length) +
            " entropy=" + to_string(recipe->entropy) +
            " score=" + to_string(recipe->score) +
            " rev=" + to_string(revision) +
            " version=" + to_string(recipe->version)};
}

uint32_t engine::xorshift32(uint32_t input) {
    uint32_t state = input;
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

string engine::materialize(const Recipe& recipe) {
    vector<string> pools;
    for (const auto& pair : enabledPools(recipe)) {
        pools.push_back(cleanAlphabet(pair.second, recipe.ambiguous));
    }
    vector<char> chars;
    uint32_t state = static_cast<uint32_t>(recipe.seed);
    for (const string& pool : pools) {
        state = xorshift32(state);
        chars.push_back(pool[state % pool.size()]);
    }
    while (chars.size() < static_cast<size_t>(recipe.length)) {
        state = xorshift32(state);
        const string& pool = pools[state % pools.size()];
        chars.push_back(pool[state % pool.size()]);
    }
    for (size_t pos = chars.size() - 1; pos > 0; --pos) {
        state = xorshift32(state);
        size_t swap = state % (pos + 1);
        char saved = chars[pos];
        chars[pos] = chars[swap];
        chars[swap] = saved;
    }
    string result;
    for (char ch : chars) {
        result.push_back(ch);
    }
    return result;
}
