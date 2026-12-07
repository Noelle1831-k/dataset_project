#include "common.hpp"

using namespace std;

namespace engine {

namespace {

i64 median_value(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 p90_value(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    size_t index = static_cast<size_t>((9 * static_cast<i64>(values.size()) + 9) / 10 - 1);
    return values[index];
}

}  // namespace

ReportValues met_calculate(const Engine &engine) {
    vector<Node> nodes = engine.registry().ordered();
    map<string, i64> counts = engine.registry().status_counts();
    ReportValues values;
    values.nodes = static_cast<i64>(nodes.size());
    values.maxed = counts["maxed"];
    values.learned = counts["learned"];
    values.locked = counts["locked"];
    values.available = counts["available"];
    values.budget = engine.budget();
    values.spent = engine.registry().total_spent();
    values.left = values.budget - values.spent;
    if (values.nodes > 0) {
        values.completion_bp = values.maxed * 10000 / values.nodes;
    }
    vector<i64> costs;
    i64 tier_sum = 0;
    for (const Node &node : nodes) {
        costs.push_back(node.cost);
        tier_sum += node.tier;
    }
    sort(costs.begin(), costs.end());
    values.median_cost = median_value(costs);
    values.p90_cost = p90_value(costs);
    values.avg_tier_bp = values.nodes > 0 ? tier_sum * 10000 / values.nodes : 0;
    for (i64 cost : costs) {
        if (cost > values.median_cost * 2) {
            values.outliers += 1;
        }
    }
    return values;
}

string met_render_node(const Node &node, const string &status, i64 missing) {
    ostringstream out;
    out << "NODE id=" << node.id << " tier=" << node.tier
        << " cost=" << node.cost << " max=" << node.max_rank
        << " ranks=" << node.ranks << " status=" << status
        << " prereq=" << (node.prereq.empty() ? "NONE" : node.prereq)
        << " need=" << missing << " score=" << dom_score(node);
    return out.str();
}

string met_render_report(const ReportValues &values) {
    ostringstream out;
    out << "REPORT nodes=" << values.nodes << " maxed=" << values.maxed
        << " learned=" << values.learned << " locked=" << values.locked
        << " available=" << values.available << " budget=" << values.budget
        << " spent=" << values.spent << " left=" << values.left
        << " completion_bp=" << values.completion_bp
        << " avg_tier_bp=" << values.avg_tier_bp
        << " median_cost=" << values.median_cost
        << " p90_cost=" << values.p90_cost << " outliers=" << values.outliers;
    return out.str();
}

}  // namespace engine
