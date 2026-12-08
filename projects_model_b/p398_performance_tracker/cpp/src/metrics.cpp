#include "common.hpp"

namespace engine {

ReportStats met_report(const Player &player, std::size_t updates) {
    std::array<i64, 3> ordered = player.metrics;
    std::sort(ordered.begin(), ordered.end());
    i64 total = player.total();
    ReportStats stats;
    stats.total = total;
    stats.mean = total / static_cast<i64>(dom_metrics().size());
    stats.median = ordered[1];
    stats.spread = ordered[2] - ordered[0];
    stats.best = player.best_metric();
    stats.band = dom_band(total);
    stats.updates = updates;
    stats.values = player.metrics;
    return stats;
}

std::string met_render_report(const Player &player, const ReportStats &stats) {
    std::ostringstream out;
    out << "OK REPORT player=" << player.name << " sport=" << player.sport
        << " speed=" << stats.values[0]
        << " agility=" << stats.values[1]
        << " accuracy=" << stats.values[2]
        << " total=" << stats.total
        << " mean=" << stats.mean
        << " median=" << stats.median
        << " spread=" << stats.spread
        << " best=" << stats.best
        << " band=" << stats.band
        << " updates=" << stats.updates;
    return out.str();
}

std::string met_render_filter(const std::string &metric, i64 minimum,
                              const std::string &sport, i64 limit, std::size_t matched,
                              const std::string &entries) {
    std::ostringstream out;
    out << "OK FILTER metric=" << metric << " min=" << minimum
        << " sport=" << sport << " limit=" << limit
        << " matched=" << matched << " entries=" << entries;
    return out.str();
}

std::string met_render_leaderboard(const std::string &metric, i64 top,
                                   std::size_t available, const std::string &entries) {
    std::ostringstream out;
    out << "OK LEADERBOARD metric=" << metric << " top=" << top
        << " available=" << available << " entries=" << entries;
    return out.str();
}

} // namespace engine
