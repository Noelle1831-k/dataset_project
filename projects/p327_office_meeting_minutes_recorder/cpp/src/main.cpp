#include "app.hpp"

#include <iostream>

using namespace std;

const long long DATE_MAX = 99999999;

void emit_error(const string &code) {
    cout << "ERR " << code << "\n";
}

bool require_args(const vector<string> &args, size_t count) {
    return args.size() == count;
}

void discard_history(History &history, Catalog &catalog) {
    Catalog previous;
    if (history_undo(history, previous)) {
        catalog = previous;
    }
}

void run_line(const string &command, const vector<string> &args, Catalog &catalog, History &history) {
    if (command == "SET") {
        if (!require_args(args, 3)) {
            emit_error("ARGS");
            return;
        }
        if (!valid_id(args[0])) {
            emit_error("ID");
            return;
        }
        long long date = 0;
        string parse_error = parse_integer(args[1], date);
        if (!parse_error.empty()) {
            emit_error(parse_error);
            return;
        }
        string boundary_error = check_range(date, 1, DATE_MAX);
        if (!boundary_error.empty()) {
            emit_error(boundary_error);
            return;
        }
        if (!valid_title(args[2])) {
            emit_error("WORD");
            return;
        }
        history_record(history, catalog);
        MutationResult result = set_meeting(catalog, args[0], static_cast<int>(date), args[2]);
        if (!result.err.empty()) {
            discard_history(history, catalog);
            emit_error(result.err);
        } else if (result.created) {
            cout << "OK SET " << args[0] << " CREATE\n";
        } else {
            cout << "OK SET " << args[0] << " UPDATE\n";
        }
        return;
    }
    if (command == "JOIN") {
        if (!require_args(args, 4)) {
            emit_error("ARGS");
            return;
        }
        if (!valid_id(args[0])) {
            emit_error("ID");
            return;
        }
        if (!valid_word(args[1]) || !valid_word(args[2])) {
            emit_error("WORD");
            return;
        }
        long long weight = 0;
        string parse_error = parse_integer(args[3], weight);
        if (!parse_error.empty()) {
            emit_error(parse_error);
            return;
        }
        string boundary_error = check_range(weight, 1, 9);
        if (!boundary_error.empty()) {
            emit_error(boundary_error);
            return;
        }
        history_record(history, catalog);
        MutationResult result = join_meeting(catalog, args[0], args[1], args[2], static_cast<int>(weight));
        if (!result.err.empty()) {
            discard_history(history, catalog);
            emit_error(result.err);
        } else {
            cout << "OK JOIN " << args[0] << " " << args[1] << " " << result.count << "\n";
        }
        return;
    }
    if (command == "NOTE") {
        if (!require_args(args, 4)) {
            emit_error("ARGS");
            return;
        }
        if (!valid_id(args[0])) {
            emit_error("ID");
            return;
        }
        if (!valid_word(args[1])) {
            emit_error("WORD");
            return;
        }
        long long minutes = 0;
        long long duration = 0;
        string first_parse = parse_integer(args[2], minutes);
        string second_parse = parse_integer(args[3], duration);
        if (!first_parse.empty()) {
            emit_error(first_parse);
            return;
        }
        if (!second_parse.empty()) {
            emit_error(second_parse);
            return;
        }
        string first_error = check_range(minutes, 1, 600);
        string second_error = check_range(duration, 1, 600);
        string boundary_error = first_error.empty() ? second_error : first_error;
        if (!boundary_error.empty()) {
            emit_error(boundary_error);
            return;
        }
        history_record(history, catalog);
        MutationResult result = add_note(catalog, args[0], args[1], static_cast<int>(minutes), static_cast<int>(duration));
        if (!result.err.empty()) {
            discard_history(history, catalog);
            emit_error(result.err);
        } else {
            cout << "OK NOTE " << args[0] << " " << args[1] << " " << result.count << "\n";
        }
        return;
    }
    if (command == "CLOSE") {
        if (!require_args(args, 1)) {
            emit_error("ARGS");
            return;
        }
        if (!valid_id(args[0])) {
            emit_error("ID");
            return;
        }
        history_record(history, catalog);
        MutationResult result = close_meeting(catalog, args[0]);
        if (!result.err.empty()) {
            discard_history(history, catalog);
            emit_error(result.err);
        } else {
            cout << "OK CLOSE " << args[0] << " " << result.score << "\n";
        }
        return;
    }
    if (command == "LIST") {
        if (!require_args(args, 1)) {
            emit_error("ARGS");
            return;
        }
        if (!valid_scope(args[0])) {
            emit_error("SCOPE");
            return;
        }
        vector<MeetingRow> rows = list_meetings(catalog, args[0]);
        if (rows.empty()) {
            cout << "EMPTY\n";
        }
        for (size_t index = 0; index < rows.size(); index += 1) {
            const MeetingRow &row = rows[index];
            cout << "MEETING " << row.id << " " << row.date << " " << row.status << " "
                 << row.attendees << " " << row.notes << " " << row.score << "\n";
        }
        return;
    }
    if (command == "TOP") {
        if (!require_args(args, 1)) {
            emit_error("ARGS");
            return;
        }
        long long limit = 0;
        string parse_error = parse_integer(args[0], limit);
        if (!parse_error.empty()) {
            emit_error(parse_error);
            return;
        }
        string boundary_error = check_range(limit, 1, 64);
        if (!boundary_error.empty()) {
            emit_error(boundary_error);
            return;
        }
        vector<RankRow> rows = top_meetings(catalog, static_cast<int>(limit));
        if (rows.empty()) {
            cout << "EMPTY\n";
        }
        for (size_t index = 0; index < rows.size(); index += 1) {
            cout << "RANK " << (index + 1) << " " << rows[index].id << " " << rows[index].score << "\n";
        }
        return;
    }
    if (command == "STATS") {
        if (!require_args(args, 2)) {
            emit_error("ARGS");
            return;
        }
        long long date_from = 0;
        long long date_to = 0;
        string first_parse = parse_integer(args[0], date_from);
        string second_parse = parse_integer(args[1], date_to);
        if (!first_parse.empty()) {
            emit_error(first_parse);
            return;
        }
        if (!second_parse.empty()) {
            emit_error(second_parse);
            return;
        }
        string first_error = check_range(date_from, 1, DATE_MAX);
        string second_error = check_range(date_to, 1, DATE_MAX);
        string boundary_error = first_error.empty() ? second_error : first_error;
        if (!boundary_error.empty()) {
            emit_error(boundary_error);
            return;
        }
        if (date_from > date_to) {
            emit_error("RANGE");
            return;
        }
        Stats stats = compute_stats(catalog, static_cast<int>(date_from), static_cast<int>(date_to));
        cout << "STATS " << stats.count << " " << stats.closed << " " << stats.attendees << " "
             << stats.notes << " " << stats.minutes << " " << stats.mean_score << "\n";
        return;
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            emit_error("ARGS");
            return;
        }
        Catalog restored;
        if (!history_undo(history, restored)) {
            emit_error("EMPTY_HISTORY");
            return;
        }
        catalog = restored;
        cout << "OK UNDO\n";
        return;
    }
    emit_error("UNKNOWN");
}

int main(void) {
    Catalog catalog = new_catalog();
    History history;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "QUIT") {
            if (!args.empty()) {
                emit_error("ARGS");
                continue;
            }
            break;
        }
        run_line(command, args, catalog, history);
    }
    return 0;
}
