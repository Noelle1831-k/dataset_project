#include "common.hpp"

using namespace std;
using namespace engine;

static Result failure(Status status) {
    Result result;
    result.status = status;
    return result;
}

static Result success(const string &line) {
    Result result;
    result.lines.push_back(line);
    return result;
}

OperationEngine::OperationEngine(Registry &registry) : registry_(registry) {}

Result OperationEngine::create(const vector<string> &tokens) const {
    if (tokens.size() < 4 || tokens.size() > 6) {
        return failure(Status::Syntax);
    }
    const string &ident = tokens[0];
    const string &title = tokens[3];
    if (!valid_identifier(ident) || !valid_title(title)) {
        return failure(Status::BadArg);
    }
    i64 width = 0;
    i64 height = 0;
    if (!parse_int(tokens[1], width) || !parse_int(tokens[2], height)
        || !in_range(width, DIM_MIN, DIM_MAX)
        || !in_range(height, DIM_MIN, DIM_MAX)) {
        return failure(Status::BadArg);
    }
    string style = "CLEAN";
    string filter_name = "NONE";
    set<string> seen;
    for (size_t i = 4; i < tokens.size(); ++i) {
        KeyValue pair = parse_key_value(tokens[i]);
        if (!pair.ok || seen.count(pair.key) > 0) {
            return failure(Status::BadArg);
        }
        seen.insert(pair.key);
        if (pair.key == "style" && (pair.value == "CLEAN"
            || pair.value == "BOLD" || pair.value == "VIVID")) {
            style = pair.value;
        } else if (pair.key == "filter" && (pair.value == "NONE"
            || pair.value == "WARM" || pair.value == "COOL"
            || pair.value == "MONO")) {
            filter_name = pair.value;
        } else {
            return failure(Status::BadArg);
        }
    }
    if (registry_.has(ident)) {
        return failure(Status::Exists);
    }
    if (registry_.count() >= MAX_ENTITIES) {
        return failure(Status::Limit);
    }
    Entity entity = build_entity(ident, static_cast<int>(width),
        static_cast<int>(height), title, style, filter_name);
    if (!registry_.add(entity)) {
        return failure(Status::Limit);
    }
    return success("OK CREATE id=" + ident + " revision=1");
}

Result OperationEngine::update(const vector<string> &tokens) const {
    if (tokens.size() < 2) {
        return failure(Status::Syntax);
    }
    const string &ident = tokens[0];
    if (!valid_identifier(ident)) {
        return failure(Status::BadArg);
    }
    Entity *current = registry_.find(ident);
    if (current == nullptr) {
        return failure(Status::NotFound);
    }
    map<string, i64> numbers;
    map<string, string> texts;
    set<string> seen;
    for (size_t i = 1; i < tokens.size(); ++i) {
        KeyValue pair = parse_key_value(tokens[i]);
        if (!pair.ok || seen.count(pair.key) > 0) {
            return failure(Status::BadArg);
        }
        seen.insert(pair.key);
        if (pair.key == "width" || pair.key == "height") {
            i64 number = 0;
            if (!parse_int(pair.value, number)
                || !in_range(number, DIM_MIN, DIM_MAX)) {
                return failure(Status::BadArg);
            }
            numbers[pair.key] = number;
        } else if (pair.key == "title" && valid_title(pair.value)) {
            texts[pair.key] = pair.value;
        } else if (pair.key == "style" && (pair.value == "CLEAN"
            || pair.value == "BOLD" || pair.value == "VIVID")) {
            texts[pair.key] = pair.value;
        } else if (pair.key == "filter" && (pair.value == "NONE"
            || pair.value == "WARM" || pair.value == "COOL"
            || pair.value == "MONO")) {
            texts[pair.key] = pair.value;
        } else {
            return failure(Status::BadArg);
        }
    }
    for (const auto &entry : numbers) {
        if (entry.first == "width") {
            current->width = static_cast<int>(entry.second);
        } else {
            current->height = static_cast<int>(entry.second);
        }
    }
    for (const auto &entry : texts) {
        if (entry.first == "title") {
            current->title = entry.second;
        } else if (entry.first == "style") {
            current->style = entry.second;
        } else {
            current->filter_name = entry.second;
        }
    }
    current->state = "DRAFT";
    current->score = 0;
    current->checksum = 0;
    current->revision += 1;
    return success("OK UPDATE id=" + ident
        + " revision=" + to_string(current->revision));
}

Result OperationEngine::remove(const vector<string> &tokens) const {
    if (tokens.size() != 1) {
        return failure(Status::Syntax);
    }
    const string &ident = tokens[0];
    if (!valid_identifier(ident)) {
        return failure(Status::BadArg);
    }
    if (!registry_.has(ident)) {
        return failure(Status::NotFound);
    }
    registry_.remove(ident);
    return success("OK REMOVE id=" + ident);
}

Result OperationEngine::render(const vector<string> &tokens) const {
    if (tokens.size() != 1) {
        return failure(Status::Syntax);
    }
    const string &ident = tokens[0];
    if (!valid_identifier(ident)) {
        return failure(Status::BadArg);
    }
    Entity *current = registry_.find(ident);
    if (current == nullptr) {
        return failure(Status::NotFound);
    }
    apply_render(*current);
    return success("OK RENDER id=" + ident + " score="
        + to_string(current->score) + " checksum="
        + to_string(current->checksum) + " state=READY");
}
