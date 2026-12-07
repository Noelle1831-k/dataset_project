#include "common.hpp"
using namespace std;
using namespace engine;

i64 MetricsCalculator::signed_divide(i64 total, i64 count) {
    if (count <= 0) throw ProtocolError(Status::BadArg);
    i64 magnitude = (total < 0 ? -total : total) / count;
    return total < 0 ? -magnitude : magnitude;
}

i64 MetricsCalculator::lower_median(const vector<i64>& values) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return signed_divide(ordered[middle - 1] + ordered[middle], 2);
}

vector<string> MetricsCalculator::report(const Registry& registry, const Tokens& tokens) {
    Params params = Lexer::collect(tokens);
    if (params.size() != 1 || params.count("id") == 0) throw ProtocolError(Status::BadArg);
    if (!Lexer::valid_name(params.at("id"))) throw ProtocolError(Status::BadArg);
    const Series& series = registry.get(params.at("id"));
    size_t count = series.values.size();
    if (count == 0) throw ProtocolError(Status::Empty);
    i64 mean = signed_divide(series.total, static_cast<i64>(count));
    i64 median = lower_median(series.values);
    return {"REPORT id=" + series.ident + " metric=" + series.metric + " samples=" + to_string(count) +
            " alerts=" + to_string(series.alerts) + " min=" + to_string(series.low) + " max=" + to_string(series.high) +
            " mean=" + to_string(mean) + " median=" + to_string(median) + " latest=" + to_string(series.latest) +
            " score=" + to_string(series.score) + " status=" + status_of(series.score)};
}
