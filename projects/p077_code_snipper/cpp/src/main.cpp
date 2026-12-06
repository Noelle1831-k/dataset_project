#include "app.hpp"

#include <cctype>
#include <iostream>

static std::string trim_line(const std::string &text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(text[begin]))) {
        begin += 1;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

static std::string upper_text(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 'a' + 'A');
        }
    }
    return out;
}

static std::vector<std::string> cmd_add(Store &st, History &hist, const std::string &line) {
    std::vector<std::string> head;
    std::string body;
    std::vector<std::string> out;
    take_fields(line, 5, head, body);
    if (head.size() < 5) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!valid_id(head[1])) {
        out.push_back("ERR ID");
        return out;
    }
    if (!valid_lang(head[2])) {
        out.push_back("ERR LANG");
        return out;
    }
    int lines = 0;
    std::string err;
    if (!mut_add(st, hist, head[1], head[2], head[3], head[4], body, lines, err)) {
        out.push_back("ERR " + err);
        return out;
    }
    out.push_back("OK ADD " + head[1] + " " + std::to_string(lines));
    return out;
}

static std::vector<std::string> cmd_update(Store &st, History &hist, const std::string &line) {
    std::vector<std::string> head;
    std::string value;
    std::vector<std::string> out;
    take_fields(line, 3, head, value);
    if (head.size() < 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!valid_id(head[1])) {
        out.push_back("ERR ID");
        return out;
    }
    std::string err;
    if (!mut_update(st, hist, head[1], head[2], value, err)) {
        out.push_back("ERR " + err);
        return out;
    }
    out.push_back("OK UPDATE " + head[1] + " " + head[2]);
    return out;
}

static std::vector<std::string> cmd_del(Store &st, History &hist, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!valid_id(tokens[1])) {
        out.push_back("ERR ID");
        return out;
    }
    std::string err;
    if (!mut_delete(st, hist, tokens[1], err)) {
        out.push_back("ERR " + err);
        return out;
    }
    out.push_back("OK DEL " + tokens[1]);
    return out;
}

static std::vector<std::string> cmd_undo(Store &st, History &hist, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    int count = 1;
    if (tokens.size() > 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (tokens.size() == 2) {
        if (!parse_int(tokens[1], 1, 256, count)) {
            out.push_back("ERR ARG");
            return out;
        }
    }
    int applied = history_undo(hist, st, count);
    out.push_back("OK UNDO " + std::to_string(applied) + " " + std::to_string(history_size(hist)));
    return out;
}

static std::vector<std::string> cmd_list(Store &st, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (tokens[1] != "*" && !valid_lang(tokens[1])) {
        out.push_back("ERR LANG");
        return out;
    }
    std::vector<ListRow> rows = query_list(st, tokens[1]);
    out.push_back("OK LIST " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i].id + "|" + rows[i].lang + "|" + std::to_string(rows[i].lines)
            + "|" + rows[i].tags + "|" + rows[i].title);
    }
    return out;
}

static std::vector<std::string> cmd_search(Store &st, const std::string &line) {
    std::vector<std::string> head;
    std::string term;
    std::vector<std::string> out;
    take_fields(line, 1, head, term);
    if (head.empty() || term.empty()) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (term.size() > 40) {
        out.push_back("ERR ARG");
        return out;
    }
    for (size_t i = 0; i < term.size(); i += 1) {
        int code = static_cast<int>(term[i]);
        if (code < 32 || code > 126) {
            out.push_back("ERR ARG");
            return out;
        }
    }
    std::vector<SearchRow> rows = query_search(st, term);
    out.push_back("OK SEARCH " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i].id + "|" + rows[i].lang + "|" + rows[i].title);
    }
    return out;
}

static std::vector<std::string> cmd_rank(Store &st, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    int k = 0;
    if (tokens.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!parse_int(tokens[1], 1, 512, k)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (tokens[2] != "lines" && tokens[2] != "tags" && tokens[2] != "score") {
        out.push_back("ERR ARG");
        return out;
    }
    std::vector<RankRow> rows = rank_rows(st, k, tokens[2]);
    out.push_back("OK RANK " + std::to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(std::to_string(rows[i].pos) + "|" + rows[i].id + "|"
            + std::to_string(rows[i].value));
    }
    return out;
}

static std::vector<std::string> cmd_fmt(Store &st, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    int width = 0;
    if (tokens.size() != 4) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (!valid_id(tokens[1])) {
        out.push_back("ERR ID");
        return out;
    }
    Snippet *snip = store_get(st, tokens[1]);
    if (snip == NULL) {
        out.push_back("ERR NO_ID");
        return out;
    }
    if (!parse_int(tokens[2], 0, 200, width)) {
        out.push_back("ERR ARG");
        return out;
    }
    if (tokens[3] != "plain" && tokens[3] != "hl") {
        out.push_back("ERR ARG");
        return out;
    }
    std::vector<std::string> lines = format_body(*snip, width, tokens[3]);
    out.push_back("OK FMT " + tokens[1] + " " + std::to_string(lines.size()));
    for (size_t i = 0; i < lines.size(); i += 1) {
        out.push_back(std::to_string(static_cast<int>(i) + 1) + "|" + lines[i]);
    }
    return out;
}

std::vector<std::string> dispatch_line(Store &st, History &hist, const std::string &line) {
    std::vector<std::string> tokens = tokenize(line);
    std::vector<std::string> out;
    if (tokens.empty()) {
        return out;
    }
    std::string verb = upper_text(tokens[0]);
    if (verb == "ADD") {
        return cmd_add(st, hist, line);
    }
    if (verb == "UPDATE") {
        return cmd_update(st, hist, line);
    }
    if (verb == "DEL") {
        return cmd_del(st, hist, tokens);
    }
    if (verb == "UNDO") {
        return cmd_undo(st, hist, tokens);
    }
    if (verb == "LIST") {
        return cmd_list(st, tokens);
    }
    if (verb == "SEARCH") {
        return cmd_search(st, line);
    }
    if (verb == "STATS") {
        if (tokens.size() != 1) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        out.push_back("OK STATS");
        std::vector<std::string> report = report_lines(st);
        out.insert(out.end(), report.begin(), report.end());
        return out;
    }
    if (verb == "RANK") {
        return cmd_rank(st, tokens);
    }
    if (verb == "FMT") {
        return cmd_fmt(st, tokens);
    }
    out.push_back("ERR UNKNOWN");
    return out;
}

int main(void) {
    Store st;
    History hist;
    std::vector<std::string> out;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trim_line(raw);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_text(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> rendered = dispatch_line(st, hist, line);
        out.insert(out.end(), rendered.begin(), rendered.end());
    }
    for (size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
