#include "app.hpp"

namespace app {

int mean_bp(const std::vector<Lesion> &lesions) {
    if (lesions.empty()) {
        return 0;
    }
    long long total = 0;
    for (std::size_t i = 0; i < lesions.size(); i++) {
        total += lesions[i].sev_bp;
    }
    return static_cast<int>(total / static_cast<long long>(lesions.size()));
}

int median_bp(const std::vector<Lesion> &lesions) {
    if (lesions.empty()) {
        return 0;
    }
    std::vector<int> values;
    for (std::size_t i = 0; i < lesions.size(); i++) {
        values.push_back(lesions[i].sev_bp);
    }
    std::sort(values.begin(), values.end());
    std::size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[mid];
    }
    long long pair = static_cast<long long>(values[mid - 1]) + values[mid];
    return static_cast<int>(pair / 2);
}

int count_critical(const std::vector<Lesion> &lesions) {
    int total = 0;
    for (std::size_t i = 0; i < lesions.size(); i++) {
        if (lesions[i].sev_bp >= 8000) {
            total += 1;
        }
    }
    return total;
}

int count_malignant(const std::vector<Lesion> &lesions) {
    int total = 0;
    for (std::size_t i = 0; i < lesions.size(); i++) {
        if (lesions[i].malignant == 1) {
            total += 1;
        }
    }
    return total;
}

void extremes(const std::vector<Lesion> &lesions, int &high, int &low) {
    if (lesions.empty()) {
        high = 0;
        low = 0;
        return;
    }
    high = lesions[0].sev_bp;
    low = lesions[0].sev_bp;
    for (std::size_t i = 1; i < lesions.size(); i++) {
        if (lesions[i].sev_bp > high) {
            high = lesions[i].sev_bp;
        }
        if (lesions[i].sev_bp < low) {
            low = lesions[i].sev_bp;
        }
    }
}

void top_region(const Store &store, std::string &out_region, int &out_count) {
    std::map<std::string, int> counts;
    for (std::size_t i = 0; i < store.order.size(); i++) {
        std::map<std::string, Study>::const_iterator it = store.studies.find(store.order[i]);
        if (it == store.studies.end()) {
            continue;
        }
        counts[it->second.region] += 1;
    }
    out_region = "NONE";
    out_count = 0;
    std::map<std::string, int>::const_iterator it = counts.begin();
    while (it != counts.end()) {
        if (it->second > out_count) {
            out_region = it->first;
            out_count = it->second;
        }
        ++it;
    }
}

std::string cmd_stats(Store &store) {
    std::vector<Lesion> lesions = store.all_lesions();
    int high = 0;
    int low = 0;
    extremes(lesions, high, low);
    std::string region;
    int region_n = 0;
    top_region(store, region, region_n);
    std::string out;
    out += "STUDIES " + std::to_string(store.order.size()) + "\n";
    out += "LESIONS " + std::to_string(lesions.size()) + "\n";
    out += "CRITICAL " + std::to_string(count_critical(lesions)) + "\n";
    out += "MALIGNANT " + std::to_string(count_malignant(lesions)) + "\n";
    out += "MEAN_SEV " + std::to_string(mean_bp(lesions)) + "\n";
    out += "MEDIAN_SEV " + std::to_string(median_bp(lesions)) + "\n";
    out += "MAX_SEV " + std::to_string(high) + "\n";
    out += "MIN_SEV " + std::to_string(low) + "\n";
    out += "TOP_REGION " + region + " " + std::to_string(region_n);
    return out;
}

std::string cmd_report(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    std::map<std::string, Study>::const_iterator it = store.studies.find(args[0]);
    if (it == store.studies.end()) {
        return "ERR NO_STUDY";
    }
    std::vector<Lesion> lesions = store.lesions_of(args[0]);
    int high = 0;
    int low = 0;
    extremes(lesions, high, low);
    std::string out;
    out += "REPORT " + args[0] + " " + it->second.modality + " " + it->second.region + "\n";
    out += "  LEGIONS " + std::to_string(lesions.size()) + "\n";
    out += "  CRITICAL " + std::to_string(count_critical(lesions)) + "\n";
    out += "  MALIGNANT " + std::to_string(count_malignant(lesions)) + "\n";
    out += "  MEAN " + std::to_string(mean_bp(lesions)) + "\n";
    out += "  MAX " + std::to_string(high) + "\n";
    out += "  RISK " + worst_tier(lesions);
    return out;
}

}  // namespace app
