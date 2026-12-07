#include "app.hpp"

static string handle_command(Canvas *canvas, bool &has_canvas, HistoryState &history,
                             const vector<string> &tokens) {
    string command = upper_copy(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    string reply;
    if (command == "NEW") {
        if (do_new(args, history, *canvas, reply)) {
            has_canvas = true;
        }
        return reply;
    }
    if (command == "SET") {
        return do_set(canvas, history, args);
    }
    if (command == "RECT") {
        return do_rect(canvas, history, args);
    }
    if (command == "NOISE") {
        return do_noise(canvas, history, args);
    }
    if (command == "BLEND") {
        return do_blend(canvas, history, args);
    }
    if (command == "UNDO") {
        int steps = 0;
        if (!int_arg(args, 0, steps)) {
            return "ERR ARG";
        }
        if (steps < 0 || steps > 100000) {
            return "ERR RANGE";
        }
        if (canvas == NULL) {
            return "ERR NO_CANVAS";
        }
        return "OK UNDO " + to_string(history.undo(*canvas, steps));
    }
    if (command == "STAT") {
        Region region;
        string err;
        if (!resolve_region(canvas, args, region, err)) {
            return err;
        }
        return region_report(*canvas, region);
    }
    if (command == "RANK") {
        if (canvas == NULL) {
            return "ERR NO_CANVAS";
        }
        int limit = 0;
        if (!int_arg(args, 0, limit)) {
            return "ERR ARG";
        }
        if (limit < 1 || limit > kMaxRank) {
            return "ERR RANGE";
        }
        return rank_report(*canvas, limit);
    }
    if (command == "STATS") {
        return stats_report(canvas);
    }
    return "ERR UNKNOWN";
}

int main(void) {
    Canvas canvas;
    bool has_canvas = false;
    HistoryState history;
    string line;
    while (getline(cin, line)) {
        if (is_blank(line)) {
            continue;
        }
        vector<string> tokens = tokenize(line);
        if (tokens.empty() || upper_copy(tokens[0]) == "QUIT") {
            break;
        }
        Canvas *ptr = has_canvas ? &canvas : NULL;
        string reply;
        try {
            reply = handle_command(ptr, has_canvas, history, tokens);
        } catch (...) {
            reply = "ERR ARG";
        }
        cout << reply << "\n";
    }
    return 0;
}
