#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> engine::MODALITIES = {"CT", "MR", "XR", "US"};
const vector<string> engine::REGIONS = {"HEAD", "CHEST", "ABDOMEN", "PELVIS", "SPINE"};
const vector<string> engine::LESION_TYPES = {"NODULE", "MASS", "CALC", "FRACTURE", "OPACITY"};

Study engine::dom_make_study(const string &ident, const string &modality,
                             const string &region, i64 quality) {
    Study study;
    study.ident = ident;
    study.modality = modality;
    study.region = region;
    study.quality = quality;
    study.analyzed = false;
    return study;
}

i64 engine::dom_lesion_points(const Lesion &lesion) {
    i64 capped = min<i64>(lesion.size, 100);
    return (lesion.confidence * (100 + capped)) / 1000;
}

i64 engine::dom_score(const Study &study) {
    i64 total = 0;
    for (const Lesion &lesion : study.lesions) {
        total += dom_lesion_points(lesion);
    }
    return min<i64>(total, 9999);
}

string engine::dom_grade(i64 score) {
    if (score == 0) {
        return "NORMAL";
    }
    if (score <= 250) {
        return "LOW";
    }
    if (score <= 750) {
        return "MODERATE";
    }
    if (score <= 1500) {
        return "HIGH";
    }
    return "CRITICAL";
}

string engine::dom_alerts(const Study &study) {
    i64 score = dom_score(study);
    vector<string> alerts;
    bool priority = false;
    for (const Lesion &lesion : study.lesions) {
        if (lesion.confidence >= 9000 && lesion.size >= 20) {
            priority = true;
        }
    }
    if (priority) {
        alerts.push_back("PRIORITY");
    }
    if (score >= 1500) {
        alerts.push_back("HIGH_BURDEN");
    }
    if (dom_grade(score) == "CRITICAL") {
        alerts.push_back("CRITICAL");
    }
    if (study.quality < 50) {
        alerts.push_back("LOW_QUALITY");
    }
    if (alerts.empty()) {
        return "NONE";
    }
    string joined;
    for (size_t index = 0; index < alerts.size(); ++index) {
        if (index > 0) {
            joined += "|";
        }
        joined += alerts[index];
    }
    return joined;
}

string engine::dom_status(const Study &study) {
    return study.analyzed ? "ANALYZED" : "REGISTERED";
}

bool engine::dom_has(const vector<string> &values, const string &token) {
    return find(values.begin(), values.end(), token) != values.end();
}
