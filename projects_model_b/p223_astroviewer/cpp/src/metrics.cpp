#include "common.hpp"

namespace engine {
namespace met {

i64 trunc_div(i64 num, i64 den) {
    if (den <= 0) {
        fail("ARG");
    }
    if (num >= 0) {
        return num / den;
    }
    return -((-num) / den);
}

i64 median_of(const std::vector<i64> &values) {
    std::size_t n = values.size();
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return trunc_div(values[n / 2 - 1] + values[n / 2], 2);
}

i64 percentile_of(const std::vector<i64> &values, i64 pct) {
    i64 n = static_cast<i64>(values.size());
    i64 rank = (pct * n + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > n) {
        rank = n;
    }
    return values[static_cast<std::size_t>(rank) - 1];
}

Status evaluate(const reg::Registry &registry, Report &report) {
    if (registry.size() == 0) {
        return Status::Empty;
    }
    std::vector<Entity> all = registry.all_entities();
    std::vector<i64> mags;
    i64 total_sum = 0;
    for (std::size_t i = 0; i < all.size(); ++i) {
        mags.push_back(all[i].mag);
        total_sum += all[i].mag;
    }
    std::sort(mags.begin(), mags.end());
    report.total = static_cast<i64>(mags.size());
    report.mean_x100 = trunc_div(total_sum * 100, report.total);
    report.median = median_of(mags);
    report.p90 = percentile_of(mags, 90);
    for (std::size_t i = 0; i < mags.size(); ++i) {
        if (mags[i] <= VISIBLE_MAG) {
            report.visible += 1;
        }
        i64 delta = mags[i] - report.median;
        if (delta < 0) {
            delta = -delta;
        }
        if (delta > OUTLIER_DELTA) {
            report.outliers += 1;
        }
    }
    for (int i = 0; i < KIND_COUNT; ++i) {
        report.counts[i] = registry.count_of(dom::kind_from_index(i));
    }
    return Status::Ok;
}

std::vector<std::string> run_report(const reg::Registry &registry,
                                    const std::vector<std::string> &tokens) {
    if (!tokens.empty()) {
        fail("SYNTAX");
    }
    Report report;
    if (evaluate(registry, report) == Status::Empty) {
        fail("EMPTY");
    }
    std::string head = "OK REPORT total=" + itos(report.total)
        + " stars=" + itos(report.counts[0]) + " planets=" + itos(report.counts[1])
        + " galaxies=" + itos(report.counts[2]) + " nebulas=" + itos(report.counts[3])
        + " clusters=" + itos(report.counts[4]);
    std::string stat = "STAT mag_mean_x100=" + itos(report.mean_x100)
        + " mag_median_x10=" + itos(report.median) + " p90_x10=" + itos(report.p90)
        + " visible=" + itos(report.visible)
        + " faint=" + itos(report.total - report.visible)
        + " outliers=" + itos(report.outliers);
    return {head, stat, "END REPORT"};
}

}  // namespace met
}  // namespace engine
