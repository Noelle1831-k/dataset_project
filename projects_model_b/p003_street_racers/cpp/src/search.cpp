#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct StandingsPlan {
    string klass = "all";
    string order = "total";
    int limit = 5;
    int minimum = 0;
};

bool decodeStandings(const Args &args, StandingsPlan &plan) {
    const vector<string> allowed = {"class", "sort", "limit", "min"};
    if (rejectExtra(args, allowed)) {
        return false;
    }
    if (args.count("class") != 0) {
        const vector<string> classes = {"all", "stock", "muscle", "tuner"};
        const auto choice = decodeChoice(args.at("class"), classes);
        if (!choice) {
            return false;
        }
        plan.klass = *choice;
    }
    if (args.count("sort") != 0) {
        const vector<string> orders = {"total", "best", "runs", "id"};
        const auto choice = decodeChoice(args.at("sort"), orders);
        if (!choice) {
            return false;
        }
        plan.order = *choice;
    }
    int value = 0;
    if (args.count("limit") != 0) {
        if (!parseInteger(args.at("limit"), 1, 20, value)) {
            return false;
        }
        plan.limit = value;
    }
    if (args.count("min") != 0) {
        if (!parseInteger(args.at("min"), 0, 10000, value)) {
            return false;
        }
        plan.minimum = value;
    }
    return true;
}

bool compareRacers(const Racer *left, const Racer *right, const string &order) {
    if (order == "best") {
        if (left->best != right->best) return left->best > right->best;
        if (left->total != right->total) return left->total > right->total;
        if (left->runs != right->runs) return left->runs > right->runs;
        return left->rid < right->rid;
    }
    if (order == "runs") {
        if (left->runs != right->runs) return left->runs > right->runs;
        if (left->total != right->total) return left->total > right->total;
        if (left->best != right->best) return left->best > right->best;
        return left->rid < right->rid;
    }
    if (order == "id") {
        if (left->rid != right->rid) return left->rid < right->rid;
        return left->total > right->total;
    }
    if (left->total != right->total) return left->total > right->total;
    if (left->best != right->best) return left->best > right->best;
    if (left->runs != right->runs) return left->runs > right->runs;
    return left->rid < right->rid;
}
}  // namespace

vector<string> engine::standings(const Registry &registry, const Args &args) {
    StandingsPlan plan;
    if (!decodeStandings(args, plan)) {
        return {"ERR ARG"};
    }
    vector<const Racer *> pool;
    for (const Racer &racer : registry.all()) {
        if (plan.klass != "all" && racer.klass != plan.klass) continue;
        if (racer.total < plan.minimum) continue;
        pool.push_back(&racer);
    }
    if (pool.empty()) {
        return {"ERR EMPTY"};
    }
    sort(pool.begin(), pool.end(), [&plan](const Racer *a, const Racer *b) {
        return compareRacers(a, b, plan.order);
    });
    if (static_cast<int>(pool.size()) > plan.limit) {
        pool.resize(static_cast<size_t>(plan.limit));
    }
    ostringstream out;
    out << "OK STANDINGS count=" << pool.size();
    for (size_t i = 0; i < pool.size(); ++i) {
        const Racer *racer = pool[i];
        out << "\nRANK pos=" << (i + 1) << " id=" << racer->rid
            << " class=" << racer->klass << " total=" << racer->total
            << " best=" << racer->best << " runs=" << racer->runs;
    }
    return {out.str()};
}
