#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry() {
    return registry_;
}

Run &OperationEngine::find(int run_id) {
    Run *run = registry_.get(run_id);
    if (run == nullptr) {
        fail("NOT_FOUND");
    }
    return *run;
}

string OperationEngine::init(int level, int budget) {
    Run &run = registry_.create(level, budget);
    return "OK INIT run=R" + to_string(run.run_id) + " level=" + to_string(run.level) +
           " budget=" + to_string(run.budget) + " size=" + to_string(run.height) + "x" +
           to_string(run.width) + " start=0,0 exit=" + to_string(run.height - 1) + "," +
           to_string(run.width - 1);
}

string OperationEngine::move(int run_id, const string &direction) {
    Run &run = find(run_id);
    if (run.status != "ACTIVE") {
        fail("STATE");
    }
    int row = run.pos_r;
    int col = run.pos_c;
    if (direction == "N") {
        row -= 1;
    } else if (direction == "E") {
        col += 1;
    } else if (direction == "S") {
        row += 1;
    } else {
        col -= 1;
    }
    if (!in_bounds(run, row, col)) {
        fail("BOUNDS");
    }
    string tile = tile_type(run, row, col);
    if (tile == "WALL") {
        fail("WALL");
    }
    journal_.record(run.run_id, snapshot(run));
    run.pos_r = row;
    run.pos_c = col;
    run.steps += 1;
    int cost = 1;
    if (tile == "TRAP") {
        run.traps += 1;
        cost += 2;
    }
    run.energy = max(0, run.energy - cost);
    if (tile == "EXIT") {
        run.status = "ESCAPED";
    } else if (run.energy == 0) {
        run.status = "EXHAUSTED";
    } else {
        run.status = "ACTIVE";
    }
    string line = "OK MOVE run=R" + to_string(run.run_id) + " pos=" + to_string(run.pos_r) +
                  "," + to_string(run.pos_c) + " tile=" + tile + " steps=" +
                  to_string(run.steps) + " energy=" + to_string(run.energy) +
                  " status=" + run.status;
    if (run.status == "ESCAPED") {
        line += " score=" + to_string(score_run(run));
    }
    return line;
}

string OperationEngine::undo(int run_id, int count) {
    Run &run = find(run_id);
    if (!journal_.can_revert(run_id, count)) {
        fail("EMPTY");
    }
    vector<Saved> replayed = journal_.revert(run_id, count);
    for (const Saved &saved : replayed) {
        restore(run, saved);
    }
    return "OK UNDO run=R" + to_string(run.run_id) + " reverted=" +
           to_string(replayed.size()) + " pos=" + to_string(run.pos_r) + "," +
           to_string(run.pos_c) + " steps=" + to_string(run.steps) + " energy=" +
           to_string(run.energy) + " status=" + run.status;
}

string OperationEngine::inspect(int run_id, int row, int col, bool has_cell) {
    Run &run = find(run_id);
    if (has_cell) {
        if (!in_bounds(run, row, col)) {
            fail("BOUNDS");
        }
        return "OK INSPECT run=R" + to_string(run.run_id) + " cell=" + to_string(row) + "," +
               to_string(col) + " type=" + tile_type(run, row, col);
    }
    return "OK INSPECT run=R" + to_string(run.run_id) + " pos=" + to_string(run.pos_r) +
           "," + to_string(run.pos_c) + " tile=" + tile_type(run, run.pos_r, run.pos_c) +
           " steps=" + to_string(run.steps) + " energy=" + to_string(run.energy) +
           " traps=" + to_string(run.traps) + " status=" + run.status;
}

string OperationEngine::score(int run_id) {
    Run &run = find(run_id);
    return "OK SCORE run=R" + to_string(run.run_id) + " value=" +
           to_string(score_run(run)) + " status=" + run.status + " steps=" +
           to_string(run.steps) + " energy=" + to_string(run.energy) + " traps=" +
           to_string(run.traps);
}

string OperationEngine::stats() {
    vector<Run *> runs = registry_.all_runs();
    vector<Run *> active_runs = search::by_status(runs, "ACTIVE");
    vector<Run *> escaped_runs = search::by_status(runs, "ESCAPED");
    vector<Run *> exhausted_runs = search::by_status(runs, "EXHAUSTED");
    vector<i64> steps;
    vector<i64> scores;
    for (Run *run : runs) {
        steps.push_back(run->steps);
        scores.push_back(score_run(*run));
    }
    i64 median_steps = median_value(steps);
    i64 p90_steps = percentile(steps, 90);
    int outliers = count_outliers(steps, median_steps);
    i64 average = mean_value(scores);
    vector<pair<i64, Run *>> ranked = search::rank_runs(runs, 3);
    string top = format_ranking(ranked);
    return "OK STATS runs=" + to_string(runs.size()) + " active=" +
           to_string(active_runs.size()) + " escaped=" + to_string(escaped_runs.size()) +
           " exhausted=" + to_string(exhausted_runs.size()) + " avg_score=" +
           to_string(average) + " median_steps=" + to_string(median_steps) +
           " p90_steps=" + to_string(p90_steps) + " outliers=" + to_string(outliers) +
           " top=" + top;
}
