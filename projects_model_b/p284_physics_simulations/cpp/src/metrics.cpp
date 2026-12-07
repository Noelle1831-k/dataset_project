#include "common.hpp"
using namespace std;
using namespace engine;

static i64 median_value(const vector<i64> &values) {
    size_t size = values.size();
    if (size == 0) return 0;
    size_t middle = size / 2;
    if (size % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

static i64 p90_value(const vector<i64> &values) {
    size_t size = values.size();
    if (size == 0) return 0;
    size_t rank = static_cast<size_t>((9 * static_cast<i64>(size) + 9) / 10);
    return values[rank - 1];
}

Stats engine::evaluate(const vector<Body> &bodies, i64 steps, i64 time) {
    Stats stats;
    vector<i64> energies;
    for (const Body &body : bodies) {
        stats.mass += body.mass;
        stats.momentum += body.mass * body.v;
        i64 value = body.energy();
        stats.energy += value;
        energies.push_back(value);
    }
    sort(energies.begin(), energies.end());
    stats.bodies = static_cast<i64>(bodies.size());
    stats.steps = steps;
    stats.time = time;
    stats.mean = bodies.empty() ? 0 : stats.energy / stats.bodies;
    stats.median = median_value(energies);
    stats.p90 = p90_value(energies);
    for (i64 value : energies) {
        if (value > 2 * stats.mean) stats.outliers += 1;
    }
    return stats;
}

string engine::render_body(const string &label, const Body &body) {
    ostringstream out;
    out << label << " id=" << body.ident << " mass=" << body.mass
        << " x=" << body.x << " v=" << body.v << " q=" << body.q
        << " ke=" << body.energy();
    return out.str();
}

string engine::render_report(const Stats &stats) {
    ostringstream out;
    out << "REPORT bodies=" << stats.bodies << " steps=" << stats.steps
        << " time=" << stats.time << " mass=" << stats.mass
        << " momentum=" << stats.momentum << " energy=" << stats.energy
        << " mean=" << stats.mean << " median=" << stats.median
        << " p90=" << stats.p90 << " outliers=" << stats.outliers;
    return out.str();
}
