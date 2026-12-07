#include "app.hpp"

using namespace std;

static long long ts_of(const Record &rec) {
    return rec.ts;
}

vector<string> cmd_get(Store &store, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 2) {
        lines.push_back("ERR ARG");
        return lines;
    }
    int rid = 0;
    if (!parse_pos_id(tokens[1], rid)) {
        lines.push_back("ERR ID");
        return lines;
    }
    Record *rec = store_get(store, rid);
    if (rec == NULL) {
        lines.push_back("ERR NOENT");
        return lines;
    }
    string tags = "-";
    if (rec->tags.size() > 0) {
        tags = "";
        for (size_t i = 0; i < rec->tags.size(); ++i) {
            if (i > 0) {
                tags.push_back(',');
            }
            tags += rec->tags[i];
        }
    }
    char buffer[128];
    snprintf(buffer, sizeof(buffer), "ID %d %s %s %s %lld %s %d ", rid, rec->project.c_str(),
             rec->module.c_str(), rec->sev.c_str(), ts_of(*rec), rec->status.c_str(),
             static_cast<int>(rec->tags.size()));
    string line = string(buffer) + tags + " " + rec->msg;
    lines.push_back(line);
    return lines;
}

vector<string> cmd_query(Store &store, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 5) {
        lines.push_back("ERR ARG");
        return lines;
    }
    const string &project = tokens[1];
    const string &sev = tokens[2];
    const string &status = tokens[3];
    const string &tag = tokens[4];
    if (project != "*" && !valid_slug(project, 32)) {
        lines.push_back("ERR PROJ");
        return lines;
    }
    if (sev != "*" && severity_weight(sev) < 1) {
        lines.push_back("ERR SEV");
        return lines;
    }
    if (status != "*" && !valid_status(status)) {
        lines.push_back("ERR STATE");
        return lines;
    }
    if (tag != "*" && !valid_tag(tag)) {
        lines.push_back("ERR TAG");
        return lines;
    }
    vector<int> ids = store_filter_ids(store, project, sev, status, tag);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "COUNT %d", static_cast<int>(ids.size()));
    lines.push_back(string(buffer));
    for (size_t i = 0; i < ids.size(); ++i) {
        Record *rec = store_get(store, ids[i]);
        snprintf(buffer, sizeof(buffer), "%d %s %lld %s", ids[i], rec->sev.c_str(), ts_of(*rec),
                 rec->status.c_str());
        lines.push_back(string(buffer));
    }
    return lines;
}

bool match_record(const Record &rec, const string &project, const string &sev,
                  const string &status) {
    if (project != "*" && rec.project != project) {
        return false;
    }
    if (sev != "*" && rec.sev != sev) {
        return false;
    }
    if (status != "*" && rec.status != status) {
        return false;
    }
    return true;
}

vector<int> scan_open(Store &store, const string &project) {
    vector<int> ids;
    vector<int> all = store_ids(store);
    for (size_t i = 0; i < all.size(); ++i) {
        Record *rec = store_get(store, all[i]);
        if (rec->status != "open") {
            continue;
        }
        if (!match_record(*rec, project, "*", "*")) {
            continue;
        }
        ids.push_back(all[i]);
    }
    return ids;
}
