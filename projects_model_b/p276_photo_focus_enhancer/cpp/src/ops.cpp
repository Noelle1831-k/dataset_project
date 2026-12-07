#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Engine::Engine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Reply Engine::fail(const string &code) const {
    Reply reply;
    reply.ok = false;
    reply.lines.push_back("ERR " + code);
    return reply;
}

Reply Engine::pass(vector<string> lines) const {
    Reply reply;
    reply.ok = true;
    reply.lines = lines;
    return reply;
}

bool Engine::keys_ok(const map<string, string> &args,
                     initializer_list<const char *> allowed) const {
    if (args.empty()) {
        return false;
    }
    for (const auto &entry : args) {
        bool found = false;
        for (const char *name : allowed) {
            if (entry.first == name) {
                found = true;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

string Engine::number_arg(const map<string, string> &args, const string &key,
                          bool required, i64 fallback, i64 &out) const {
    auto position = args.find(key);
    if (position == args.end()) {
        if (required) {
            return "SYNTAX";
        }
        out = fallback;
        return "";
    }
    if (!parse_integer(position->second, out)) {
        return "BAD_ARG";
    }
    return "";
}

Asset *Engine::target(const map<string, string> &args, string &error) {
    auto position = args.find("id");
    if (position == args.end()) {
        error = "SYNTAX";
        return nullptr;
    }
    string ident;
    if (!decode_id(position->second, ident)) {
        error = "BAD_ARG";
        return nullptr;
    }
    Asset *asset = registry_.find(ident);
    if (asset == nullptr) {
        error = "NOT_FOUND";
    }
    return asset;
}

vector<i64> Engine::sharpen(const vector<i64> &samples, i64 strength) const {
    vector<i64> result;
    i64 count = static_cast<i64>(samples.size());
    for (i64 index = 0; index < count; ++index) {
        i64 current = samples[static_cast<size_t>(index)];
        i64 left = index > 0 ? samples[static_cast<size_t>(index - 1)] : current;
        i64 right = index + 1 < count ? samples[static_cast<size_t>(index + 1)] : current;
        i64 diff = 2 * current - left - right;
        result.push_back(clamp_value(current + div_trunc(diff * strength, 100),
                                     -MAX_SAMPLE, MAX_SAMPLE));
    }
    return result;
}

Reply Engine::handle_register(const map<string, string> &args) {
    if (!keys_ok(args, {"id", "w", "h", "base", "intensity"})) {
        return fail("SYNTAX");
    }
    auto id_position = args.find("id");
    string ident;
    if (id_position == args.end() || !decode_id(id_position->second, ident)) {
        return fail("BAD_ARG");
    }
    i64 width = 0;
    i64 height = 0;
    i64 base = 0;
    i64 intensity = DEFAULT_STRENGTH;
    string error = number_arg(args, "w", true, 0, width);
    if (!error.empty()) {
        return fail(error);
    }
    error = number_arg(args, "h", true, 0, height);
    if (!error.empty()) {
        return fail(error);
    }
    error = number_arg(args, "base", true, 0, base);
    if (!error.empty()) {
        return fail(error);
    }
    error = number_arg(args, "intensity", false, DEFAULT_STRENGTH, intensity);
    if (!error.empty()) {
        return fail(error);
    }
    if (width < MIN_DIM || width > MAX_DIM || height < MIN_DIM || height > MAX_DIM) {
        return fail("OUT_OF_RANGE");
    }
    if (base < 0 || base > MAX_BASE) {
        return fail("OUT_OF_RANGE");
    }
    if (intensity < 0 || intensity > MAX_STRENGTH) {
        return fail("OUT_OF_RANGE");
    }
    Asset *asset = registry_.create(ident, width, height, base, intensity);
    if (asset == nullptr) {
        return fail("DUP_ID");
    }
    return pass({"OK REGISTER id=" + ident});
}

Reply Engine::handle_feed(const map<string, string> &args) {
    if (!keys_ok(args, {"id", "v"})) {
        return fail("SYNTAX");
    }
    string error;
    Asset *asset = target(args, error);
    if (asset == nullptr) {
        return fail(error);
    }
    auto payload = args.find("v");
    if (payload == args.end()) {
        return fail("SYNTAX");
    }
    vector<string> pieces;
    string current;
    for (char ch : payload->second) {
        if (ch == ',') {
            pieces.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    pieces.push_back(current);
    if (pieces.size() > static_cast<size_t>(MAX_SAMPLES)) {
        return fail("OUT_OF_RANGE");
    }
    vector<i64> values;
    for (const string &piece : pieces) {
        i64 value = 0;
        if (!parse_integer(piece, value)) {
            return fail("BAD_ARG");
        }
        if (value < -MAX_SAMPLE || value > MAX_SAMPLE) {
            return fail("OUT_OF_RANGE");
        }
        values.push_back(value);
    }
    asset->samples = values;
    return pass({"OK FEED id=" + asset->ident + " n=" + to_string(values.size())});
}

Reply Engine::handle_enhance(const map<string, string> &args) {
    if (!keys_ok(args, {"id", "strength"})) {
        return fail("SYNTAX");
    }
    string error;
    Asset *asset = target(args, error);
    if (asset == nullptr) {
        return fail(error);
    }
    if (asset->samples.empty()) {
        return fail("NO_SAMPLES");
    }
    i64 strength = asset->intensity;
    error = number_arg(args, "strength", false, asset->intensity, strength);
    if (!error.empty()) {
        return fail(error);
    }
    if (strength < 0 || strength > MAX_STRENGTH) {
        return fail("OUT_OF_RANGE");
    }
    journal_.record(asset->ident, asset->samples);
    asset->samples = sharpen(asset->samples, strength);
    asset->intensity = strength;
    Stats stats = evaluate(asset->samples, asset->base, asset->intensity);
    return pass({"OK ENHANCE id=" + asset->ident
                 + " strength=" + to_string(strength)
                 + " score=" + to_string(stats.score)
                 + " mean=" + to_string(stats.mean)});
}

Reply Engine::handle_metrics(const map<string, string> &args) {
    if (!keys_ok(args, {"id"})) {
        return fail("SYNTAX");
    }
    string error;
    Asset *asset = target(args, error);
    if (asset == nullptr) {
        return fail(error);
    }
    if (asset->samples.empty()) {
        return fail("NO_SAMPLES");
    }
    Stats stats = evaluate(asset->samples, asset->base, asset->intensity);
    return pass({render_metrics(asset->ident, stats)});
}

Reply Engine::handle_filter(const map<string, string> &args) {
    if (!keys_ok(args, {"key", "min", "max", "order", "limit"})) {
        return fail("SYNTAX");
    }
    auto selected_key = args.find("key");
    string key = selected_key == args.end() ? "" : selected_key->second;
    if (key != "score" && key != "mean" && key != "contrast") {
        return fail("BAD_ARG");
    }
    i64 low = 0;
    i64 high = MAX_FILTER_BOUND;
    string error = number_arg(args, "min", true, 0, low);
    if (!error.empty()) {
        return fail(error);
    }
    error = number_arg(args, "max", false, MAX_FILTER_BOUND, high);
    if (!error.empty()) {
        return fail(error);
    }
    if (high < low) {
        return fail("OUT_OF_RANGE");
    }
    auto selected_order = args.find("order");
    string order = selected_order == args.end() ? "asc" : selected_order->second;
    if (order != "asc" && order != "desc") {
        return fail("BAD_ARG");
    }
    i64 limit = 0;
    error = number_arg(args, "limit", false, 0, limit);
    if (!error.empty()) {
        return fail(error);
    }
    if (limit < 0 || limit > MAX_LIMIT) {
        return fail("OUT_OF_RANGE");
    }
    vector<Row> rows = collect_rows(registry_, key, low, high);
    order_rows(rows, order);
    vector<Row> chosen = top_k(rows, limit);
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(chosen.size()));
    vector<string> rendered = render_rows(registry_, chosen);
    lines.insert(lines.end(), rendered.begin(), rendered.end());
    return pass(lines);
}

Reply Engine::handle_rollback(const map<string, string> &args) {
    if (!keys_ok(args, {"id", "steps"})) {
        return fail("SYNTAX");
    }
    string error;
    Asset *asset = target(args, error);
    if (asset == nullptr) {
        return fail(error);
    }
    i64 steps = 1;
    error = number_arg(args, "steps", false, 1, steps);
    if (!error.empty()) {
        return fail(error);
    }
    if (steps < 1 || steps > 16) {
        return fail("OUT_OF_RANGE");
    }
    vector<i64> snapshot;
    if (!journal_.undo(asset->ident, steps, snapshot)) {
        return fail("NO_HISTORY");
    }
    asset->samples = snapshot;
    Stats stats = evaluate(asset->samples, asset->base, asset->intensity);
    return pass({"OK ROLLBACK id=" + asset->ident
                 + " steps=" + to_string(steps)
                 + " score=" + to_string(stats.score)});
}

Reply Engine::handle_inspect(const map<string, string> &args) {
    if (!keys_ok(args, {"id"})) {
        return fail("SYNTAX");
    }
    string error;
    Asset *asset = target(args, error);
    if (asset == nullptr) {
        return fail(error);
    }
    size_t history = journal_.depth(asset->ident);
    if (asset->samples.empty()) {
        return pass({render_asset(*asset, 0, "NONE", history)});
    }
    Stats stats = evaluate(asset->samples, asset->base, asset->intensity);
    return pass({render_asset(*asset, stats.score, stats.verdict, history)});
}

Reply Engine::handle(const string &command, const map<string, string> &args) {
    if (command == "REGISTER") {
        return handle_register(args);
    }
    if (command == "FEED") {
        return handle_feed(args);
    }
    if (command == "ENHANCE") {
        return handle_enhance(args);
    }
    if (command == "METRICS") {
        return handle_metrics(args);
    }
    if (command == "FILTER") {
        return handle_filter(args);
    }
    if (command == "ROLLBACK") {
        return handle_rollback(args);
    }
    if (command == "INSPECT") {
        return handle_inspect(args);
    }
    return fail("UNKNOWN_CMD");
}

}  // namespace engine
