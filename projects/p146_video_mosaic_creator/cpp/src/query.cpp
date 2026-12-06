#include "app.hpp"

static std::vector<Clip> filtered_clips(const Store &store, const Project &project,
                                        const std::string &field, int low, int high) {
    std::vector<Clip> chosen;
    for (const auto &entry : store.clips) {
        const Clip &clip = entry.second;
        if (clip.project_id != project.id) {
            continue;
        }
        int value = clip.cell;
        if (field == "duration") {
            value = static_cast<int>(clip.duration_ms);
        } else if (field == "speed") {
            value = static_cast<int>(clip.speed_bp);
        }
        if (!field.empty() && (value < low || value > high)) {
            continue;
        }
        chosen.push_back(clip);
    }
    std::sort(chosen.begin(), chosen.end(), [](const Clip &left, const Clip &right) {
        if (left.cell != right.cell) {
            return left.cell < right.cell;
        }
        return left.id < right.id;
    });
    return chosen;
}

std::string query_report(const Store &store, const std::string &pid,
                         const std::string &field, int low, int high) {
    const Project *project = find_project(store, pid);
    if (project == nullptr) {
        throw CommandError("NOT_FOUND");
    }
    std::vector<Clip> all = project_clips(store, pid);
    long long coverage = static_cast<long long>(all.size()) * 10000LL /
                         cell_count(*project);
    std::ostringstream output;
    output << "PROJECT " << pid << " " << project->rows << " " << project->cols
           << " " << all.size() << " " << all.size() << " " << coverage;
    std::vector<Clip> chosen = filtered_clips(store, *project, field, low, high);
    for (const Clip &clip : chosen) {
        output << "\nCLIP " << clip.id << " " << clip.cell << " " << clip.duration_ms
               << " " << clip.speed_bp << " " << effective_ms(clip);
    }
    output << "\nEND " << chosen.size();
    return output.str();
}
