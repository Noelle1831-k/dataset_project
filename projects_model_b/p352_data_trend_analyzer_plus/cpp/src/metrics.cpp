#include "common.hpp"

#include <sstream>

using namespace std;
using namespace engine;

i64 engine::trunc_div(i64 total, i64 count) {
    if (count <= 0) {
        return 0;
    }
    if (total >= 0) {
        return total / count;
    }
    return -((-total) / count);
}

i64 engine::series_mean(const Series &series) {
    i64 total = 0;
    for (i64 value : series.values) {
        total += value;
    }
    return trunc_div(total, static_cast<i64>(series.values.size()));
}

i64 engine::series_median(const Series &series) {
    if (series.values.empty()) {
        return 0;
    }
    vector<i64> ordered = series.values;
    sort(ordered.begin(), ordered.end());
    const size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return trunc_div(ordered[middle - 1] + ordered[middle], 2);
}

i64 engine::series_latest(const Series &series) {
    return series.values.empty() ? 0 : series.values.back();
}

i64 engine::series_trend(const Series &series) {
    if (series.values.size() < 2) {
        return 0;
    }
    i64 delta = 0;
    for (size_t index = 1; index < series.values.size(); ++index) {
        delta += series.values[index] - series.values[index - 1];
    }
    return trunc_div(delta, static_cast<i64>(series.values.size() - 1));
}

string engine::format_row(const Series &series) {
    ostringstream out;
    out << "ROW id=" << series.id
        << " mean=" << series_mean(series)
        << " median=" << series_median(series)
        << " latest=" << series_latest(series)
        << " n=" << series.values.size()
        << " trend=" << series_trend(series);
    return out.str();
}

CommandResult engine::forecast_lines(const Registry &registry, const Args &args) {
    Status status = require_args(args, {"id", "horizon"}, {"id", "horizon"});
    if (status != Status::Ok) {
        return {status, {}};
    }
    const string &id = args.at("id");
    if (!valid_id(id)) {
        return {Status::BadId, {}};
    }
    const Series *series = registry.find(id);
    if (series == nullptr) {
        return {Status::NotFound, {}};
    }
    if (series->values.size() < 2) {
        return {Status::Empty, {}};
    }
    int horizon = 0;
    status = parse_horizon(args.at("horizon"), horizon);
    if (status != Status::Ok) {
        return {status, {}};
    }
    const i64 slope = series_trend(*series);
    const i64 base = series->values.back();
    ostringstream header;
    header << "FORECAST id=" << id << " slope=" << slope
           << " base=" << base << " horizon=" << horizon;
    vector<string> lines{header.str()};
    for (int step = 1; step <= horizon; ++step) {
        ostringstream row;
        row << "PREDICT step=" << step
            << " value=" << (base + slope * static_cast<i64>(step));
        lines.push_back(row.str());
    }
    return {Status::Ok, lines};
}
