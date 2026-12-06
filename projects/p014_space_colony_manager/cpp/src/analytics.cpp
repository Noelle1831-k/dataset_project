#include "app.hpp"

using namespace std;

namespace scm {

struct Totals {
    long long alloys;
    long long energy;
    long long science;
    long long food;
    long long upkeep;
};

static Totals totals_for(const Colony &colony, const vector<Structure> &items) {
    Totals totals{0, 0, 0, 0, 0};
    for (const Structure &item : items) {
        long long output = structure_output(colony, item);
        if (item.kind == "MINE") {
            totals.alloys += output;
        } else if (item.kind == "REACTOR") {
            totals.energy += output;
        } else if (item.kind == "LAB") {
            totals.science += output;
        } else if (item.kind == "FARM") {
            totals.food += output;
        }
        totals.upkeep += item.level;
    }
    return totals;
}

string render_report(const Colony &colony, const string &kind) {
    string selected = (kind.empty() || kind == "ALL") ? "" : kind;
    vector<Structure> visible = rank_structures(colony, selected);
    map<string, int> counts = type_counts(colony);
    pair<int, int> extremes = level_extremes(visible);
    int level_sum = level_total(visible);
    int total_levels = colony.total_levels();
    int average = visible.empty() ? 0 : level_sum / static_cast<int>(visible.size());
    Totals totals = totals_for(colony, visible);
    string output = "COLONY " + colony.planet + " TURN " + to_string(colony.turn) + "\n";
    output += "RES credits=" + to_string(colony.credits) + " alloys="
        + to_string(colony.alloys) + " energy=" + to_string(colony.energy)
        + " science=" + to_string(colony.science) + " food=" + to_string(colony.food)
        + " pop=" + to_string(colony.pop) + "/" + to_string(colony.capacity()) + "\n";
    output += "STRUCTS total=" + to_string(colony.structures.size()) + " shown="
        + to_string(visible.size()) + "\n";
    output += "TYPES hab=" + to_string(counts["HAB"]) + " lab=" + to_string(counts["LAB"])
        + " mine=" + to_string(counts["MINE"]) + " reactor=" + to_string(counts["REACTOR"])
        + " farm=" + to_string(counts["FARM"]) + "\n";
    output += "TOTAL prod_alloys=" + to_string(totals.alloys) + " prod_energy="
        + to_string(totals.energy) + " prod_science=" + to_string(totals.science)
        + " prod_food=" + to_string(totals.food) + " upkeep=" + to_string(totals.upkeep) + "\n";
    output += "STAT avg_level=" + to_string(average) + " min_level=" + to_string(extremes.first)
        + " max_level=" + to_string(extremes.second) + " top_id="
        + to_string(visible.empty() ? 0 : visible.front().id) + " total_levels="
        + to_string(total_levels) + "\n";
    output += "LIST\n";
    for (const Structure &item : visible) {
        output += "S " + to_string(item.id) + " " + item.kind + " " + to_string(item.level)
            + " " + to_string(structure_output(colony, item)) + "\n";
    }
    output += "END";
    return output;
}

}
