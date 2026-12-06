#include "app.hpp"

static std::string do_rank(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    int min_sev = 0;
    if (!parse_range(parts[1], 1, 5, min_sev)) {
        return "ERR ARG";
    }
    std::vector<RankRow> rows = rank_rows(store, min_sev);
    std::ostringstream out;
    out << "RANK " << min_sev << " " << rows.size();
    for (size_t i = 0; i < rows.size(); i += 1) {
        out << "\n" << rows[i].eid << ":" << fmt_hundredths(rows[i].score);
    }
    return out.str();
}

static std::string do_score(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    Event *ev = store.get(parts[1]);
    if (ev == NULL) {
        return "ERR NOENT";
    }
    std::map<std::string, int> counts = src_counts(query_collect(store));
    int score = risk_hundredths(*ev, counts);
    std::ostringstream out;
    out << "SCORE " << ev->eid << " " << fmt_hundredths(score) << " " << level_of(score);
    return out.str();
}

static std::string do_stats(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 1) {
        return "ERR SYNTAX";
    }
    Stats stats = aggregate(query_collect(store));
    std::ostringstream out;
    out << "STATS n=" << stats.n << " avg=" << fmt_hundredths(stats.avg)
        << " max=" << fmt_hundredths(stats.high)
        << " min=" << fmt_hundredths(stats.low)
        << " src=" << stats.uniq;
    return out.str();
}

std::string run_command(App &app, const std::string &line) {
    std::vector<std::string> parts = tokenize(line);
    if (parts.empty()) {
        return "";
    }
    const std::string &cmd = parts[0];
    if (cmd == "ADD") {
        return do_add(app.store, parts);
    }
    if (cmd == "DEL") {
        return do_del(app.store, app.history, parts);
    }
    if (cmd == "UPDATE") {
        return do_update(app.store, app.history, parts);
    }
    if (cmd == "TAG") {
        return do_tag(app.store, parts);
    }
    if (cmd == "RANK") {
        return do_rank(app.store, parts);
    }
    if (cmd == "SCORE") {
        return do_score(app.store, parts);
    }
    if (cmd == "BATCH") {
        return do_batch(app.store, app.history, parts);
    }
    if (cmd == "UNDO") {
        if (parts.size() != 1) {
            return "ERR SYNTAX";
        }
        if (!app.history.has_history()) {
            return "ERR EMPTY";
        }
        return "OK " + std::to_string(app.history.pop(app.store));
    }
    if (cmd == "STATS") {
        return do_stats(app.store, parts);
    }
    return "ERR SYNTAX";
}

void run_loop() {
    App app;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        if (parts.size() == 1 && parts[0] == "QUIT") {
            break;
        }
        std::string result = run_command(app, line);
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
}

int main(void) {
    run_loop();
    return 0;
}
