#include "app.hpp"

const long long BYTES_PER_MB = 1000000;

long long footprint_total(State &state) {
    long long total = 0;
    for (std::map<std::string, Camera>::iterator it = state.cams.begin();
         it != state.cams.end(); ++it) {
        total += it->second.footprint();
    }
    return total;
}

int lower_median(const std::vector<int> &values) {
    std::vector<int> arr = values;
    int i = 1;
    while (i < static_cast<int>(arr.size())) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = key;
        i += 1;
    }
    if (arr.empty()) {
        return 0;
    }
    return arr[(static_cast<int>(arr.size()) - 1) / 2];
}

std::vector<std::string> do_stats(State &state, const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.size() != 1) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    int online = 0;
    int alert_cams = 0;
    int warn_cams = 0;
    for (std::map<std::string, Camera>::iterator it = state.cams.begin();
         it != state.cams.end(); ++it) {
        const Camera &cam = it->second;
        if (cam.active == 1) {
            online += 1;
        }
        std::string label = cam_state(cam);
        if (label == STATE_ALERT) {
            alert_cams += 1;
        } else if (label == STATE_WARN) {
            warn_cams += 1;
        }
    }
    int event_count = static_cast<int>(state.events.size());
    int severity_sum = 0;
    for (size_t i = 0; i < state.events.size(); i += 1) {
        severity_sum += state.events[i];
    }
    int mean = 0;
    if (event_count > 0) {
        mean = severity_sum / event_count;
    }
    long long total_bytes = footprint_total(state);
    long long megabytes = total_bytes / BYTES_PER_MB;
    int median = lower_median(state.events);
    std::string line = "STATS cams=" + std::to_string(state.count());
    line += " online=" + std::to_string(online);
    line += " alerts=" + std::to_string(alert_cams);
    line += " warns=" + std::to_string(warn_cams);
    line += " events=" + std::to_string(event_count);
    line += " severity=" + std::to_string(severity_sum);
    line += " bytes=" + std::to_string(total_bytes);
    line += " mb=" + std::to_string(megabytes);
    line += " mean=" + std::to_string(mean);
    line += " median=" + std::to_string(median);
    out.push_back(line);
    return out;
}
