#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
namespace {
int compare_ids(const Loop *left, const Loop *right) {
    if (left->id < right->id) {
        return -1;
    }
    if (left->id > right->id) {
        return 1;
    }
    return 0;
}

bool before(const Loop *left, const Loop *right, const string &mode) {
    if (mode == "tempo") {
        if (left->tempo != right->tempo) {
            return left->tempo < right->tempo;
        }
        return compare_ids(left, right) < 0;
    }
    if (mode == "density") {
        if (dom_density(*left) != dom_density(*right)) {
            return dom_density(*left) > dom_density(*right);
        }
        if (dom_energy(*left) != dom_energy(*right)) {
            return dom_energy(*left) > dom_energy(*right);
        }
        return compare_ids(left, right) < 0;
    }
    if (mode == "energy") {
        if (dom_energy(*left) != dom_energy(*right)) {
            return dom_energy(*left) > dom_energy(*right);
        }
        if (dom_density(*left) != dom_density(*right)) {
            return dom_density(*left) > dom_density(*right);
        }
        return compare_ids(left, right) < 0;
    }
    if (mode == "hits") {
        if (dom_hits(*left) != dom_hits(*right)) {
            return dom_hits(*left) > dom_hits(*right);
        }
        return compare_ids(left, right) < 0;
    }
    return compare_ids(left, right) < 0;
}
}  // namespace

vector<const Loop *> srch_select(const Context &context,
                                 const string &instrument, i64 tempo_min,
                                 i64 tempo_max, const string &mode, i64 top) {
    vector<const Loop *> matches;
    for (const Loop *loop : reg_all(context)) {
        if (instrument != "all" && loop->instrument != instrument) {
            continue;
        }
        if (loop->tempo < tempo_min || loop->tempo > tempo_max) {
            continue;
        }
        matches.push_back(loop);
    }
    sort(matches.begin(), matches.end(),
         [&mode](const Loop *left, const Loop *right) {
             return before(left, right, mode);
         });
    if (top >= 0 && static_cast<size_t>(top) < matches.size()) {
        matches.resize(static_cast<size_t>(top));
    }
    return matches;
}
}  // namespace engine
