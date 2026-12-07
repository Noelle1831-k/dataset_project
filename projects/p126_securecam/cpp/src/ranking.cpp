#include "app.hpp"

const int SEV_WEIGHT = 100;
const int TIER_WEIGHT = 40;
const int ALERT_WEIGHT = 25;
const int OFFLINE_PENALTY = 60;

int risk_score(const Camera &cam) {
    int score = cam.sev_sum * SEV_WEIGHT;
    score += (6 - cam.tier) * TIER_WEIGHT;
    score += cam.alerts * ALERT_WEIGHT;
    if (cam.active == 0) {
        score += OFFLINE_PENALTY;
    }
    return score;
}

static bool rank_less(const Camera &a, const Camera &b) {
    int score_a = risk_score(a);
    int score_b = risk_score(b);
    if (score_a != score_b) {
        return score_a > score_b;
    }
    if (a.sev_sum != b.sev_sum) {
        return a.sev_sum > b.sev_sum;
    }
    if (a.tier != b.tier) {
        return a.tier < b.tier;
    }
    return a.cid < b.cid;
}

std::vector<std::string> do_rank(State &state, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2 && tokens.size() != 3) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    Bounded parsed = parse_bounded(tokens[1], 0, 1000);
    if (!parsed.ok) {
        out.push_back(parsed.code);
        return out;
    }
    std::string zone = "";
    bool use_zone = false;
    if (tokens.size() == 3) {
        if (!is_valid_id(tokens[2])) {
            out.push_back("ERR BAD_ID");
            return out;
        }
        zone = tokens[2];
        use_zone = true;
    }
    std::vector<Camera> pool;
    for (std::map<std::string, Camera>::iterator it = state.cams.begin();
         it != state.cams.end(); ++it) {
        if (use_zone && it->second.zone != zone) {
            continue;
        }
        pool.push_back(it->second);
    }
    std::sort(pool.begin(), pool.end(), rank_less);
    int pos = 0;
    while (pos < static_cast<int>(pool.size()) && pos < parsed.value) {
        out.push_back("RANK " + std::to_string(pos + 1) + " " + pool[pos].cid
                      + " " + std::to_string(risk_score(pool[pos])));
        pos += 1;
    }
    if (out.empty()) {
        out.push_back("NONE");
    }
    return out;
}
