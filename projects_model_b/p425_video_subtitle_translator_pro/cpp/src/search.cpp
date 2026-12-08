#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

Result fail_filter(const string &code) {
    return {false, {"ERR " + code}};
}

bool id_less(const Job &left, const Job &right) {
    return left.id < right.id;
}

} // namespace

SearchEngine::SearchEngine(Registry &registry) : registry_(registry) {
}

Result SearchEngine::filter_jobs(const Parsed &parsed) {
    if (reject_extra(parsed, {"lang", "status", "min", "max", "sort", "order", "limit"})) {
        return fail_filter("ARG");
    }
    string lang;
    bool has_lang = parsed.args.count("lang") != 0;
    if (has_lang && !parse_lang(parsed.args.at("lang"), lang)) {
        return fail_filter("ARG");
    }
    string status;
    bool has_status = parsed.args.count("status") != 0;
    if (has_status) {
        status = parsed.args.at("status");
        if (!valid_status(status)) {
            return fail_filter("ARG");
        }
    }
    i64 low = 0;
    i64 high = 10000;
    const string low_text = parsed.args.count("min") == 0 ? "0" : parsed.args.at("min");
    const string high_text = parsed.args.count("max") == 0 ? "10000" : parsed.args.at("max");
    if (!parse_uint(low_text, 10000, low) || !parse_uint(high_text, 10000, high) ||
        low > high) {
        return fail_filter("ARG");
    }
    const string sort_key = parsed.args.count("sort") == 0 ? "id" : parsed.args.at("sort");
    if (sort_key != "id" && sort_key != "quality" && sort_key != "progress" &&
        sort_key != "chars" && sort_key != "score") {
        return fail_filter("ARG");
    }
    const string order = parsed.args.count("order") == 0 ? "asc" : parsed.args.at("order");
    if (order != "asc" && order != "desc") {
        return fail_filter("ARG");
    }
    i64 limit = 100;
    const string limit_text = parsed.args.count("limit") == 0 ? "100" : parsed.args.at("limit");
    if (!parse_uint(limit_text, 100, limit)) {
        return fail_filter("ARG");
    }

    vector<Job> selected;
    for (const Job &job : registry_.values()) {
        if (has_lang && job.lang != lang) {
            continue;
        }
        if (has_status && job.status != status) {
            continue;
        }
        if (job.quality < low || job.quality > high) {
            continue;
        }
        selected.push_back(job);
    }

    if (sort_key == "id") {
        sort(selected.begin(), selected.end(), [&order](const Job &left, const Job &right) {
            return order == "desc" ? id_less(right, left) : id_less(left, right);
        });
    } else {
        auto value_of = [&sort_key](const Job &job) {
            if (sort_key == "quality") {
                return job.quality;
            }
            if (sort_key == "progress") {
                return job.translated;
            }
            if (sort_key == "chars") {
                return job.chars;
            }
            return score_of(job);
        };
        sort(selected.begin(), selected.end(), [&order, &value_of](const Job &left, const Job &right) {
            const i64 a = value_of(left);
            const i64 b = value_of(right);
            if (a != b) {
                return order == "desc" ? a > b : a < b;
            }
            return left.id < right.id;
        });
    }

    const size_t matched = selected.size();
    const size_t shown_count = min(selected.size(), static_cast<size_t>(limit));
    vector<string> lines;
    for (size_t index = 0; index < shown_count; ++index) {
        lines.push_back(format_job(selected[index]));
    }
    lines.push_back("COUNT matched=" + to_string(matched) + " shown=" + to_string(shown_count));
    return {true, lines};
}
