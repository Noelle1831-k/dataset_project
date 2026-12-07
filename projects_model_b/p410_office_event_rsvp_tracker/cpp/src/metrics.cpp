#include "common.hpp"

#include <cstddef>
#include <string>

namespace engine {

Report event_report(const Event& event) {
    const Counts counts = reservation_counts(event);
    Report report;
    report.event = event.id;
    report.capacity = event.capacity;
    report.total = counts.total;
    report.yes = counts.yes;
    report.no = counts.no;
    report.wait = counts.wait;
    report.fill_bp = rate_bp(counts.yes, event.capacity);
    report.attendance_bp = rate_bp(counts.yes, counts.total);
    return report;
}

std::string format_report(const Report& report) {
    return "event=" + report.event + " capacity=" + std::to_string(report.capacity) +
        " total=" + std::to_string(report.total) + " yes=" + std::to_string(report.yes) +
        " no=" + std::to_string(report.no) + " wait=" + std::to_string(report.wait) +
        " fill_bp=" + std::to_string(report.fill_bp) +
        " attendance_bp=" + std::to_string(report.attendance_bp);
}

std::string format_rank(std::size_t position, const Row& row) {
    return "rank=" + std::to_string(position) + " event=" + row.id +
        " yes=" + std::to_string(row.yes) + " fill_bp=" + std::to_string(row.fill_bp);
}

}  // namespace engine
