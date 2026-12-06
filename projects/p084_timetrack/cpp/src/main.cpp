#include "app.hpp"

static void add_error(std::vector<std::string> &out, const std::string &code) {
    out.push_back(code);
}

static std::vector<std::string> handle_add(Store &store, History &history,
                                           const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 4) {
        add_error(out, "ERR ARG");
        return out;
    }
    if (!valid_id(tokens[1]) || !valid_category(tokens[2])) {
        add_error(out, "ERR ARG");
        return out;
    }
    int minutes = 0;
    if (!parse_bounded(tokens[3], 0, MAX_MINUTES, minutes)) {
        add_error(out, "ERR DUR");
        return out;
    }
    out.push_back(add_entry(store, history, tokens[1], tokens[2], minutes));
    return out;
}

static std::vector<std::string> handle_update(Store &store, History &history,
                                              const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 4) {
        add_error(out, "ERR ARG");
        return out;
    }
    if (!valid_id(tokens[1]) || !valid_category(tokens[2])) {
        add_error(out, "ERR ARG");
        return out;
    }
    int minutes = 0;
    if (!parse_bounded(tokens[3], 0, MAX_MINUTES, minutes)) {
        add_error(out, "ERR DUR");
        return out;
    }
    out.push_back(update_entry(store, history, tokens[1], tokens[2], minutes));
    return out;
}

static std::vector<std::string> handle_delete(Store &store, History &history,
                                              const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2) {
        add_error(out, "ERR ARG");
        return out;
    }
    if (!valid_id(tokens[1])) {
        add_error(out, "ERR ARG");
        return out;
    }
    out.push_back(delete_entry(store, history, tokens[1]));
    return out;
}

static std::vector<std::string> handle_list(Store &store,
                                            const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 1 && tokens.size() != 2 && tokens.size() != 4) {
        add_error(out, "ERR ARG");
        return out;
    }
    std::string category;
    bool has_filter = false;
    int offset = 0;
    int limit = MAX_LIMIT;
    if (tokens.size() >= 2) {
        if (!parse_filter(tokens[1], category, has_filter)) {
            add_error(out, "ERR ARG");
            return out;
        }
    }
    if (tokens.size() == 4) {
        if (!parse_bounded(tokens[2], 0, MAX_OFFSET, offset) ||
            !parse_bounded(tokens[3], 0, MAX_LIMIT, limit)) {
            add_error(out, "ERR ARG");
            return out;
        }
    }
    std::vector<Entry> rows = list_entries(store, category, has_filter, offset, limit);
    std::ostringstream stream;
    for (std::size_t index = 0; index < rows.size(); ++index) {
        stream << "ROW " << rows[index].entry_id << " " << rows[index].category
               << " " << rows[index].minutes << "\n";
    }
    stream << "END " << rows.size();
    out.push_back(stream.str());
    return out;
}

static std::vector<std::string> handle_top(Store &store,
                                           const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2 && tokens.size() != 3) {
        add_error(out, "ERR ARG");
        return out;
    }
    int limit = 0;
    if (!parse_bounded(tokens[1], 1, MAX_TOP, limit)) {
        add_error(out, "ERR ARG");
        return out;
    }
    std::string category;
    bool has_filter = false;
    if (tokens.size() == 3) {
        if (!parse_filter(tokens[2], category, has_filter)) {
            add_error(out, "ERR ARG");
            return out;
        }
    }
    std::vector<Entry> rows = select_top(store, limit, category, has_filter);
    std::ostringstream stream;
    for (std::size_t index = 0; index < rows.size(); ++index) {
        stream << "TOP " << (index + 1) << " " << rows[index].entry_id
               << " " << rows[index].category << " " << rows[index].minutes << "\n";
    }
    stream << "END " << rows.size();
    out.push_back(stream.str());
    return out;
}

static std::vector<std::string> handle_category(Store &store,
                                                const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 2) {
        add_error(out, "ERR ARG");
        return out;
    }
    if (!valid_category(tokens[1])) {
        add_error(out, "ERR ARG");
        return out;
    }
    CategorySummary summary;
    if (!category_summary(store, tokens[1], summary)) {
        add_error(out, "ERR NOCAT");
        return out;
    }
    out.push_back(format_category(summary));
    return out;
}

static std::vector<std::string> dispatch(Store &store, History &history,
                                         const std::vector<std::string> &tokens,
                                         bool &stop) {
    std::vector<std::string> out;
    stop = false;
    if (tokens.empty()) {
        return out;
    }
    const std::string command = tokens[0];
    if (command == "ADD") {
        return handle_add(store, history, tokens);
    }
    if (command == "UPDATE") {
        return handle_update(store, history, tokens);
    }
    if (command == "DEL") {
        return handle_delete(store, history, tokens);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            add_error(out, "ERR ARG");
            return out;
        }
        std::string entry_id;
        std::string status = undo_last(store, history, entry_id);
        if (status != "OK") {
            out.push_back(status);
            return out;
        }
        out.push_back("OK UNDO " + entry_id);
        return out;
    }
    if (command == "LIST") {
        return handle_list(store, tokens);
    }
    if (command == "TOP") {
        return handle_top(store, tokens);
    }
    if (command == "CAT") {
        return handle_category(store, tokens);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            add_error(out, "ERR ARG");
            return out;
        }
        out.push_back(format_stats(compute_stats(store)));
        return out;
    }
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            add_error(out, "ERR ARG");
            return out;
        }
        stop = true;
        return out;
    }
    add_error(out, "ERR CMD");
    return out;
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        bool stop = false;
        std::vector<std::string> out = dispatch(store, history, tokens, stop);
        for (std::size_t index = 0; index < out.size(); ++index) {
            std::cout << out[index] << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
