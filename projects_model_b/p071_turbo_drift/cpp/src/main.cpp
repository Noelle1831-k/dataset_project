#include "common.hpp"
#include <iostream>
using namespace std;
using namespace engine;

static vector<string> handle_line(const string &line, Registry &registry,
                                  Journal &journal, OperationEngine &engine) {
    Lexed parsed;
    if (!tokenize_line(line, parsed)) return {};
    if (parsed.command == "EXIT" || parsed.command == "QUIT") return {"__STOP__"};
    if (parsed.command == "REGISTER") {
        RegisterResult data = engine.register_car(parsed.fields);
        return {"OK REGISTER car=" + data.car};
    }
    if (parsed.command == "TUNE") {
        TuneResult data = engine.tune(parsed.fields);
        ostringstream out;
        out << "OK TUNE car=" << data.car << " power=" << data.power << " grip=" << data.grip;
        return {out.str()};
    }
    if (parsed.command == "RUN") {
        RunResult data = engine.run(parsed.fields);
        ostringstream out;
        out << "OK RUN car=" << data.car << " score=" << data.score
            << " best=" << data.best << " runs=" << data.runs;
        return {out.str()};
    }
    if (parsed.command == "ROLLBACK") {
        require_keys(parsed.fields, {"steps"});
        i64 steps = decode_int(parsed.fields.at("steps"));
        if (steps < 1 || steps > 1000) throw Fault(Status::BadArg);
        if (!journal.can_rollback(steps)) throw Fault(steps < 1 ? Status::BadArg : Status::Empty);
        i64 restored = journal.rollback(steps);
        return {"OK ROLLBACK restored=" + to_string(restored)};
    }
    if (parsed.command == "LEADERBOARD") {
        require_keys(parsed.fields, {"limit"}, {"min_score", "car"});
        i64 limit = decode_int(parsed.fields.at("limit"));
        i64 min_score = parsed.fields.count("min_score") ? decode_int(parsed.fields.at("min_score")) : 0;
        if (limit < 1 || limit > 256 || min_score < 0 || min_score > 1000000) {
            throw Fault(Status::BadArg);
        }
        if (registry.count() == 0) throw Fault(Status::Empty);
        const string *car_id = nullptr;
        if (parsed.fields.count("car")) car_id = &parsed.fields.at("car");
        vector<RankRow> rows = leaderboard(registry.all_cars(), limit, min_score, car_id);
        vector<string> lines{"LEADERBOARD count=" + to_string(rows.size())};
        for (const RankRow &row : rows) lines.push_back(render_rank(row));
        return lines;
    }
    if (parsed.command == "REPORT") {
        require_keys(parsed.fields, {});
        if (registry.count() == 0) throw Fault(Status::Empty);
        return {render_report(evaluate_metrics(registry.all_cars(), registry.run_count()))};
    }
    throw Fault(Status::UnknownCommand);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal(registry);
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            vector<string> lines = handle_line(line, registry, journal, engine);
            for (const string &text : lines) {
                if (text == "__STOP__") return 0;
                cout << text << '\n';
            }
        } catch (const Fault &fault) {
            cout << "ERR " << status_text(fault.status) << '\n';
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
