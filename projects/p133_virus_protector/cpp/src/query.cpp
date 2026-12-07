#include "app.hpp"

using namespace std;

vector<Threat> selectStatus(const vector<Threat> &records, int status) {
    if (status == STATUS_ALL) {
        return records;
    }
    vector<Threat> selected;
    for (size_t i = 0; i < records.size(); i += 1) {
        if (records[i].status == status) {
            selected.push_back(records[i]);
        }
    }
    return selected;
}

vector<string> audit(Store &store, int status, int limit) {
    vector<Threat> selected = selectStatus(store.records, status);
    vector<Threat> visible = topK(selected, limit);
    vector<string> lines;
    lines.push_back("AUDIT " + to_string(static_cast<long long>(selected.size())));
    for (size_t i = 0; i < visible.size(); i += 1) {
        const Threat &threat = visible[i];
        string row = "THREAT " + to_string(static_cast<long long>(i + 1)) + " " + threat.ident + " " +
                     threat.name + " " + to_string(threat.severity) + " " + to_string(threat.size) + " " +
                     statusName(threat.status);
        lines.push_back(row);
    }
    return lines;
}
