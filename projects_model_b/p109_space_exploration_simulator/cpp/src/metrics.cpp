#include "common.hpp"
using namespace std;
using namespace engine;

int met::mean_value(const vector<int> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (int value : values) total += value;
    return static_cast<int>(total / static_cast<i64>(values.size()));
}

int met::median_value(const vector<int> &values) {
    if (values.empty()) return 0;
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    i64 sum = static_cast<i64>(ordered[middle - 1]) + ordered[middle];
    return static_cast<int>(sum / 2);
}

int met::nearest_rank(const vector<int> &values, int percent) {
    if (values.empty()) return 0;
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t rank = static_cast<size_t>((percent * static_cast<int>(ordered.size()) + 99) / 100);
    size_t index = rank == 0 ? 0 : rank - 1;
    if (index >= ordered.size()) index = ordered.size() - 1;
    return ordered[index];
}

pair<string, int> met::outlier(const Registry &registry) {
    vector<const Planet *> planets = registry.sorted_planets();
    if (planets.empty()) return {"none", 0};
    vector<int> scores;
    for (const Planet *planet : planets) {
        scores.push_back(static_cast<int>(dom::score_of(*planet)));
    }
    int average = mean_value(scores);
    string chosen = "none";
    int chosen_deviation = -1;
    for (const Planet *planet : planets) {
        int score = static_cast<int>(dom::score_of(*planet));
        int deviation = score >= average ? score - average : average - score;
        if (deviation > chosen_deviation
            || (deviation == chosen_deviation && planet->pid < chosen)) {
            chosen = planet->pid;
            chosen_deviation = deviation;
        }
    }
    return {chosen, chosen_deviation < 0 ? 0 : chosen_deviation};
}

vector<string> met::report_lines(const Registry &registry) {
    vector<const Planet *> planets = registry.sorted_planets();
    vector<int> resources;
    vector<int> scores;
    for (const Planet *planet : planets) {
        resources.push_back(planet->resource);
        scores.push_back(static_cast<int>(dom::score_of(*planet)));
    }
    auto span = srch::metric_span(registry, Field::Score);
    map<string, int> counts = registry.status_counts();
    string first = "REPORT planets=" + to_string(planets.size())
        + " resource_mean=" + to_string(mean_value(resources))
        + " resource_median=" + to_string(median_value(resources))
        + " score_p90=" + to_string(nearest_rank(scores, 90))
        + " score_min=" + to_string(span.first)
        + " score_max=" + to_string(span.second)
        + " hazard=" + to_string(counts["HAZARD"]);
    string second = "STATUS thriving=" + to_string(counts["THRIVING"])
        + " stable=" + to_string(counts["STABLE"])
        + " fragile=" + to_string(counts["FRAGILE"])
        + " hazard=" + to_string(counts["HAZARD"]);
    auto choice = outlier(registry);
    string third = "OUTLIER id=" + choice.first + " deviation=" + to_string(choice.second);
    return {first, second, third};
}
