#include "common.hpp"

#include <string>
#include <vector>

using namespace std;
using namespace engine;

namespace {

vector<string> fail(Status status) {
    return vector<string>{"ERR " + string(status_code(status))};
}

vector<string> success(vector<string> lines) {
    return lines;
}

}  // namespace

vector<string> OperationEngine::execute(const string &command,
                                        const vector<string> &args) {
    if (command == "CREATE") {
        return create_project(args);
    }
    if (command == "ADD") {
        return add_color(args);
    }
    if (command == "UPDATE") {
        return update_color(args);
    }
    if (command == "REMOVE") {
        return remove_color(args);
    }
    if (command == "FILTER") {
        return filter_project(args);
    }
    if (command == "PALETTE") {
        return palette_project(args);
    }
    if (command == "ROLLBACK") {
        return rollback_project(args);
    }
    return fail(Status::Unknown);
}

vector<string> OperationEngine::create_project(
    const vector<string> &args) {
    string project_id;
    if (!lex_decode_project(args[0], project_id)) {
        return fail(Status::BadId);
    }
    if (registry_.has(project_id)) {
        return fail(Status::Exists);
    }
    if (registry_.at_capacity()) {
        return fail(Status::Capacity);
    }
    registry_.create(project_id);
    journal_.ensure(project_id);
    return success({"OK CREATE " + project_id});
}

vector<string> OperationEngine::add_color(const vector<string> &args) {
    string project_id;
    string hex;
    i64 weight = 0;
    if (!lex_decode_project(args[0], project_id)) {
        return fail(Status::BadId);
    }
    if (!registry_.has(project_id)) {
        return fail(Status::NotFound);
    }
    if (!lex_decode_hex(args[1], hex)) {
        return fail(Status::BadHex);
    }
    if (!lex_decode_uint(args[2], MIN_WEIGHT, MAX_WEIGHT, weight)) {
        return fail(Status::BadWeight);
    }
    if (registry_.find(project_id, hex) != nullptr) {
        return fail(Status::Exists);
    }
    const vector<Color> *bucket = registry_.colors(project_id);
    if (bucket->size() >= static_cast<size_t>(MAX_COLORS)) {
        return fail(Status::Capacity);
    }
    journal_.push(project_id, registry_.snapshot(project_id));
    registry_.add(project_id, dom_build_color(hex, weight));
    return success({"OK ADD " + project_id + " " + hex + " " +
                    to_string(weight)});
}

vector<string> OperationEngine::update_color(const vector<string> &args) {
    string project_id;
    string hex;
    i64 weight = 0;
    if (!lex_decode_project(args[0], project_id)) {
        return fail(Status::BadId);
    }
    if (!registry_.has(project_id)) {
        return fail(Status::NotFound);
    }
    if (!lex_decode_hex(args[1], hex)) {
        return fail(Status::BadHex);
    }
    if (!lex_decode_uint(args[2], MIN_WEIGHT, MAX_WEIGHT, weight)) {
        return fail(Status::BadWeight);
    }
    if (registry_.find(project_id, hex) == nullptr) {
        return fail(Status::NotFound);
    }
    journal_.push(project_id, registry_.snapshot(project_id));
    registry_.update(project_id, hex, weight);
    return success({"OK UPDATE " + project_id + " " + hex + " " +
                    to_string(weight)});
}

vector<string> OperationEngine::remove_color(const vector<string> &args) {
    string project_id;
    string hex;
    if (!lex_decode_project(args[0], project_id)) {
        return fail(Status::BadId);
    }
    if (!registry_.has(project_id)) {
        return fail(Status::NotFound);
    }
    if (!lex_decode_hex(args[1], hex)) {
        return fail(Status::BadHex);
    }
    if (registry_.find(project_id, hex) == nullptr) {
        return fail(Status::NotFound);
    }
    journal_.push(project_id, registry_.snapshot(project_id));
    registry_.remove(project_id, hex);
    return success({"OK REMOVE " + project_id + " " + hex});
}

vector<string> OperationEngine::filter_project(
    const vector<string> &args) {
    string project_id;
    i64 minimum = 0;
    i64 bucket = 0;
    if (!lex_decode_project(args[0], project_id)) {
        return fail(Status::BadId);
    }
    if (!registry_.has(project_id)) {
        return fail(Status::NotFound);
    }
    if (!lex_decode_uint(args[1], 0, MAX_WEIGHT, minimum)) {
        return fail(Status::BadArg);
    }
    if (!lex_decode_bucket(args[2], bucket)) {
        return fail(Status::BadBucket);
    }
    const vector<Color> *colors = registry_.colors(project_id);
    vector<Color> items = srch_filter(*colors, minimum, bucket);
    string body;
    for (const Color &color : items) {
        if (!body.empty()) {
            body += ",";
        }
        body += dom_color_label(color);
    }
    if (body.empty()) {
        body = "-";
    }
    string bucket_text = bucket < 0 ? "*" : to_string(bucket);
    return success({"FILTER " + project_id + " " +
                    to_string(items.size()) + " " + bucket_text + " " + body});
}

vector<string> OperationEngine::palette_project(
    const vector<string> &args) {
    string project_id;
    i64 count = 0;
    if (!lex_decode_project(args[0], project_id)) {
        return fail(Status::BadId);
    }
    if (!registry_.has(project_id)) {
        return fail(Status::NotFound);
    }
    if (!lex_decode_uint(args[1], 1, MAX_PALETTE, count)) {
        return fail(Status::BadArg);
    }
    const vector<Color> *colors = registry_.colors(project_id);
    vector<Color> selected = srch_top(*colors, count);
    Summary summary = met_rollup(*colors);
    return success({met_render_palette(project_id, selected),
                    met_render_metrics(summary)});
}

vector<string> OperationEngine::rollback_project(
    const vector<string> &args) {
    string project_id;
    i64 steps = 0;
    if (!lex_decode_project(args[0], project_id)) {
        return fail(Status::BadId);
    }
    if (!registry_.has(project_id)) {
        return fail(Status::NotFound);
    }
    if (!lex_decode_uint(args[1], 0, 1000, steps)) {
        return fail(Status::BadArg);
    }
    vector<pair<string, i64>> restored;
    int remaining = 0;
    if (steps == 0) {
        restored = registry_.snapshot(project_id);
        remaining = journal_.depth(project_id);
    } else {
        journal_.rewind(project_id, steps, restored, remaining);
        registry_.restore(project_id, restored);
    }
    return success({"ROLLBACK " + project_id + " " +
                    to_string(restored.size()) + " " + to_string(remaining)});
}
