#include "app.hpp"

using namespace std;

static void show_error(const string &code) {
    cout << "ERR " << code << "\n";
}

static void run_list(const Store &store) {
    vector<const Series *> rows = query_list(store);
    cout << "LIST " << rows.size() << "\n";
    for (size_t index = 0; index < rows.size(); index += 1) {
        cout << "S " << rows[index]->id << " " << rows[index]->label << " "
             << series_count(*rows[index]) << "\n";
    }
}

static void run_range(const Store &store, const Command &command) {
    vector<Point> rows;
    if (!query_range(store, command.id, command.lo, command.hi, rows)) {
        show_error("ID");
        return;
    }
    cout << "RANGE " << command.id << " " << rows.size() << "\n";
    for (size_t index = 0; index < rows.size(); index += 1) {
        cout << "P " << rows[index].x << " " << rows[index].y << "\n";
    }
}

static void run_stats(const Store &store, const Command &command) {
    const Series *series = get_series(store, command.id);
    if (series == NULL) {
        show_error("ID");
        return;
    }
    Stats stats;
    if (!compute_stats(*series, stats)) {
        show_error("EMPTY");
        return;
    }
    cout << "STATS " << command.id << " " << stats.n << " " << stats.sum << " "
         << stats.min << " " << stats.max << " " << stats.mean << " "
         << stats.median << " " << stats.mad << "\n";
}

static void run_trend(const Store &store, const Command &command) {
    const Series *series = get_series(store, command.id);
    if (series == NULL) {
        show_error("ID");
        return;
    }
    Trend trend;
    if (!compute_trend(*series, trend)) {
        show_error("EMPTY");
        return;
    }
    cout << "TREND " << command.id << " " << trend.n << " " << trend.slope << " "
         << trend.direction << "\n";
}

static void run_forecast(const Store &store, const Command &command) {
    const Series *series = get_series(store, command.id);
    if (series == NULL) {
        show_error("ID");
        return;
    }
    vector<Point> rows;
    if (!forecast(*series, command.steps, rows)) {
        show_error("EMPTY");
        return;
    }
    cout << "FORECAST " << command.id << " " << rows.size() << "\n";
    for (size_t index = 0; index < rows.size(); index += 1) {
        cout << "F " << rows[index].x << " " << rows[index].y << "\n";
    }
}

static void run_rank(const Store &store, const Command &command) {
    vector<RankRow> rows = rank_series(store, command.k);
    cout << "RANK " << rows.size() << "\n";
    for (size_t index = 0; index < rows.size(); index += 1) {
        cout << "R " << index + 1 << " " << rows[index].id << " " << rows[index].slope << "\n";
    }
}

static void dispatch(Store &store, History &history, const Command &command) {
    string code = "";
    if (command.cmd == "CREATE") {
        code = apply_create(store, history, command.id, command.label);
        if (code == "OK") {
            cout << "CREATED " << command.id << "\n";
        } else {
            show_error(code);
        }
    } else if (command.cmd == "ADD") {
        code = apply_add(store, history, command.id, command.x, command.y);
        if (code == "OK") {
            cout << "PUT " << command.id << " " << command.x << " " << command.y << "\n";
        } else {
            show_error(code);
        }
    } else if (command.cmd == "DEL") {
        code = apply_del(store, history, command.id, command.x);
        if (code == "OK") {
            cout << "DELETED " << command.id << " " << command.x << "\n";
        } else {
            show_error(code);
        }
    } else if (command.cmd == "LIST") {
        run_list(store);
    } else if (command.cmd == "RANGE") {
        run_range(store, command);
    } else if (command.cmd == "STATS") {
        run_stats(store, command);
    } else if (command.cmd == "TREND") {
        run_trend(store, command);
    } else if (command.cmd == "FORECAST") {
        run_forecast(store, command);
    } else if (command.cmd == "RANK") {
        run_rank(store, command);
    } else if (command.cmd == "UNDO") {
        string operation;
        if (!history_undo(history, store, operation)) {
            show_error("EMPTY");
        } else {
            cout << "UNDONE " << operation << "\n";
        }
    }
}

int main(void) {
    Store store = empty_store();
    History history;
    string raw;
    while (getline(cin, raw)) {
        string line = trim_text(raw);
        if (line.empty()) {
            continue;
        }
        if (line == "QUIT") {
            break;
        }
        ParseResult parsed = parse_line(line);
        if (parsed.blank) {
            continue;
        }
        if (!parsed.ok) {
            show_error(parsed.error);
            continue;
        }
        dispatch(store, history, parsed.command);
    }
    return 0;
}
