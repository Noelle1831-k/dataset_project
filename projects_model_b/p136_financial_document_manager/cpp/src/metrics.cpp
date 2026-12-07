#include "common.hpp"

namespace engine {
using namespace std;

Stats met_stats(vector<i64> values) {
    Stats stats;
    sort(values.begin(), values.end());
    stats.count = static_cast<i64>(values.size());
    if (values.empty()) {
        return stats;
    }
    for (i64 value : values) {
        stats.total += value;
    }
    stats.mean = stats.total / stats.count;
    i64 middle = stats.count / 2;
    if (stats.count % 2 == 1) {
        stats.median = values[static_cast<size_t>(middle)];
    } else {
        stats.median = (values[static_cast<size_t>(middle - 1)] +
                        values[static_cast<size_t>(middle)]) / 2;
    }
    i64 index = ((stats.count - 1) * 90) / 100;
    stats.p90 = values[static_cast<size_t>(index)];
    stats.max = values.back();
    return stats;
}

string met_document(const Document &doc) {
    return "DOC id=" + doc.doc_id + " category=" + doc.category +
           " amount=" + to_string(doc.amount) + " retention=" + to_string(doc.retention) +
           " security=" + to_string(doc.security) + " version=" + to_string(doc.version);
}

string met_row(const Document &doc) {
    return "ROW id=" + doc.doc_id + " category=" + doc.category +
           " amount=" + to_string(doc.amount) + " retention=" + to_string(doc.retention) +
           " security=" + to_string(doc.security) + " version=" + to_string(doc.version);
}

vector<string> met_report(i64 day, const vector<Document> &records, i64 top_k) {
    i64 active = 0;
    i64 due = 0;
    i64 expired = 0;
    vector<i64> live_amounts;
    for (const Document &doc : records) {
        DocState state = dom_state(doc, day);
        if (state == DocState::Expired) {
            expired += 1;
        } else {
            live_amounts.push_back(doc.amount);
            if (state == DocState::Due) {
                due += 1;
            } else {
                active += 1;
            }
        }
    }
    vector<string> lines;
    lines.push_back("REPORT day=" + to_string(day) +
                    " total=" + to_string(static_cast<i64>(records.size())) +
                    " active=" + to_string(active) + " due=" + to_string(due) +
                    " expired=" + to_string(expired));
    vector<CategoryTotal> ranking = srch_top(records, day, top_k);
    for (size_t index = 0; index < ranking.size(); ++index) {
        const CategoryTotal &entry = ranking[index];
        lines.push_back("CATEGORY rank=" + to_string(static_cast<i64>(index + 1)) +
                        " name=" + entry.name + " count=" + to_string(entry.count) +
                        " amount=" + to_string(entry.amount));
    }
    Stats stats = met_stats(live_amounts);
    lines.push_back("STAT count=" + to_string(stats.count) + " total=" + to_string(stats.total) +
                    " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median) +
                    " p90=" + to_string(stats.p90) + " max=" + to_string(stats.max));
    return lines;
}
}
