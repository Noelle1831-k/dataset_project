#include "common.hpp"

namespace engine {
namespace {

bool matches(const Runner &runner, const Args &args) {
    if (args.has_class && runner.archetype != args.archetype) {
        return false;
    }
    if (args.has_status && runner.status != args.status) {
        return false;
    }
    if (args.has_min_dist && runner.distance < args.min_dist) {
        return false;
    }
    if (args.has_min_score && runner.score < args.min_score) {
        return false;
    }
    return true;
}

int compare_ids(const std::string &left, const std::string &right) {
    if (left == right) {
        return 0;
    }
    return left < right ? -1 : 1;
}

bool filter_before(const Runner *left, const Runner *right) {
    if (left->distance != right->distance) {
        return left->distance > right->distance;
    }
    if (left->score != right->score) {
        return left->score > right->score;
    }
    return compare_ids(left->rid, right->rid) < 0;
}

bool rank_before(const Runner *left, const Runner *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->distance != right->distance) {
        return left->distance > right->distance;
    }
    if (left->kills != right->kills) {
        return left->kills > right->kills;
    }
    return compare_ids(left->rid, right->rid) < 0;
}

}  // namespace

std::vector<const Runner *> filter_runners(const std::vector<Runner> &runners,
                                           const Args &args) {
    std::vector<const Runner *> hits;
    for (const Runner &runner : runners) {
        if (matches(runner, args)) {
            hits.push_back(&runner);
        }
    }
    std::sort(hits.begin(), hits.end(), filter_before);
    if (args.has_top) {
        size_t limit = static_cast<size_t>(args.top);
        if (hits.size() > limit) {
            hits.resize(limit);
        }
    }
    return hits;
}

std::vector<const Runner *> leaderboard(const std::vector<Runner> &runners, i64 top) {
    std::vector<const Runner *> ordered;
    ordered.reserve(runners.size());
    for (const Runner &runner : runners) {
        ordered.push_back(&runner);
    }
    std::sort(ordered.begin(), ordered.end(), rank_before);
    size_t limit = static_cast<size_t>(top);
    if (ordered.size() > limit) {
        ordered.resize(limit);
    }
    return ordered;
}

}  // namespace engine
