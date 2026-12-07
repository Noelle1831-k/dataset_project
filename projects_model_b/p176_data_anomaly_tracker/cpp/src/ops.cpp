#include "common.hpp"
using namespace std;
using namespace engine;

static const vector<string> kMutationKeys = {"id", "metric", "baseline", "threshold", "mode"};

static bool contains_key(const vector<string>& keys, const string& key) {
    return find(keys.begin(), keys.end(), key) != keys.end();
}

static void check_keys(const Params& params, const vector<string>& required, const vector<string>& allowed) {
    for (const string& key : required) {
        if (params.count(key) == 0) throw ProtocolError(Status::BadArg);
    }
    for (const auto& entry : params) {
        if (!contains_key(allowed, entry.first)) throw ProtocolError(Status::BadArg);
    }
}

vector<string> OperationEngine::register_series(const Tokens& tokens) {
    Params params = Lexer::collect(tokens);
    check_keys(params, {"id", "metric", "baseline", "threshold"}, kMutationKeys);
    if (!Lexer::valid_name(params.at("id")) || !Lexer::valid_name(params.at("metric"))) throw ProtocolError(Status::BadArg);
    i64 baseline = Lexer::parse_int(params.at("baseline"));
    i64 threshold = Lexer::parse_int(params.at("threshold"), 1, 1000000000LL);
    string mode = parse_mode(params.count("mode") ? params.at("mode") : "BOTH");
    registry_.add(make_series(params.at("id"), params.at("metric"), baseline, threshold, mode));
    journal_.record(registry_, "REGISTER");
    return {"OK REGISTER id=" + params.at("id") + " metric=" + params.at("metric") + " baseline=" +
            to_string(baseline) + " threshold=" + to_string(threshold) + " mode=" + mode};
}

vector<string> OperationEngine::sample(const Tokens& tokens) {
    Params params = Lexer::collect(tokens);
    check_keys(params, {"id", "value"}, {"id", "value"});
    if (!Lexer::valid_name(params.at("id"))) throw ProtocolError(Status::BadArg);
    i64 value = Lexer::parse_int(params.at("value"));
    Series& series = registry_.get(params.at("id"));
    i64 score = absorb_sample(series, value);
    journal_.record(registry_, "SAMPLE");
    return {"SAMPLE id=" + params.at("id") + " value=" + to_string(value) + " score=" + to_string(score) +
            " status=" + status_of(score) + " alerts=" + to_string(series.alerts)};
}

vector<string> OperationEngine::update(const Tokens& tokens) {
    Params params = Lexer::collect(tokens);
    if (params.empty()) throw ProtocolError(Status::BadArg);
    check_keys(params, {"id"}, kMutationKeys);
    if (!Lexer::valid_name(params.at("id"))) throw ProtocolError(Status::BadArg);
    string ident = params.at("id");
    Series& series = registry_.get(ident);
    params.erase("id");
    if (params.empty()) throw ProtocolError(Status::BadArg);
    if (params.count("metric") != 0) {
        if (!Lexer::valid_name(params.at("metric"))) throw ProtocolError(Status::BadArg);
        registry_.retag(series, params.at("metric"));
    }
    if (params.count("baseline") != 0) series.baseline = Lexer::parse_int(params.at("baseline"));
    if (params.count("threshold") != 0) series.threshold = Lexer::parse_int(params.at("threshold"), 1, 1000000000LL);
    if (params.count("mode") != 0) series.mode = parse_mode(params.at("mode"));
    if (series.has_samples()) series.score = score_bps(series.latest, series.baseline, series.threshold, series.mode);
    journal_.record(registry_, "UPDATE");
    return {"OK UPDATE id=" + ident + " baseline=" + to_string(series.baseline) + " threshold=" +
            to_string(series.threshold) + " mode=" + series.mode};
}

vector<string> OperationEngine::remove_series(const Tokens& tokens) {
    Params params = Lexer::collect(tokens);
    check_keys(params, {"id"}, {"id"});
    if (!Lexer::valid_name(params.at("id"))) throw ProtocolError(Status::BadArg);
    registry_.remove(params.at("id"));
    journal_.record(registry_, "REMOVE");
    return {"OK REMOVE id=" + params.at("id")};
}

vector<string> OperationEngine::rollback(const Tokens& tokens) {
    Params params = Lexer::collect(tokens);
    check_keys(params, {"steps"}, {"steps"});
    i64 steps = Lexer::parse_int(params.at("steps"), 1, 100000);
    pair<i64, i64> result = journal_.rollback(registry_, steps);
    return {"OK ROLLBACK undone=" + to_string(result.first) + " remaining=" + to_string(result.second)};
}
