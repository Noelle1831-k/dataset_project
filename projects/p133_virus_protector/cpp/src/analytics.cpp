#include "app.hpp"

#include <algorithm>

using namespace std;

string summarize(Store &store) {
    long long total = store.total();
    long long detected = 0;
    long long quarantined = 0;
    long long removed = 0;
    for (size_t i = 0; i < store.records.size(); i += 1) {
        int status = store.records[i].status;
        if (status == STATUS_DETECTED) {
            detected += 1;
        } else if (status == STATUS_QUARANTINED) {
            quarantined += 1;
        } else if (status == STATUS_REMOVED) {
            removed += 1;
        }
    }
    vector<int> severities;
    long long byteTotal = 0;
    long long severityTotal = 0;
    long long maximum = 0;
    long long risk = 0;
    for (size_t i = 0; i < store.records.size(); i += 1) {
        const Threat &threat = store.records[i];
        if (threat.status == STATUS_REMOVED) {
            continue;
        }
        byteTotal += threat.size;
        severityTotal += threat.severity;
        if (threat.severity > maximum) {
            maximum = threat.severity;
        }
        risk += static_cast<long long>(threat.severity) * 1000000LL;
        severities.push_back(threat.severity);
    }
    risk += byteTotal;
    long long count = static_cast<long long>(severities.size());
    long long mean = 0;
    long long median = 0;
    if (count > 0) {
        mean = severityTotal / count;
        sort(severities.begin(), severities.end());
        median = severities[static_cast<size_t>((count - 1) / 2)];
    }
    string line = "STATS total=" + to_string(total) + " active=" + to_string(count) +
                  " detected=" + to_string(detected) + " quarantined=" + to_string(quarantined) +
                  " removed=" + to_string(removed) + " bytes=" + to_string(byteTotal) +
                  " mean=" + to_string(mean) + " median=" + to_string(median) +
                  " max=" + to_string(maximum) + " risk=" + to_string(risk);
    return line;
}
