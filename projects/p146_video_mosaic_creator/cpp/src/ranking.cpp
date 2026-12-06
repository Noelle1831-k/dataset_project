#include "app.hpp"

long long effective_ms(const Clip &clip) {
    long long numerator = clip.duration_ms * 10000LL;
    return (numerator + clip.speed_bp - 1LL) / clip.speed_bp;
}

bool comes_before(const Clip &left, const Clip &right) {
    long long left_eff = effective_ms(left);
    long long right_eff = effective_ms(right);
    if (left_eff != right_eff) {
        return left_eff > right_eff;
    }
    if (left.cell != right.cell) {
        return left.cell < right.cell;
    }
    return left.id < right.id;
}

std::vector<Clip> insertion_order(const std::vector<Clip> &clips) {
    std::vector<Clip> ordered = clips;
    std::size_t index = 1;
    while (index < ordered.size()) {
        Clip current = ordered[index];
        long long cursor = static_cast<long long>(index) - 1;
        while (cursor >= 0 && comes_before(current, ordered[static_cast<std::size_t>(cursor)])) {
            ordered[static_cast<std::size_t>(cursor + 1)] =
                ordered[static_cast<std::size_t>(cursor)];
            cursor -= 1;
        }
        ordered[static_cast<std::size_t>(cursor + 1)] = current;
        index += 1;
    }
    return ordered;
}

std::string rank_report(const Store &store, const std::string &pid, int limit) {
    const Project *project = find_project(store, pid);
    if (project == nullptr) {
        throw CommandError("NOT_FOUND");
    }
    std::vector<Clip> ordered = insertion_order(project_clips(store, pid));
    int count = std::min(limit, static_cast<int>(ordered.size()));
    std::ostringstream output;
    output << "RANK " << pid << " " << count;
    for (int offset = 0; offset < count; offset += 1) {
        const Clip &clip = ordered[static_cast<std::size_t>(offset)];
        output << "\n" << offset + 1 << " " << clip.id << " " << effective_ms(clip)
               << " " << clip.cell;
    }
    output << "\nEND " << count;
    return output.str();
}
