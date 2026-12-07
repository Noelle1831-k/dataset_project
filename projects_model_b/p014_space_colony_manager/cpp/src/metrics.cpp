#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct MetricData {
    i64 count = 0;
    i64 total_levels = 0;
    i64 avg_bp = 0;
    i64 built = 0;
    i64 upgraded = 0;
    i64 rollbacks = 0;
    i64 alerts = 0;
    i64 shortages = 0;
    i64 overcrowded = 0;
    string top = "-";
    size_t history = 0;
};

MetricData compute_metrics(const OperationEngine& engine) {
    MetricData data;
    const vector<Structure>& items = engine.registry().items();
    data.count = static_cast<i64>(items.size());
    const Structure* best = nullptr;
    for (const Structure& item : items) {
        data.total_levels += item.level;
        if (best == nullptr || item.level > best->level ||
            (item.level == best->level && item.id < best->id)) {
            best = &item;
        }
    }
    if (data.count > 0) {
        data.avg_bp = data.total_levels * 10000 / data.count;
    }
    const ColonyState& state = engine.state();
    data.built = state.built;
    data.upgraded = state.upgraded;
    data.rollbacks = state.rollbacks;
    data.alerts = state.alerts;
    data.shortages = state.shortages;
    data.overcrowded = state.overcrowded;
    data.history = engine.journal().event_count();
    if (best != nullptr) {
        data.top = best->label();
    }
    return data;
}
}  // namespace

vector<string> engine::render_report(const OperationEngine& engine) {
    const MetricData data = compute_metrics(engine);
    const ColonyState& state = engine.state();
    vector<string> lines;
    lines.push_back("COLONY name=" + state.name + " planet=" + state.planet +
                    " turn=" + to_string(state.turn));
    lines.push_back("RES credits=" + to_string(state.credits) +
                    " alloy=" + to_string(state.alloy) +
                    " food=" + to_string(state.food) +
                    " research=" + to_string(state.research));
    lines.push_back("POP population=" + to_string(state.pop) +
                    " capacity=" + to_string(engine.registry().capacity()) +
                    " morale=" + to_string(state.morale) +
                    " food_need=" + to_string((state.pop + 4) / 5));
    lines.push_back("METRICS structures=" + to_string(data.count) +
                    " total_levels=" + to_string(data.total_levels) +
                    " avg_level_bp=" + to_string(data.avg_bp) +
                    " built=" + to_string(data.built) +
                    " upgraded=" + to_string(data.upgraded) +
                    " rollbacks=" + to_string(data.rollbacks) +
                    " alerts=" + to_string(data.alerts) +
                    " shortages=" + to_string(data.shortages) +
                    " overcrowded=" + to_string(data.overcrowded) +
                    " top=" + data.top);
    lines.push_back("HISTORY count=" + to_string(data.history));
    for (const Event& event : engine.journal().recent(3)) {
        lines.push_back("EVENT seq=" + to_string(event.seq) +
                        " turn=" + to_string(event.turn) +
                        " action=" + event.action +
                        " detail=" + event.detail);
    }
    return lines;
}
