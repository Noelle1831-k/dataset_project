#ifndef CORE_HPP
#define CORE_HPP

#include "algo.hpp"

#include <map>
#include <string>
#include <vector>

class LedgerEngine {
public:
    LedgerEngine();
    bool process_line(const std::string& raw_line, std::vector<std::string>& out_lines);

private:
    ll next_id_;
    std::vector<Expense> expenses_;
    std::map<std::string, ll> budgets_;
    std::map<std::string, ll> cat_totals_;
    std::vector<UndoAction> undo_stack_;
    ll total_cents_;
    ll active_count_;

    void apply_delta(const std::string& cat, ll delta, ll count_delta);
};

#endif
