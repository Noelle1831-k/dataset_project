#include "app.hpp"

#include <cctype>
#include <iostream>

static std::string upper_text(const std::string &text)
{
    std::string result;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        result.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(text[i]))));
    }
    return result;
}

static std::string lower_text(const std::string &text)
{
    std::string result;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        result.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(text[i]))));
    }
    return result;
}

static bool pick_id(const std::vector<std::string> &tokens, std::string &pid)
{
    if (tokens.size() < 2) {
        return false;
    }
    if (!is_identifier(tokens[1])) {
        return false;
    }
    pid = tokens[1];
    return true;
}

static std::vector<std::string> cmd_photo(Store &store, History &history,
                                          const std::vector<std::string> &tokens)
{
    std::vector<std::string> lines;
    if (tokens.size() < 3) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::string pid;
    if (!pick_id(tokens, pid)) {
        lines.push_back("ERR ID");
        return lines;
    }
    int count = 0;
    if (!parse_int(tokens[2], 1, 64, count)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    if (static_cast<int>(tokens.size()) != 3 + count) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::vector<Color> colors;
    for (std::size_t i = 3; i < tokens.size(); i += 1) {
        Color color;
        if (!parse_hex(tokens[i], color)) {
            lines.push_back("ERR HEX");
            return lines;
        }
        colors.push_back(color);
    }
    return add_photo(store, history, pid, colors);
}

static std::vector<std::string> cmd_extract(Store &store, History &history,
                                             const std::vector<std::string> &tokens)
{
    std::vector<std::string> lines;
    if (tokens.size() != 3) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::string pid;
    if (!pick_id(tokens, pid)) {
        lines.push_back("ERR ID");
        return lines;
    }
    int limit = 0;
    if (!parse_int(tokens[2], 1, 8, limit)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    return extract_palette(store, history, pid, limit);
}

static std::vector<std::string> cmd_palette(Store &store, const std::vector<std::string> &tokens)
{
    std::vector<std::string> lines;
    if (tokens.size() != 2) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::string pid;
    if (!pick_id(tokens, pid)) {
        lines.push_back("ERR ID");
        return lines;
    }
    return palette_query(store, pid);
}

static std::vector<std::string> cmd_match(Store &store, const std::vector<std::string> &tokens)
{
    std::vector<std::string> lines;
    if (tokens.size() != 3) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::string pid;
    if (!pick_id(tokens, pid)) {
        lines.push_back("ERR ID");
        return lines;
    }
    Color color;
    if (!parse_hex(tokens[2], color)) {
        lines.push_back("ERR HEX");
        return lines;
    }
    return match_query(store, pid, color);
}

static std::vector<std::string> cmd_harmony(Store &store, const std::vector<std::string> &tokens)
{
    std::vector<std::string> lines;
    if (tokens.size() != 3) {
        lines.push_back("ERR ARG");
        return lines;
    }
    std::string pid;
    if (!pick_id(tokens, pid)) {
        lines.push_back("ERR ID");
        return lines;
    }
    std::string scheme = lower_text(tokens[2]);
    if (!is_scheme(scheme)) {
        lines.push_back("ERR SCHEME");
        return lines;
    }
    Photo *record = store.get(pid);
    if (record == NULL) {
        lines.push_back("ERR MISSING");
        return lines;
    }
    if (!record->has_palette || record->palette.empty()) {
        lines.push_back("ERR NOPALETTE");
        return lines;
    }
    Color base;
    base.r = record->palette[0].r;
    base.g = record->palette[0].g;
    base.b = record->palette[0].b;
    return harmony_lines(scheme, harmony_colors(scheme, base));
}

static std::vector<std::string> cmd_undo(Store &store, History &history,
                                          const std::vector<std::string> &tokens)
{
    std::vector<std::string> lines;
    if (tokens.size() != 1) {
        lines.push_back("ERR ARG");
        return lines;
    }
    if (!history.rollback(store)) {
        lines.push_back("ERR NO_UNDO");
        return lines;
    }
    lines.push_back("OK UNDO");
    return lines;
}

static std::vector<std::string> dispatch(Store &store, History &history,
                                          const std::vector<std::string> &tokens)
{
    std::string verb = upper_text(tokens[0]);
    if (verb == "PHOTO") {
        return cmd_photo(store, history, tokens);
    }
    if (verb == "DROP") {
        std::vector<std::string> lines;
        if (tokens.size() != 2) {
            lines.push_back("ERR ARG");
            return lines;
        }
        std::string pid;
        if (!pick_id(tokens, pid)) {
            lines.push_back("ERR ID");
            return lines;
        }
        return drop_photo(store, history, pid);
    }
    if (verb == "EXTRACT") {
        return cmd_extract(store, history, tokens);
    }
    if (verb == "PALETTE") {
        return cmd_palette(store, tokens);
    }
    if (verb == "MATCH") {
        return cmd_match(store, tokens);
    }
    if (verb == "HARMONY") {
        return cmd_harmony(store, tokens);
    }
    if (verb == "UNDO") {
        return cmd_undo(store, history, tokens);
    }
    if (verb == "STATS") {
        std::vector<std::string> lines;
        if (tokens.size() != 1) {
            lines.push_back("ERR ARG");
            return lines;
        }
        lines.push_back(stats_line(store));
        return lines;
    }
    std::vector<std::string> unknown;
    unknown.push_back("ERR CMD");
    return unknown;
}

int run_cli()
{
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_text(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> lines = dispatch(store, history, tokens);
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}

int main()
{
    return run_cli();
}
