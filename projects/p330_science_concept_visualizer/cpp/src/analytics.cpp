#include "app.hpp"

static ll median_of(std::vector<ll> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

std::string stats_scenes(Store &store,
                         const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARGS";
    }
    std::string domain;
    if (args[0] != "*") {
        if (!normalize_domain(args[0], domain)) {
            return "ERR BAD_DOMAIN";
        }
    }
    std::vector<std::string> ids;
    std::vector<std::string> all = store.ids();
    for (size_t index = 0; index < all.size(); index += 1) {
        const Scene *scene = store.find(all[index]);
        if (scene == NULL) {
            continue;
        }
        if (domain.empty() || scene->domain == domain) {
            ids.push_back(all[index]);
        }
    }
    std::set<std::string> selected;
    std::vector<ll> durations;
    ll total_duration = 0;
    ll total_layers = 0;
    ll max_complexity = 0;
    for (size_t index = 0; index < ids.size(); index += 1) {
        const Scene *scene = store.find(ids[index]);
        if (scene == NULL) {
            continue;
        }
        selected.insert(ids[index]);
        durations.push_back(scene->duration);
        total_duration += scene->duration;
        total_layers += scene->layers;
        if (scene->complexity > max_complexity) {
            max_complexity = scene->complexity;
        }
    }
    ll count = static_cast<ll>(ids.size());
    ll average = count == 0 ? 0 : total_duration / count;
    ll median = median_of(durations);
    ll link_count = 0;
    std::vector<EdgeRow> rows = store.edge_rows();
    for (size_t index = 0; index < rows.size(); index += 1) {
        if (selected.count(rows[index].a) > 0 &&
            selected.count(rows[index].b) > 0) {
            link_count += 1;
        }
    }
    return "OK STATS " + std::to_string(count) + " " +
           std::to_string(total_duration) + " " + std::to_string(average) +
           " " + std::to_string(median) + " " +
           std::to_string(max_complexity) + " " +
           std::to_string(total_layers) + " " + std::to_string(link_count);
}
