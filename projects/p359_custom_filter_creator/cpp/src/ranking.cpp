#include "app.hpp"

static bool metric_known(const std::string &metric) {
    return metric == "mean" || metric == "range" || metric == "checksum" ||
           metric == "median";
}

long long metric_value(const Image &image, const std::string &metric) {
    Metrics metrics = grid_metrics(image.grid);
    if (metric == "range") {
        return static_cast<long long>(metrics.max_value) - metrics.min_value;
    }
    if (metric == "checksum") {
        return metrics.checksum;
    }
    if (metric == "median") {
        return metrics.median;
    }
    return metrics.mean;
}

std::string handle_rank(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    const std::string &metric = tokens[1];
    if (!metric_known(metric)) {
        return "ERR ARG";
    }
    long long limit = 0;
    if (!parse_int(tokens[2], limit)) {
        return "ERR ARG";
    }
    if (!in_range(limit, 1, 1000)) {
        return "ERR DOMAIN";
    }
    std::vector<RankRow> rows;
    for (std::size_t index = 0; index < state.images.size(); index += 1) {
        RankRow row;
        row.id = state.images[index].id;
        row.value = metric_value(state.images[index], metric);
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &left,
                                           const RankRow &right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        return left.id < right.id;
    });
    long long shown = limit;
    if (shown > static_cast<long long>(rows.size())) {
        shown = static_cast<long long>(rows.size());
    }
    std::string output = "RANK " + metric + " " + std::to_string(shown);
    for (long long index = 0; index < shown; index += 1) {
        const RankRow &row = rows[static_cast<std::size_t>(index)];
        output += "\n" + std::to_string(index + 1) + " " + row.id + " " +
                  std::to_string(row.value);
    }
    return output;
}
