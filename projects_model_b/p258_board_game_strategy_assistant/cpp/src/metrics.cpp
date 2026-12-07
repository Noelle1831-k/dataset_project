#include "common.hpp"

using namespace std;

namespace engine {
i64 medianValue(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 percentile90(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t index = (9 * values.size()) / 10;
    return values[index];
}

Aggregate analyzeUnits(const vector<Unit>& units) {
    Aggregate data{0, 0, 0, 0, 0, 0, 0, 0};
    vector<i64> powers;
    for (const Unit& unit : units) {
        powers.push_back(unit.power);
        data.totalPower += unit.power;
        if (unit.status == UnitStatus::Active) {
            ++data.active;
            if (unit.x >= 50) {
                ++data.control;
            }
        } else {
            ++data.routed;
        }
    }
    data.units = static_cast<i64>(units.size());
    if (data.units > 0) {
        data.meanPower = data.totalPower / data.units;
    }
    data.medianPower = medianValue(powers);
    data.p90Power = percentile90(powers);
    return data;
}

string adviceLine(const Unit& unit, const vector<Unit>& allUnits) {
    if (unit.status == UnitStatus::Routed) {
        return "ADVICE unit=" + unit.uid + " action=RECOVER need=25";
    }
    if (unit.supply < 20) {
        return "ADVICE unit=" + unit.uid + " action=RESUPPLY need=20";
    }
    vector<Unit> enemies;
    for (const Unit& other : allUnits) {
        if (other.faction != unit.faction &&
            other.status == UnitStatus::Active) {
            enemies.push_back(other);
        }
    }
    if (!enemies.empty()) {
        auto distance = [&unit](const Unit& other) {
            i64 dx = unit.x >= other.x ? unit.x - other.x : other.x - unit.x;
            i64 dy = unit.y >= other.y ? unit.y - other.y : other.y - unit.y;
            return dx + dy;
        };
        sort(enemies.begin(), enemies.end(), [&](const Unit& left,
                                                 const Unit& right) {
            i64 leftDistance = distance(left);
            i64 rightDistance = distance(right);
            if (leftDistance != rightDistance) {
                return leftDistance < rightDistance;
            }
            if (left.power != right.power) {
                return left.power > right.power;
            }
            return left.uid < right.uid;
        });
        const Unit& enemy = enemies.front();
        return "ADVICE unit=" + unit.uid + " action=ENGAGE target=" +
            enemy.uid + " distance=" + to_string(distance(enemy));
    }
    i64 dx = unit.x < 50 ? 1 : unit.x > 50 ? -1 : 0;
    i64 dy = unit.y < 50 ? 1 : unit.y > 50 ? -1 : 0;
    if (dx == 0 && dy == 0) {
        return "ADVICE unit=" + unit.uid + " action=HOLD";
    }
    return "ADVICE unit=" + unit.uid + " action=ADVANCE dx=" +
        to_string(dx) + " dy=" + to_string(dy);
}

vector<string> MetricsCalculator::report(const Repository& repo,
                                         const Fields& fields) const {
    string faction = lex::optionalToken(fields, "faction", "ANY",
                                        {"A", "B", "ANY"});
    vector<Unit> units = faction == "ANY"
        ? repo.allUnits() : repo.factionUnits(faction[0]);
    const Unit* focus = nullptr;
    auto focusField = fields.find("focus");
    if (focusField != fields.end()) {
        string uid = lex::parseId(focusField->second);
        focus = repo.get(uid);
        if (focus == nullptr) {
            throw CliError{Status::BadArg, "NOT_FOUND"};
        }
    }
    Aggregate data = analyzeUnits(units);
    vector<string> lines = {
        "REPORT faction=" + faction +
        " units=" + to_string(data.units) +
        " active=" + to_string(data.active) +
        " routed=" + to_string(data.routed) +
        " total_power=" + to_string(data.totalPower) +
        " mean_power=" + to_string(data.meanPower) +
        " median_power=" + to_string(data.medianPower) +
        " p90_power=" + to_string(data.p90Power) +
        " control=" + to_string(data.control)
    };
    sort(units.begin(), units.end(), [](const Unit& left, const Unit& right) {
        if (left.power != right.power) {
            return left.power > right.power;
        }
        if (left.supply != right.supply) {
            return left.supply > right.supply;
        }
        return left.uid < right.uid;
    });
    size_t ranked = units.size() < 3 ? units.size() : 3;
    for (size_t index = 0; index < ranked; ++index) {
        lines.push_back("RANK n=" + to_string(index + 1) +
                        " id=" + units[index].uid +
                        " power=" + to_string(units[index].power));
    }
    if (focus != nullptr) {
        lines.push_back(adviceLine(*focus, repo.allUnits()));
    }
    return lines;
}
}
