#include "app.hpp"

const char *verdict_for(int score) {
    if (score >= 2500) {
        return "ELITE";
    }
    if (score >= 1600) {
        return "STRONG";
    }
    if (score >= 800) {
        return "BALANCED";
    }
    if (score >= 300) {
        return "WEAK";
    }
    return "FRAGILE";
}

void analytics_eval(Store &store) {
    int count = static_cast<int>(store.party.size());
    if (count == 0) {
        std::printf("EVAL score=0 coverage=0/5 balance=0 verdict=EMPTY\n");
        return;
    }
    int seen[5] = {0, 0, 0, 0, 0};
    int total = 0;
    int sum_atk = 0;
    int sum_dfn = 0;
    int sum_util = 0;
    for (int index = 0; index < count; index += 1) {
        ClassItem *item = store_find(store, store.party[static_cast<std::size_t>(index)]);
        if (item == nullptr) {
            continue;
        }
        total += class_score(*item);
        sum_atk += item->atk;
        sum_dfn += item->dfn;
        sum_util += item->util;
        if (item->role == "tank") {
            seen[0] = 1;
        } else if (item->role == "healer") {
            seen[1] = 1;
        } else if (item->role == "dps") {
            seen[2] = 1;
        } else if (item->role == "support") {
            seen[3] = 1;
        } else if (item->role == "control") {
            seen[4] = 1;
        }
    }
    int coverage = 0;
    for (int index = 0; index < 5; index += 1) {
        coverage += seen[index];
    }
    int penalty = 0;
    if (!seen[0]) {
        penalty += 40;
    }
    if (!seen[1]) {
        penalty += 40;
    }
    int mean_atk = sum_atk / count;
    int mean_dfn = sum_dfn / count;
    int mean_util = sum_util / count;
    int max_mean = std::max(mean_atk, std::max(mean_dfn, mean_util));
    int min_mean = std::min(mean_atk, std::min(mean_dfn, mean_util));
    int spread = max_mean - min_mean;
    int balance = 1000 - spread * 5;
    if (balance < 0) {
        balance = 0;
    }
    int score = total + coverage * 50 + balance / 10 - penalty;
    if (score < 0) {
        score = 0;
    }
    std::printf("EVAL score=%d coverage=%d/5 balance=%d verdict=%s\n",
                score, coverage, balance, verdict_for(score));
}

void analytics_stats(Store &store) {
    int count = static_cast<int>(store.classes.size());
    int party_size = static_cast<int>(store.party.size());
    if (count == 0) {
        std::printf("STATS classes=0 party=%d cap=%d mean_atk=0 mean_def=0 mean_util=0 median_score=0 top_role=NONE\n",
                    party_size, store.cap);
        return;
    }
    int sum_atk = 0;
    int sum_dfn = 0;
    int sum_util = 0;
    std::vector<int> scores;
    scores.reserve(static_cast<std::size_t>(count));
    for (int index = 0; index < count; index += 1) {
        ClassItem &item = store.classes[static_cast<std::size_t>(index)];
        sum_atk += item.atk;
        sum_dfn += item.dfn;
        sum_util += item.util;
        scores.push_back(class_score(item));
    }
    std::sort(scores.begin(), scores.end());
    int median = scores[static_cast<std::size_t>((count - 1) / 2)];
    std::vector<ClassItem *> all;
    for (int index = 0; index < count; index += 1) {
        all.push_back(&store.classes[static_cast<std::size_t>(index)]);
    }
    const char *ordered[5] = {"control", "dps", "healer", "support", "tank"};
    std::string best_role = "NONE";
    int best_mean = -1;
    for (int index = 0; index < 5; index += 1) {
        std::string role = ordered[index];
        std::vector<ClassItem *> role_items = select_by_role(all, role);
        if (role_items.empty()) {
            continue;
        }
        int role_total = 0;
        for (ClassItem *item : role_items) {
            role_total += class_score(*item);
        }
        int mean = role_total / static_cast<int>(role_items.size());
        if (mean > best_mean) {
            best_mean = mean;
            best_role = role;
        }
    }
    std::printf("STATS classes=%d party=%d cap=%d mean_atk=%d mean_def=%d mean_util=%d median_score=%d top_role=%s\n",
                count, party_size, store.cap, sum_atk / count, sum_dfn / count,
                sum_util / count, median, best_role.c_str());
}
