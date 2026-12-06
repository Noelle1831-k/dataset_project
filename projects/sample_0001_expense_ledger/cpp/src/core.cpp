#include "core.hpp"

#include <sstream>

using namespace std;

LedgerEngine::LedgerEngine()
    : next_id_(1), total_cents_(0), active_count_(0) {}

void LedgerEngine::apply_delta(const string& cat, ll delta, ll count_delta) {
    cat_totals_[cat] += delta;
    total_cents_ += delta;
    active_count_ += count_delta;
}

bool LedgerEngine::process_line(const string& raw_line, vector<string>& out_lines) {
    istringstream iss(raw_line);
    vector<string> tokens;
    string tok;
    while (iss >> tok) {
        tokens.push_back(tok);
    }
    if (tokens.empty()) {
        return false;
    }
    const string& cmd = tokens[0];

    if (cmd == "QUIT") {
        if (tokens.size() != 1) {
            out_lines.push_back("ERR BAD_ARG");
            return false;
        }
        return true;
    }

    if (cmd == "BUDGET") {
        ll cents = 0;
        if (tokens.size() != 3 || !parse_pos_ll(tokens[2], cents)) {
            out_lines.push_back("ERR BAD_ARG");
            return false;
        }
        budgets_[tokens[1]] = cents;
        out_lines.push_back("OK BUDGET " + tokens[1] + " " + to_string(cents));
        return false;
    }

    if (cmd == "ADD") {
        ll cents = 0;
        if (tokens.size() != 4 || !parse_pos_ll(tokens[2], cents)) {
            out_lines.push_back("ERR BAD_ARG");
            return false;
        }
        ll eid = next_id_;
        next_id_ += 1;
        expenses_.push_back(Expense{eid, tokens[1], cents, tokens[3], true});
        apply_delta(tokens[1], cents, 1);
        undo_stack_.push_back(UndoAction{true, eid});
        out_lines.push_back("OK ADD " + to_string(eid));
        auto bit = budgets_.find(tokens[1]);
        if (bit != budgets_.end() && cat_totals_[tokens[1]] > bit->second) {
            out_lines.push_back(
                "ALERT OVER_BUDGET " + tokens[1] + " " +
                to_string(cat_totals_[tokens[1]]) + "/" + to_string(bit->second)
            );
        }
        return false;
    }

    if (cmd == "DEL") {
        ll eid = 0;
        if (tokens.size() != 2 || !parse_pos_ll(tokens[1], eid)) {
            out_lines.push_back("ERR BAD_ARG");
            return false;
        }
        if ((size_t)eid > expenses_.size()) {
            out_lines.push_back("ERR NOT_FOUND");
            return false;
        }
        Expense& exp = expenses_[eid - 1];
        if (!exp.active) {
            out_lines.push_back("ERR NOT_FOUND");
            return false;
        }
        exp.active = false;
        apply_delta(exp.category, -exp.cents, -1);
        undo_stack_.push_back(UndoAction{false, eid});
        out_lines.push_back("OK DEL " + to_string(eid));
        return false;
    }

    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            out_lines.push_back("ERR BAD_ARG");
            return false;
        }
        if (undo_stack_.empty()) {
            out_lines.push_back("ERR EMPTY_UNDO");
            return false;
        }
        UndoAction act = undo_stack_.back();
        undo_stack_.pop_back();
        Expense& exp = expenses_[act.expense_id - 1];
        if (act.is_add) {
            exp.active = false;
            apply_delta(exp.category, -exp.cents, -1);
            out_lines.push_back("OK UNDO ADD " + to_string(exp.id));
        } else {
            exp.active = true;
            apply_delta(exp.category, exp.cents, 1);
            out_lines.push_back("OK UNDO DEL " + to_string(exp.id));
        }
        return false;
    }

    if (cmd == "RANGE") {
        ll lo = 0;
        ll hi = 0;
        if (tokens.size() != 3 || !parse_pos_ll(tokens[1], lo) || !parse_pos_ll(tokens[2], hi) || lo > hi) {
            out_lines.push_back("ERR BAD_ARG");
            return false;
        }
        RangeResult r = compute_range_stats(expenses_, lo, hi);
        out_lines.push_back(
            "RANGE " + to_string(r.count) + " " + to_string(r.total) + " " +
            to_string(r.lo_seen) + " " + to_string(r.hi_seen)
        );
        return false;
    }

    if (cmd == "STATS") {
        if (tokens.size() != 1) {
            out_lines.push_back("ERR BAD_ARG");
            return false;
        }
        StatsResult s = compute_summary_stats(expenses_);
        if (!s.valid) {
            out_lines.push_back("EMPTY");
            return false;
        }
        out_lines.push_back(
            "STATS " + to_string(s.count) + " " + to_string(s.total) + " " +
            to_string(s.mean) + " " + to_string(s.median) + " " + to_string(s.outliers)
        );
        return false;
    }

    if (cmd == "SUMMARY") {
        if (tokens.size() != 1) {
            out_lines.push_back("ERR BAD_ARG");
            return false;
        }
        out_lines.push_back("TOTAL " + to_string(total_cents_) + " COUNT " + to_string(active_count_));
        for (const auto& kv : cat_totals_) {
            if (kv.second > 0) {
                auto bit = budgets_.find(kv.first);
                string bstr = (bit != budgets_.end()) ? to_string(bit->second) : "NONE";
                out_lines.push_back("CAT " + kv.first + " " + to_string(kv.second) + " " + bstr);
            }
        }
        return false;
    }

    if (cmd == "TOP") {
        ll k = 0;
        if (tokens.size() != 2 || !parse_pos_ll(tokens[1], k)) {
            out_lines.push_back("ERR BAD_ARG");
            return false;
        }
        auto ranked = rank_top_categories(cat_totals_, k);
        if (ranked.empty()) {
            out_lines.push_back("EMPTY");
            return false;
        }
        for (size_t i = 0; i < ranked.size(); i++) {
            out_lines.push_back("TOP " + to_string(i + 1) + " " + ranked[i].first + " " + to_string(ranked[i].second));
        }
        return false;
    }

    if (cmd == "LIST") {
        if (tokens.size() != 2) {
            out_lines.push_back("ERR BAD_ARG");
            return false;
        }
        bool found = false;
        for (const auto& exp : expenses_) {
            if (exp.active && exp.category == tokens[1]) {
                out_lines.push_back("ITEM " + to_string(exp.id) + " " + to_string(exp.cents) + " " + exp.label);
                found = true;
            }
        }
        if (!found) {
            out_lines.push_back("EMPTY");
        }
        return false;
    }

    out_lines.push_back("ERR INVALID_CMD");
    return false;
}
