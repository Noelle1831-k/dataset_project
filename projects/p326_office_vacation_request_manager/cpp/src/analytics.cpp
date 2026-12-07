#include "app.hpp"

namespace app {

static int median_of(std::vector<int>& values) {
    if (values.empty()) {
        return 0;
    }
    std::size_t slot = (values.size() - 1) / 2;
    return values[slot];
}

static const char* busiest_kind(const int* counts) {
    const char* best = "NONE";
    int best_hits = 0;
    for (int kind = 0; kind < 3; kind += 1) {
        if (counts[kind] > best_hits) {
            best = kind_name(kind);
            best_hits = counts[kind];
        }
    }
    return best;
}

void cmd_stats(Store& st, const Tokens& tk, Lines& out) {
    if (tk.size() != 1) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int pending = st.count_status(ST_PENDING);
    int approved = st.count_status(ST_APPROVED);
    int rejected = st.count_status(ST_REJECTED);
    int used = 0;
    int urgent = 0;
    int kind_counts[3] = {0, 0, 0};
    std::vector<int> days;
    std::vector<std::string> names;
    for (std::size_t i = 0; i < st.requests.size(); i += 1) {
        const Request& row = st.requests[i];
        bool seen = false;
        for (std::size_t j = 0; j < names.size(); j += 1) {
            if (names[j] == row.emp) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            names.push_back(row.emp);
        }
        if (row.status == ST_PENDING) {
            if (row.priority >= 7) {
                urgent += 1;
            }
        } else if (row.status == ST_APPROVED) {
            used += row.days;
            days.push_back(row.days);
            kind_counts[row.kind] += 1;
        }
    }
    std::sort(days.begin(), days.end());
    int avg = 0;
    int median = 0;
    if (approved > 0) {
        avg = used / approved;
        median = median_of(days);
    }
    out.push_back("STATS " + std::to_string(static_cast<int>(st.requests.size())) + " " +
                  std::to_string(pending) + " " + std::to_string(approved) + " " +
                  std::to_string(rejected) + " " + std::to_string(used) + " " +
                  std::to_string(avg) + " " + std::to_string(median) + " " +
                  busiest_kind(kind_counts) + " " + std::to_string(static_cast<int>(names.size())) +
                  " " + std::to_string(urgent));
}

void cmd_window(Store& st, const Tokens& tk, Lines& out) {
    if (tk.size() != 3) {
        out.push_back("ERR SYNTAX");
        return;
    }
    int lo = 0;
    int hi = 0;
    if (!parse_int(tk[1], 1, 365, lo) || !parse_int(tk[2], 1, 365, hi) || lo > hi) {
        out.push_back("ERR ARG");
        return;
    }
    int buckets[367];
    for (int i = 0; i < 367; i += 1) {
        buckets[i] = 0;
    }
    int hits = 0;
    int covered = 0;
    for (std::size_t i = 0; i < st.requests.size(); i += 1) {
        const Request& row = st.requests[i];
        if (row.status != ST_APPROVED) {
            continue;
        }
        int first = row.start;
        int last = row.end_day();
        if (first > hi || last < lo) {
            continue;
        }
        if (first < lo) {
            first = lo;
        }
        if (last > hi) {
            last = hi;
        }
        hits += 1;
        covered += last - first + 1;
        for (int day = first; day <= last; day += 1) {
            buckets[day] += 1;
        }
    }
    int peak = 0;
    for (int day = lo; day <= hi; day += 1) {
        if (buckets[day] > peak) {
            peak = buckets[day];
        }
    }
    out.push_back("WINDOW " + std::to_string(lo) + " " + std::to_string(hi) + " " +
                  std::to_string(hits) + " " + std::to_string(covered) + " " +
                  std::to_string(peak));
}

}  // namespace app
