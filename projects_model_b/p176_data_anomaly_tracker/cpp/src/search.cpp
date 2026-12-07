#include "common.hpp"
using namespace std;
using namespace engine;

static bool allowed_key(const string& key) {
    return key == "metric" || key == "status" || key == "min_score" || key == "sort" || key == "limit";
}

bool SearchEngine::matches(const Series& series, const string& metric, const string& status, i64 min_score) {
    if (!metric.empty() && series.metric != metric) return false;
    if (!status.empty() && status_of(series.score) != status) return false;
    return series.score >= min_score;
}

vector<string> SearchEngine::filter(const Registry& registry, const Tokens& tokens) {
    Params params = Lexer::collect(tokens);
    for (const auto& entry : params) {
        if (!allowed_key(entry.first)) throw ProtocolError(Status::BadArg);
    }
    string metric = params.count("metric") ? params.at("metric") : "";
    string status = "";
    if (params.count("status") != 0) {
        status = params.at("status");
        for (char& ch : status) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (status != "ALERT" && status != "NORMAL") throw ProtocolError(Status::BadArg);
    }
    i64 min_score = Lexer::parse_int(params.count("min_score") ? params.at("min_score") : "0", 0, 10000);
    string order = params.count("sort") ? params.at("sort") : "score";
    for (char& ch : order) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    if (order != "score" && order != "id" && order != "samples" && order != "alerts") throw ProtocolError(Status::BadArg);
    i64 limit = Lexer::parse_int(params.count("limit") ? params.at("limit") : "10", 1, 100);
    vector<Series> rows = registry.all();
    rows.erase(remove_if(rows.begin(), rows.end(), [&](const Series& series) {
        return !matches(series, metric, status, min_score);
    }), rows.end());
    sort(rows.begin(), rows.end(), [&order](const Series& left, const Series& right) {
        i64 primary = 0;
        if (order == "samples") primary = static_cast<i64>(right.values.size()) - static_cast<i64>(left.values.size());
        else if (order == "alerts") primary = right.alerts - left.alerts;
        else if (order == "score") primary = right.score - left.score;
        if (primary != 0) return primary < 0;
        return left.ident < right.ident;
    });
    vector<string> lines = {"FILTER count=" + to_string(min<i64>(limit, static_cast<i64>(rows.size())) )};
    for (i64 index = 0; index < limit && static_cast<size_t>(index) < rows.size(); ++index) {
        const Series& series = rows[static_cast<size_t>(index)];
        lines.push_back("ROW id=" + series.ident + " metric=" + series.metric + " status=" + status_of(series.score) +
                        " score=" + to_string(series.score) + " samples=" + to_string(series.values.size()) +
                        " alerts=" + to_string(series.alerts));
    }
    return lines;
}
