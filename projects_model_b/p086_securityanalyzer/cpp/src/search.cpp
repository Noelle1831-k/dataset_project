#include "common.hpp"

namespace engine {

namespace {

bool row_less(const Finding &left, const Finding &right) {
    if (left.cvss != right.cvss) {
        return left.cvss > right.cvss;
    }
    i64 lw = weight_of(left.sev);
    i64 rw = weight_of(right.sev);
    if (lw != rw) {
        return lw > rw;
    }
    if (left.cve != right.cve) {
        return left.cve < right.cve;
    }
    return left.asset_id < right.asset_id;
}

}  // namespace

vector<Finding> collect_rows(const Registry &registry) {
    vector<Finding> rows;
    for (const auto &pair : registry.assets) {
        for (const auto &entry : pair.second.findings) {
            rows.push_back(entry.second);
        }
    }
    return rows;
}

vector<Finding> filter_rows(const Registry &registry, const Query &query) {
    vector<Finding> rows;
    vector<Finding> all = collect_rows(registry);
    for (std::size_t i = 0; i < all.size(); ++i) {
        const Finding &row = all[i];
        if (!query.sev.empty() && row.sev != query.sev) {
            continue;
        }
        if (!query.asset_id.empty() && row.asset_id != query.asset_id) {
            continue;
        }
        if (query.status == 0 && !row.open) {
            continue;
        }
        if (query.status == 1 && row.open) {
            continue;
        }
        if (query.has_cvss && row.cvss < query.cvss_min) {
            continue;
        }
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), row_less);
    return rows;
}

vector<Ranked> leaderboard(const Registry &registry, i64 limit) {
    vector<Ranked> ranked;
    for (const auto &pair : registry.assets) {
        Ranked entry;
        entry.asset = &pair.second;
        entry.risk = pair.second.risk();
        entry.open = static_cast<i64>(pair.second.open_rows().size());
        ranked.push_back(entry);
    }
    std::sort(ranked.begin(), ranked.end(), [](const Ranked &left, const Ranked &right) {
        if (left.risk != right.risk) {
            return left.risk > right.risk;
        }
        if (left.open != right.open) {
            return left.open > right.open;
        }
        return left.asset->id < right.asset->id;
    });
    if (static_cast<i64>(ranked.size()) > limit) {
        ranked.resize(static_cast<std::size_t>(limit));
    }
    return ranked;
}

void row_totals(const vector<Finding> &rows, i64 &open_count, i64 &risk_sum) {
    open_count = 0;
    risk_sum = 0;
    for (const Finding &row : rows) {
        risk_sum += row.risk();
        if (row.open) {
            ++open_count;
        }
    }
}

}  // namespace engine
