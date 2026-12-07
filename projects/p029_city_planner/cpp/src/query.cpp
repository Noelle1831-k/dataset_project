#include "app.hpp"

namespace city {

vector<const Building *> selectByType(const City &c, int type) {
    vector<const Building *> picked;
    for (int i = 0; i < static_cast<int>(c.buildings.size()); i = i + 1) {
        if (type < 0 || c.buildings[i].type == type) {
            picked.push_back(&c.buildings[i]);
        }
    }
    sort(picked.begin(), picked.end(),
         [](const Building *left, const Building *right) {
             return left->id < right->id;
         });
    return picked;
}

string buildingLine(const City &c, const vector<int> &dist, const Building &b) {
    int distance = buildingDistance(c, dist, b);
    int served = (distance >= 0 && distance <= SERVED_RANGE) ? 1 : 0;
    long long pop = 0;
    long long jobs = 0;
    long long park = 0;
    long long pol = 0;
    unitOutputs(b, served, pop, jobs, park, pol);
    vector<string> fields;
    fields.push_back("B");
    fields.push_back(to_string(b.id));
    fields.push_back(TYPE_NAMES[b.type]);
    fields.push_back(to_string(b.x));
    fields.push_back(to_string(b.y));
    fields.push_back("L" + to_string(b.level));
    fields.push_back("DIST");
    fields.push_back(to_string(distance));
    fields.push_back("SERVED");
    fields.push_back(to_string(served));
    fields.push_back("POP");
    fields.push_back(to_string(pop));
    fields.push_back("JOBS");
    fields.push_back(to_string(jobs));
    fields.push_back("UPK");
    fields.push_back(to_string(upkeepOf(b)));
    fields.push_back("VAL");
    fields.push_back(to_string(contribution(b, served)));
    return joinFields(fields);
}

string doQuery(const City &c, const vector<string> &args) {
    if (args.size() != 1) {
        return formatErr("ARGS");
    }
    int bid = 0;
    if (!parseIntStrict(args[0], bid)) {
        return formatErr("ARGS");
    }
    const Building *item = findBuilding(c, bid);
    if (item == nullptr) {
        return formatErr("NOENT");
    }
    return buildingLine(c, roadDistances(c), *item);
}

string doList(const City &c, const vector<string> &args) {
    if (args.size() != 1) {
        return formatErr("ARGS");
    }
    int type = parseType(args[0]);
    if (type < 0) {
        return formatErr("TYPE");
    }
    vector<const Building *> picked = selectByType(c, type);
    vector<string> fields;
    fields.push_back("LIST");
    fields.push_back(TYPE_NAMES[type]);
    fields.push_back(to_string(static_cast<int>(picked.size())));
    for (int i = 0; i < static_cast<int>(picked.size()); i = i + 1) {
        fields.push_back(to_string(picked[i]->id));
    }
    return joinFields(fields);
}

}  // namespace city
