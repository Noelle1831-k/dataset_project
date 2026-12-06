#include "app.hpp"

static const int WEIGHTS[4][6] = {
    {30, 25, 25, 15, 20, 5},
    {12, 14, 10, 11, 9, 20},
    {20, 15, 5, 10, 5, 30},
    {15, 18, 12, 10, 8, 25},
};

int goalScore(const Record &rec, int goal) {
    int slot = categoryIndex(rec.cat);
    if (slot < 0) {
        return 0;
    }
    int weight = WEIGHTS[goal][slot];
    return weight * 10 + rec.mastery * 3 + rec.level * 7;
}

std::vector<std::pair<int, std::string>> orderedScores(Store &store, int goal) {
    std::vector<std::pair<int, std::string>> scored;
    std::vector<std::string> ids = sortedIds(store);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        const Record *rec = findRecord(store, ids[i]);
        if (rec == NULL) {
            continue;
        }
        scored.push_back(std::make_pair(goalScore(*rec, goal), rec->id));
    }
    std::sort(scored.begin(), scored.end(),
              [](const std::pair<int, std::string> &a,
                 const std::pair<int, std::string> &b) {
                  if (a.first != b.first) {
                      return a.first > b.first;
                  }
                  return a.second < b.second;
              });
    return scored;
}

Lines doRank(Store &store, const Lines &args) {
    Lines out;
    if (args.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int k = 0;
    if (!parseIntToken(args[0], k) || k < 0) {
        out.push_back("ERR ARG");
        return out;
    }
    int goal = goalIndex(args[1]);
    if (goal < 0) {
        out.push_back("ERR GOAL");
        return out;
    }
    std::vector<std::pair<int, std::string>> cands = orderedScores(store, goal);
    int limit = k;
    if (limit > static_cast<int>(cands.size())) {
        limit = static_cast<int>(cands.size());
    }
    out.push_back("CNT " + std::to_string(limit));
    int pos = 0;
    while (pos < limit) {
        out.push_back(std::to_string(pos + 1) + " " + cands[pos].second + " " +
                      std::to_string(cands[pos].first));
        pos += 1;
    }
    return out;
}

Lines doPlan(Store &store, const Lines &args) {
    Lines out;
    if (args.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int goal = goalIndex(args[0]);
    if (goal < 0) {
        out.push_back("ERR GOAL");
        return out;
    }
    int budget = 0;
    if (!parseIntToken(args[1], budget) || budget < 0) {
        out.push_back("ERR ARG");
        return out;
    }
    std::vector<std::pair<int, std::string>> cands = orderedScores(store, goal);
    Lines picked;
    int cost = 0;
    int score = 0;
    std::size_t index = 0;
    while (index < cands.size()) {
        if (cost >= budget) {
            break;
        }
        int current = cands[index].first;
        const Record *rec = findRecord(store, cands[index].second);
        index += 1;
        if (rec == NULL) {
            continue;
        }
        int step = recordCost(*rec);
        if (cost + step > budget) {
            continue;
        }
        cost += step;
        score += current;
        picked.push_back(rec->id);
    }
    out.push_back("PLAN " + std::to_string(picked.size()) + " " + std::to_string(cost) +
                  " " + std::to_string(score));
    for (std::size_t i = 0; i < picked.size(); i += 1) {
        out.push_back(picked[i]);
    }
    return out;
}
