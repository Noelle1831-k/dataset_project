#include "common.hpp"
using namespace std;
using namespace engine;

string MetricsCalculator::formatObject(const Celestial &object) const {
    return "OBJ " + object.id + " " + object.kind + " " + to_string(object.magnitude) + " "
        + to_string(object.ra) + " " + to_string(object.dec) + " " + object.constellation;
}

string MetricsCalculator::report(const Registry &registry) const {
    vector<const Celestial *> rows = registry.ordered();
    vector<i64> magnitudes;
    i64 total = 0;
    i64 north = 0;
    for (const Celestial *object : rows) {
        magnitudes.push_back(object->magnitude);
        total += object->magnitude;
        if (object->dec > 0) north += 1;
    }
    sort(magnitudes.begin(), magnitudes.end());
    const i64 count = static_cast<i64>(magnitudes.size());
    const i64 mean = count == 0 ? 0 : total / count;
    i64 median = 0;
    if (count > 0 && count % 2 == 1) {
        median = magnitudes[static_cast<size_t>(count / 2)];
    } else if (count > 0) {
        const size_t mid = static_cast<size_t>(count / 2);
        median = (magnitudes[mid - 1] + magnitudes[mid]) / 2;
    }
    const map<string, i64> kinds = registry.kindCounts();
    ostringstream out;
    out << "REPORT count=" << count << " star=" << kinds.at("STAR")
        << " planet=" << kinds.at("PLANET") << " galaxy=" << kinds.at("GALAXY")
        << " nebula=" << kinds.at("NEBULA") << " mean_mag=" << mean
        << " median_mag=" << median << " north=" << north;
    return out.str();
}
