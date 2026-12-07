#include "app.hpp"

namespace city {

long long upkeepOf(const Building &b) {
    return static_cast<long long>(UPKEEP[b.type]) * b.level;
}

void unitOutputs(const Building &b, int served, long long &pop, long long &jobs,
                 long long &park, long long &pol) {
    pop = 0;
    jobs = 0;
    park = 0;
    pol = 0;
    int level = b.level;
    if (b.type == TYPE_RES) {
        pop = served == 1 ? 8LL * level : 2LL * level;
    } else if (b.type == TYPE_COM) {
        jobs = served == 1 ? 5LL * level : static_cast<long long>(level);
    } else if (b.type == TYPE_IND) {
        jobs = served == 1 ? 7LL * level : 2LL * level;
        pol = 3LL * level;
    } else if (b.type == TYPE_PARK) {
        park = served == 1 ? 4LL * level : static_cast<long long>(level);
    }
}

long long contribution(const Building &b, int served) {
    long long pop = 0;
    long long jobs = 0;
    long long park = 0;
    long long pol = 0;
    unitOutputs(b, served, pop, jobs, park, pol);
    if (b.type == TYPE_RES) {
        return pop * 3;
    }
    if (b.type == TYPE_COM) {
        return jobs * 4;
    }
    if (b.type == TYPE_IND) {
        return jobs * 4 - pol;
    }
    if (b.type == TYPE_PARK) {
        return park * 5;
    }
    return 1;
}

Metrics computeMetrics(const City &c, const vector<int> &dist) {
    Metrics m;
    m.pop = 0;
    m.jobs = 0;
    m.emp = 0;
    m.happy = 0;
    m.rev = 0;
    m.upk = 0;
    m.park = 0;
    m.pol = 0;
    for (int i = 0; i < static_cast<int>(c.buildings.size()); i = i + 1) {
        const Building &b = c.buildings[i];
        int distance = buildingDistance(c, dist, b);
        int served = (distance >= 0 && distance <= SERVED_RANGE) ? 1 : 0;
        long long pop = 0;
        long long jobs = 0;
        long long park = 0;
        long long pol = 0;
        unitOutputs(b, served, pop, jobs, park, pol);
        m.pop = m.pop + pop;
        m.jobs = m.jobs + jobs;
        m.park = m.park + park;
        m.pol = m.pol + pol;
        m.upk = m.upk + upkeepOf(b);
    }
    m.emp = m.pop < m.jobs ? m.pop : m.jobs;
    long long unemp = 0;
    if (m.pop != 0) {
        unemp = (m.pop - m.emp) * 10000 / m.pop;
    }
    long long raw = 50 + m.park - m.pol - unemp / 200;
    if (raw < 0) {
        m.happy = 0;
    } else if (raw > 100) {
        m.happy = 100;
    } else {
        m.happy = raw;
    }
    m.rev = m.pop * c.tax / 1000;
    return m;
}

long long cityScore(const Metrics &m, long long budget) {
    return m.pop * 3 + m.jobs * 2 + m.happy * 10 + budget / 10;
}

string doStats(const City &c) {
    vector<int> dist = roadDistances(c);
    Metrics m = computeMetrics(c, dist);
    int counts[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < static_cast<int>(c.buildings.size()); i = i + 1) {
        counts[c.buildings[i].type] = counts[c.buildings[i].type] + 1;
    }
    vector<string> fields;
    fields.push_back("STATS");
    fields.push_back("TICK");
    fields.push_back(to_string(c.tick));
    fields.push_back("BLD");
    fields.push_back(to_string(static_cast<int>(c.buildings.size())));
    fields.push_back("RES");
    fields.push_back(to_string(counts[0]));
    fields.push_back("COM");
    fields.push_back(to_string(counts[1]));
    fields.push_back("IND");
    fields.push_back(to_string(counts[2]));
    fields.push_back("PARK");
    fields.push_back(to_string(counts[3]));
    fields.push_back("ROAD");
    fields.push_back(to_string(counts[4]));
    fields.push_back("POP");
    fields.push_back(to_string(m.pop));
    fields.push_back("JOBS");
    fields.push_back(to_string(m.jobs));
    fields.push_back("HAP");
    fields.push_back(to_string(m.happy));
    fields.push_back("BUDGET");
    fields.push_back(to_string(c.budget));
    fields.push_back("TAX");
    fields.push_back(to_string(c.tax));
    fields.push_back("REV");
    fields.push_back(to_string(c.totalRev));
    fields.push_back("UPK");
    fields.push_back(to_string(c.totalUpk));
    fields.push_back("SCORE");
    fields.push_back(to_string(cityScore(m, c.budget)));
    return joinFields(fields);
}

}  // namespace city
