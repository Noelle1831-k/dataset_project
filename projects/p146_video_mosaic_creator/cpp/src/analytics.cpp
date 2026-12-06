#include "app.hpp"

long long median_value(std::vector<long long> values) {
    std::size_t size = values.size();
    if (size == 0) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = size / 2;
    if (size % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

std::string stats_report(const Store &store, const std::string &pid) {
    const Project *project = find_project(store, pid);
    if (project == nullptr) {
        throw CommandError("NOT_FOUND");
    }
    std::vector<Clip> clips = project_clips(store, pid);
    long long raw_total = 0;
    long long eff_total = 0;
    std::vector<long long> values;
    for (const Clip &clip : clips) {
        raw_total += clip.duration_ms;
        long long effective = effective_ms(clip);
        eff_total += effective;
        values.push_back(effective);
    }
    std::size_t count = clips.size();
    long long mean = count > 0 ? eff_total / static_cast<long long>(count) : 0;
    long long median = median_value(values);
    long long minimum = 0;
    long long maximum = 0;
    if (count > 0) {
        minimum = *std::min_element(values.begin(), values.end());
        maximum = *std::max_element(values.begin(), values.end());
    }
    long long coverage = static_cast<long long>(count) * 10000LL /
                         cell_count(*project);
    std::ostringstream output;
    output << "STATS " << pid << " clips=" << count << " raw=" << raw_total
           << " eff=" << eff_total << " mean=" << mean << " median=" << median
           << " min=" << minimum << " max=" << maximum << " coverage=" << coverage;
    return output.str();
}
