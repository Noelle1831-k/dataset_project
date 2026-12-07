#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
void handle_filter(Registry &store, const vector<string> &tokens) {
    FieldMap fields = lex_parse_fields(tokens);
    if (!fields.syntax_ok) {
        cout << dom_status_error(Status::Syntax) << '\n';
        return;
    }
    if (!lex_no_extra(fields, {"min_score", "max_score", "label", "sort", "order"})) {
        cout << dom_status_error(Status::BadArg) << '\n';
        return;
    }
    i64 low = 0;
    i64 high = 0;
    if (!lex_parse_bounded(fields.text("min_score", "0"), MIN_SCORE, MAX_SCORE, low) ||
        !lex_parse_bounded(fields.text("max_score", "10000"), MIN_SCORE, MAX_SCORE, high)) {
        cout << dom_status_error(Status::BadArg) << '\n';
        return;
    }
    if (low > high) {
        cout << dom_status_error(Status::Range) << '\n';
        return;
    }
    bool has_label = fields.has("label");
    string label = fields.text("label", "");
    if (has_label && !lex_valid_ident(label, 24)) {
        cout << dom_status_error(Status::BadArg) << '\n';
        return;
    }
    string mode = fields.text("sort", "start");
    string order = fields.text("order", "asc");
    if ((mode != "score" && mode != "start" && mode != "id") ||
        (order != "asc" && order != "desc")) {
        cout << dom_status_error(Status::BadArg) << '\n';
        return;
    }
    vector<Scene> selected =
        srch_filter(store.list_all(), low, high, has_label, label, mode, order);
    cout << "FILTER count=" << selected.size() << '\n';
    for (const Scene &scene : selected) {
        cout << met_render_scene("SCENE", scene) << '\n';
    }
}

void handle_leaderboard(Registry &store, const vector<string> &tokens) {
    FieldMap fields = lex_parse_fields(tokens);
    if (!fields.syntax_ok) {
        cout << dom_status_error(Status::Syntax) << '\n';
        return;
    }
    if (!lex_exact_fields(fields, {"k"})) {
        cout << dom_status_error(Status::BadArg) << '\n';
        return;
    }
    i64 limit = 0;
    if (!lex_parse_bounded(fields.text("k", ""), 1, 1000, limit)) {
        cout << dom_status_error(Status::BadArg) << '\n';
        return;
    }
    vector<Scene> selected =
        srch_leaderboard(store.list_all(), static_cast<size_t>(limit));
    cout << "LEADERBOARD count=" << selected.size() << '\n';
    for (size_t index = 0; index < selected.size(); ++index) {
        const Scene &scene = selected[index];
        cout << "RANK rank=" << index + 1 << " id=" << scene.ident << " score=" << scene.score
             << " dur=" << scene.duration() << " label=" << scene.label << '\n';
    }
}

bool handle_line(Registry &store, OperationEngine &engine, const string &raw) {
    vector<string> tokens = lex_tokenize(raw);
    if (tokens.empty()) {
        return false;
    }
    string command = lex_upper(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        return true;
    }
    vector<string> rest(tokens.begin() + 1, tokens.end());
    if (command == "FILTER") {
        handle_filter(store, rest);
    } else if (command == "LEADERBOARD") {
        handle_leaderboard(store, rest);
    } else if (command == "REPORT") {
        if (!rest.empty()) {
            cout << dom_status_error(Status::BadArg) << '\n';
        } else {
            ReportStats stats = met_summarize(store.list_all());
            cout << met_render_report(stats) << '\n';
        }
    } else if (engine.is_mutation(command)) {
        OpResult result = engine.handle(command, rest);
        cout << result.line << '\n';
    } else {
        cout << dom_status_error(Status::Command) << '\n';
    }
    return false;
}
} // namespace

int main() {
    Registry store;
    JournalLog journal;
    OperationEngine engine(store, journal);
    string line;
    while (getline(cin, line)) {
        if (handle_line(store, engine, line)) {
            break;
        }
    }
    return 0;
}
