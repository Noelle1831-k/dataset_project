#include "common.hpp"

namespace engine {

static bool matches(const Document &doc, const std::string &query,
                    const std::string &theme, const std::string &status) {
    if (!theme.empty() && doc.theme != theme) {
        return false;
    }
    if (!status.empty() && dom_life_name(doc.status) != status) {
        return false;
    }
    if (query.empty()) {
        return true;
    }
    std::string needle = lex_decode(query);
    std::string raw = query;
    std::string title = doc.title;
    std::string text = doc.text;
    std::transform(needle.begin(), needle.end(), needle.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    std::transform(raw.begin(), raw.end(), raw.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    std::replace(title.begin(), title.end(), '_', ' ');
    std::transform(title.begin(), title.end(), title.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return text.find(needle) != std::string::npos || title.find(needle) != std::string::npos ||
        doc.title.find(raw) != std::string::npos;
}

static i64 sort_value(const Document &doc, const std::string &metric) {
    if (metric == "score") {
        return dom_score(doc);
    }
    if (metric == "chars") {
        return dom_chars(doc);
    }
    if (metric == "words") {
        return dom_words(doc);
    }
    return doc.revision;
}

OpResult srch_search(const std::vector<Document> &docs, const Args &args) {
    if (!lex_clean_keys(args, {"query", "theme", "status", "sort", "order", "limit"})) {
        return err_result("ARG");
    }
    const std::string *raw_query = lex_get(args, "query");
    const std::string *raw_theme = lex_get(args, "theme");
    const std::string *raw_status = lex_get(args, "status");
    const std::string *raw_sort = lex_get(args, "sort");
    const std::string *raw_order = lex_get(args, "order");
    std::string query = raw_query == nullptr ? "" : *raw_query;
    std::string theme = raw_theme == nullptr ? "" : *raw_theme;
    std::string status = raw_status == nullptr ? "" : *raw_status;
    std::string sort = raw_sort == nullptr ? "id" : *raw_sort;
    std::string order = raw_order == nullptr ? "asc" : *raw_order;
    if (!lex_text_ok(query)) {
        return err_result("RANGE");
    }
    if (!theme.empty() && !lex_theme_ok(theme)) {
        return err_result("DOMAIN");
    }
    if (!status.empty() && !lex_status_ok(status)) {
        return err_result("DOMAIN");
    }
    if (sort != "id" && sort != "chars" && sort != "words" && sort != "score" &&
        sort != "revision") {
        return err_result("ARG");
    }
    if (order != "asc" && order != "desc") {
        return err_result("ARG");
    }
    const std::string *raw_limit = lex_get(args, "limit");
    i64 limit = 10;
    if (raw_limit != nullptr && !lex_parse_int(*raw_limit, 1, 50, limit)) {
        return err_result("ARG");
    }
    std::vector<Document> matched;
    for (const Document &doc : docs) {
        if (matches(doc, query, theme, status)) {
            matched.push_back(doc);
        }
    }
    bool descending = order == "desc";
    if (sort == "id") {
        std::sort(matched.begin(), matched.end(), [descending](const Document &left, const Document &right) {
            return descending ? left.id > right.id : left.id < right.id;
        });
    } else {
        std::sort(matched.begin(), matched.end(), [sort, descending](const Document &left, const Document &right) {
            i64 left_value = sort_value(left, sort);
            i64 right_value = sort_value(right, sort);
            if (left_value != right_value) {
                return descending ? left_value > right_value : left_value < right_value;
            }
            return left.id < right.id;
        });
    }
    i64 total = static_cast<i64>(matched.size());
    i64 shown = std::min<i64>(limit, total);
    std::vector<std::string> lines;
    lines.push_back("OK SEARCH count=" + std::to_string(total) + " shown=" + std::to_string(shown));
    for (i64 index = 0; index < shown; ++index) {
        lines.push_back("DOC " + dom_canonical(matched[static_cast<std::size_t>(index)]));
    }
    return ok_result(lines);
}

OpResult srch_leaderboard(const std::vector<Document> &docs, const Args &args) {
    if (!lex_clean_keys(args, {"metric", "theme", "limit"})) {
        return err_result("ARG");
    }
    const std::string *raw_metric = lex_get(args, "metric");
    const std::string *raw_theme = lex_get(args, "theme");
    std::string metric = raw_metric == nullptr ? "score" : *raw_metric;
    std::string theme = raw_theme == nullptr ? "" : *raw_theme;
    if (metric != "score" && metric != "chars" && metric != "words" && metric != "revision") {
        return err_result("ARG");
    }
    if (!theme.empty() && !lex_theme_ok(theme)) {
        return err_result("DOMAIN");
    }
    const std::string *raw_limit = lex_get(args, "limit");
    i64 limit = 5;
    if (raw_limit != nullptr && !lex_parse_int(*raw_limit, 1, 20, limit)) {
        return err_result("ARG");
    }
    std::vector<Document> eligible;
    for (const Document &doc : docs) {
        if (theme.empty() || doc.theme == theme) {
            eligible.push_back(doc);
        }
    }
    std::sort(eligible.begin(), eligible.end(), [metric](const Document &left, const Document &right) {
        i64 left_value = sort_value(left, metric);
        i64 right_value = sort_value(right, metric);
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left.id < right.id;
    });
    std::vector<std::string> lines;
    lines.push_back("OK LEADERBOARD count=" + std::to_string(eligible.size()));
    i64 shown = std::min<i64>(limit, static_cast<i64>(eligible.size()));
    for (i64 index = 0; index < shown; ++index) {
        const Document &doc = eligible[static_cast<std::size_t>(index)];
        lines.push_back("RANK rank=" + std::to_string(index + 1) + " id=" + doc.id +
                        " value=" + std::to_string(sort_value(doc, metric)));
    }
    return ok_result(lines);
}

}  // namespace engine
