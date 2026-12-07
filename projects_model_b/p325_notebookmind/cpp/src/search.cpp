#include "common.hpp"
using namespace std;
using namespace engine;

static bool has_key(const map<string, string>& data, const string& key) {
    return data.count(key) != 0;
}

static bool decode_search(const vector<Field>& fields, const vector<string>& required,
                          const vector<string>& optional, map<string, string>& data,
                          string& error) {
    vector<string> allowed = required;
    allowed.insert(allowed.end(), optional.begin(), optional.end());
    if (!gather_fields(fields, allowed, data)) {
        error = err_line("SYNTAX");
        return false;
    }
    for (const string& key : required) {
        if (data.count(key) == 0) {
            error = err_line("ARG");
            return false;
        }
    }
    return true;
}

void engine::order_ideas(vector<Idea>& rows, const string& sort_key, bool descending) {
    sort(rows.begin(), rows.end(), [&](const Idea& left, const Idea& right) {
        int primary = 0;
        if (sort_key == "id") {
            primary = left.idea_id < right.idea_id ? -1 :
                      left.idea_id > right.idea_id ? 1 : 0;
        } else if (sort_key == "label") {
            primary = left.label < right.label ? -1 :
                      left.label > right.label ? 1 : 0;
        } else if (sort_key == "seq") {
            primary = left.seq < right.seq ? -1 : left.seq > right.seq ? 1 : 0;
        } else {
            primary = left.weight < right.weight ? -1 :
                      left.weight > right.weight ? 1 : 0;
        }
        if (primary != 0) {
            return descending ? primary > 0 : primary < 0;
        }
        return left.idea_id < right.idea_id;
    });
}

vector<string> engine::run_find(const Registry& registry, const vector<Field>& fields) {
    map<string, string> data;
    string error;
    if (!decode_search(fields, {"nb"}, {"page", "tool", "color", "label", "min", "max",
                                    "sort", "dir", "limit"}, data, error)) {
        return {error};
    }
    const string nb_id = data["nb"];
    if (!valid_id(nb_id)) {
        return {err_line("ARG")};
    }
    if (registry.notebook(nb_id) == nullptr) {
        return {err_line("NOTFOUND", "id=" + nb_id)};
    }
    if (has_key(data, "page")) {
        if (!valid_id(data["page"])) {
            return {err_line("ARG")};
        }
        const Page* page = registry.page(data["page"]);
        if (page == nullptr || page->nb_id != nb_id) {
            return {err_line("NOTFOUND", "id=" + data["page"])};
        }
    }
    if (has_key(data, "tool") && !tool_valid(data["tool"])) {
        return {err_line("TOOL", "tool=" + data["tool"])};
    }
    if (has_key(data, "color") && !color_valid(data["color"])) {
        return {err_line("COLOR", "color=" + data["color"])};
    }
    if (has_key(data, "label") && !valid_label(data["label"])) {
        return {err_line("ARG")};
    }
    i64 low = WEIGHT_MIN;
    i64 high = WEIGHT_MAX;
    i64 value = 0;
    if (has_key(data, "min")) {
        if (parse_int(data["min"], value) != Status::Ok) {
            return {err_line("ARG")};
        }
        low = value;
    }
    if (has_key(data, "max")) {
        if (parse_int(data["max"], value) != Status::Ok) {
            return {err_line("ARG")};
        }
        high = value;
    }
    if (!in_range(low, WEIGHT_MIN, WEIGHT_MAX) || !in_range(high, WEIGHT_MIN, WEIGHT_MAX) ||
        low > high) {
        return {err_line("ARG")};
    }
    const string sort_key = has_key(data, "sort") ? data["sort"] : "weight";
    if (sort_key != "weight" && sort_key != "id" && sort_key != "label" && sort_key != "seq") {
        return {err_line("ARG")};
    }
    const string direction = has_key(data, "dir") ? data["dir"] : "asc";
    if (direction != "asc" && direction != "desc") {
        return {err_line("ARG")};
    }
    i64 limit = 10;
    if (has_key(data, "limit")) {
        if (parse_int(data["limit"], limit) != Status::Ok) {
            return {err_line("ARG")};
        }
    }
    if (!in_range(limit, LIMIT_MIN, LIMIT_MAX)) {
        return {err_line("ARG")};
    }
    const vector<Idea> all = registry.ideas_of(nb_id);
    vector<Idea> matched;
    for (const Idea& idea : all) {
        if (has_key(data, "page") && idea.page_id != data["page"]) {
            continue;
        }
        if (has_key(data, "tool") && idea.tool != data["tool"]) {
            continue;
        }
        if (has_key(data, "color") && idea.color != data["color"]) {
            continue;
        }
        if (has_key(data, "label") && idea.label != data["label"]) {
            continue;
        }
        if (idea.weight < low || idea.weight > high) {
            continue;
        }
        matched.push_back(idea);
    }
    order_ideas(matched, sort_key, direction == "desc");
    const i64 shown = min<i64>(limit, static_cast<i64>(matched.size()));
    vector<Idea> limited(matched.begin(), matched.begin() + static_cast<size_t>(shown));
    return format_find(nb_id, static_cast<i64>(all.size()),
                       static_cast<i64>(matched.size()), limited);
}

vector<PageScore> engine::page_ladder(const Registry& registry, const string& nb_id) {
    vector<PageScore> rows;
    for (const Page& page : registry.pages_of(nb_id)) {
        const vector<Idea> ideas = registry.page_ideas(page.page_id);
        i64 score = 0;
        for (const Idea& idea : ideas) {
            score += idea.weight;
        }
        rows.push_back(PageScore{page.page_id, score, static_cast<int>(ideas.size()), page.order});
    }
    sort(rows.begin(), rows.end(), [](const PageScore& left, const PageScore& right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.order != right.order) {
            return left.order < right.order;
        }
        return left.page_id < right.page_id;
    });
    return rows;
}

vector<string> engine::run_board(const Registry& registry, const vector<Field>& fields) {
    map<string, string> data;
    string error;
    if (!decode_search(fields, {"nb"}, {"k"}, data, error)) {
        return {error};
    }
    const string nb_id = data["nb"];
    if (!valid_id(nb_id)) {
        return {err_line("ARG")};
    }
    if (registry.notebook(nb_id) == nullptr) {
        return {err_line("NOTFOUND", "id=" + nb_id)};
    }
    i64 width = 5;
    if (has_key(data, "k")) {
        if (parse_int(data["k"], width) != Status::Ok || !in_range(width, 1, BOARD_K_MAX)) {
            return {err_line("ARG")};
        }
    }
    vector<i64> weights;
    for (const Idea& idea : registry.ideas_of(nb_id)) {
        weights.push_back(idea.weight);
    }
    const Rollup summary = evaluate_rollup(weights);
    return format_board(nb_id, page_ladder(registry, nb_id), summary, width);
}
