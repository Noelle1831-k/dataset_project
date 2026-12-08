#include "common.hpp"

using namespace std;
using namespace engine;

PlanTotals engine::plan_totals(const Plan& plan) {
    PlanTotals totals;
    totals.count = static_cast<int>(plan.sessions.size());
    totals.volume = 0;
    totals.strain = 0;
    for (const Session& session : plan.sessions) {
        totals.volume += session.volume;
        totals.strain += session.strain;
    }
    totals.average = totals.count > 0 ? totals.strain / totals.count : 0;
    return totals;
}

const Session* engine::best_session(const Plan& plan) {
    const Session* best = nullptr;
    for (const Session& session : plan.sessions) {
        if (best == nullptr || session.volume > best->volume) {
            best = &session;
        } else if (session.volume == best->volume && session.seq < best->seq) {
            best = &session;
        }
    }
    return best;
}

vector<string> engine::render_report(const Plan& plan) {
    const PlanTotals totals = plan_totals(plan);
    const Session* best = best_session(plan);
    vector<string> lines;
    lines.push_back("OK REPORT id=" + plan.id + " sport=" + plan.sport +
                    " goal=" + plan.goal +
                    " weeks=" + to_string(plan.weeks) +
                    " weekly=" + to_string(plan.weekly) +
                    " sessions=" + to_string(totals.count) +
                    " capacity=" + to_string(plan.capacity()));
    lines.push_back("TOTALS volume=" + to_string(totals.volume) +
                    " strain=" + to_string(totals.strain) +
                    " avg_strain=" + to_string(totals.average));
    lines.push_back("BEST seq=" + to_string(best == nullptr ? 0 : best->seq) +
                    " volume=" + to_string(best == nullptr ? 0 : best->volume) +
                    " strain=" + to_string(best == nullptr ? 0 : best->strain));
    lines.push_back("STATUS " + status_for(plan));
    lines.push_back("TIP " + tip_for(plan));
    return lines;
}

vector<string> engine::render_rank(const string& sport, const string& metric,
                                   const vector<RankRow>& rows) {
    vector<string> lines;
    lines.push_back("OK RANK sport=" + sport + " metric=" + metric +
                    " count=" + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        lines.push_back("RANK pos=" + to_string(index + 1) +
                        " id=" + rows[index].plan->id +
                        " value=" + to_string(rows[index].value));
    }
    return lines;
}
