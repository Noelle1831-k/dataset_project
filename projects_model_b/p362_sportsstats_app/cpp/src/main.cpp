#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> run_leaderboard(Registry &registry, const Fields &fields) {
    const LeaderboardQuery query = parse_leaderboard(fields);
    const vector<const Player *> players =
        filter_players(registry, query.has_sport, query.sport, query.min_games);
    if (players.empty()) {
        throw Error{Status::Empty, "leaderboard"};
    }
    const vector<const Player *> rows = rank_players(players, query.metric, query.top);
    vector<string> lines;
    lines.push_back("LEADERBOARD metric=" + query.metric + " top=" + to_string(query.top));
    const vector<string> ranked = render_ranking(rows, query.metric);
    lines.insert(lines.end(), ranked.begin(), ranked.end());
    lines.push_back("END count=" + to_string(rows.size()));
    return lines;
}

vector<string> run_report(Registry &registry, const Fields &fields) {
    const ReportQuery query = parse_report(fields);
    if (query.player_report) {
        const Player *player = registry.find(query.id);
        if (player == nullptr) {
            throw Error{Status::NotFound, "id=" + query.id};
        }
        return {render_player(*player)};
    }
    const vector<const Player *> players =
        filter_players(registry, query.has_sport, query.sport, query.min_games);
    const Summary summary = summarize(players);
    if (summary.count == 0) {
        throw Error{Status::Empty, "report"};
    }
    return render_summary(summary);
}

vector<string> dispatch(Registry &registry, Engine &engine, const string &command,
                        const Fields &fields) {
    if (command == "REGISTER") {
        return {engine.register_player(fields)};
    }
    if (command == "RECORD") {
        return {engine.record_match(fields)};
    }
    if (command == "UPDATE") {
        return {engine.update_player(fields)};
    }
    if (command == "REMOVE") {
        return {engine.remove_player(fields)};
    }
    if (command == "ROLLBACK") {
        return {engine.rollback(fields)};
    }
    if (command == "LEADERBOARD") {
        return run_leaderboard(registry, fields);
    }
    if (command == "REPORT") {
        return run_report(registry, fields);
    }
    throw Error{Status::Syntax, "command=" + command};
}

}  // namespace

int engine::run_cli(std::istream &input) {
    Registry registry;
    Journal journal;
    Engine engine(registry, journal);
    string line;
    while (getline(input, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        try {
            const Parsed parsed = parse_fields(line);
            if (parsed.command == "EXIT" || parsed.command == "QUIT") {
                if (!parsed.fields.empty()) {
                    throw Error{Status::Syntax, "exit_fields"};
                }
                break;
            }
            const vector<string> lines = dispatch(registry, engine, parsed.command, parsed.fields);
            for (const string &text : lines) {
                cout << text << '\n';
            }
        } catch (const Error &error) {
            cout << "ERR " << status_code(error.status);
            if (!error.detail.empty()) {
                cout << ' ' << error.detail;
            }
            cout << '\n';
        }
    }
    return 0;
}

int main() {
    return engine::run_cli(cin);
}
