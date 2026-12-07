#include "app.hpp"

struct RankRow {
    ll score;
    std::string sid;
};

static ll score_of(Store &store, const Scene &scene,
                   const std::string &primary) {
    if (primary == "degree") {
        return store.degree(scene.sid);
    }
    if (primary == "duration") {
        return scene.duration;
    }
    if (primary == "layers") {
        return scene.layers;
    }
    return scene.complexity;
}

static bool rank_less(const RankRow &left, const RankRow &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.sid < right.sid;
}

std::string rank_scenes(Store &store,
                        const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    std::string domain;
    if (args[0] != "*") {
        if (!normalize_domain(args[0], domain)) {
            return "ERR BAD_DOMAIN";
        }
    }
    ll limit = 0;
    std::string err;
    if (!int_in_range(args[1], 1, 256, limit, err)) {
        return "ERR " + err;
    }
    const std::string &primary = args[2];
    if (primary != "complexity" && primary != "duration" &&
        primary != "layers" && primary != "degree") {
        return "ERR BAD_FIELD";
    }
    std::vector<RankRow> rows;
    std::vector<std::string> ids = store.ids();
    for (size_t index = 0; index < ids.size(); index += 1) {
        const Scene *scene = store.find(ids[index]);
        if (scene == NULL) {
            continue;
        }
        if (!domain.empty() && scene->domain != domain) {
            continue;
        }
        RankRow row;
        row.score = score_of(store, *scene, primary);
        row.sid = scene->sid;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), rank_less);
    size_t take = static_cast<size_t>(limit);
    if (take > rows.size()) {
        take = rows.size();
    }
    if (take == 0) {
        return "OK RANK 0";
    }
    std::string joined;
    for (size_t index = 0; index < take; index += 1) {
        if (index > 0) {
            joined += " ";
        }
        joined += rows[index].sid + ":" + std::to_string(rows[index].score);
    }
    return "OK RANK " + std::to_string(take) + " " + joined;
}
