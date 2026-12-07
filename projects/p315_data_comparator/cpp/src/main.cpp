#include "app.hpp"
#include <iostream>

static void print_diff_rows(const vector<DiffRow> &rows, const char *tag) {
    for (size_t i = 0; i < rows.size(); i += 1) {
        printf("%s row=%lld d=%lld a=%lld b=%lld\n", tag,
               rows[i].row, rows[i].d, rows[i].a, rows[i].b);
    }
}

static void print_outcome(const string &word, const vector<string> &args,
                          const Outcome &out) {
    if (!out.ok) {
        printf("ERR %s\n", out.err.c_str());
        return;
    }
    if (word == "CREATE") {
        printf("OK CREATE %s cols=%d\n", out.name.c_str(), out.cols);
    } else if (word == "ADD") {
        printf("OK ADD %s row=%lld\n", out.name.c_str(), out.row);
    } else if (word == "SET") {
        printf("OK SET %s row=%lld col=%d val=%lld\n", out.name.c_str(),
               out.row, out.col, out.val);
    } else if (word == "DEL") {
        printf("OK DEL %s row=%lld\n", out.name.c_str(), out.row);
    } else if (word == "UNDO") {
        printf("OK UNDO n=%lld depth=%lld\n", out.n, out.depth);
    } else if (word == "COMPARE") {
        printf("CMP %s %s common=%lld miss_a=%lld miss_b=%lld cols=%d diffs=%lld delta=%lld\n",
               args[0].c_str(), args[1].c_str(), out.common, out.miss_a,
               out.miss_b, out.cols, out.diffs, out.delta);
        for (size_t i = 0; i < out.cols_out.size(); i += 1) {
            const ColStat &cs = out.cols_out[i];
            printf("COL %d diffs=%lld delta=%lld max=%lld\n",
                   cs.col, cs.diffs, cs.delta, cs.maxd);
        }
        printf("END\n");
    } else if (word == "DIFFS") {
        printf("DIFFS %s %s col=%d n=%lld delta=%lld\n", args[0].c_str(),
               args[1].c_str(), out.col, out.n, out.delta);
        print_diff_rows(out.rows_out, "D");
        printf("END\n");
    } else if (word == "RANK") {
        printf("RANK col=%d k=%lld n=%lld\n", out.col, out.k, out.n);
        print_diff_rows(out.rows_out, "R");
        printf("END\n");
    } else if (word == "STATS") {
        printf("STATS %s rows=%lld cols=%lld cells=%lld sum=%lld mean=%lld min=%lld max=%lld distinct=%lld\n",
               args[0].c_str(), out.stats.rows, out.stats.cols, out.stats.cells,
               out.stats.sum, out.stats.mean, out.stats.minv, out.stats.maxv,
               out.stats.distinct);
    } else if (word == "DUMP") {
        printf("DUMP %s rows=%lld\n", out.name.c_str(), out.n);
        for (size_t i = 0; i < out.rows_out.size(); i += 1) {
            const DiffRow &item = out.rows_out[i];
            printf("ROW %lld", item.row);
            for (size_t j = 0; j < item.v.size(); j += 1) {
                printf(" %lld", item.v[j]);
            }
            printf("\n");
        }
        printf("END\n");
    }
}

int main(void) {
    Store store = new_store();
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string word = tokens[0];
        for (size_t i = 0; i < word.size(); i += 1) {
            word[i] = (char)toupper(word[i]);
        }
        if (word == "QUIT") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        Outcome out = ok_outcome();
        if (word == "CREATE") {
            out = cmd_create(store, hist, args);
        } else if (word == "ADD") {
            out = cmd_add(store, hist, args);
        } else if (word == "SET") {
            out = cmd_set(store, hist, args);
        } else if (word == "DEL") {
            out = cmd_del(store, hist, args);
        } else if (word == "UNDO") {
            out = cmd_undo(store, hist, args);
        } else if (word == "COMPARE") {
            out = cmd_compare(store, args);
        } else if (word == "DIFFS") {
            out = cmd_diffs(store, args);
        } else if (word == "RANK") {
            out = cmd_rank(store, args);
        } else if (word == "STATS") {
            out = cmd_stats(store, args);
        } else if (word == "DUMP") {
            out = cmd_dump(store, args);
        } else {
            out = err_outcome("CMD");
        }
        print_outcome(word, args, out);
    }
    return 0;
}
