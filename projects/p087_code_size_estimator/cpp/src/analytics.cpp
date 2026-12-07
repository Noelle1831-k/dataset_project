#include "app.hpp"

using namespace std;

namespace cse {

Summary compute_stats(const vector<Entry> &entries) {
    Summary summary = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    summary.files = static_cast<int>(entries.size());
    vector<int> codes;
    for (const Entry &entry : entries) {
        int code = code_lines(entry);
        summary.loc += entry.loc;
        summary.code += code;
        summary.blank += entry.blank;
        summary.comment += entry.comment;
        summary.cplx += entry.cplx;
        codes.push_back(code);
    }
    if (summary.files == 0) {
        return summary;
    }
    summary.mean = summary.code / summary.files;
    sort(codes.begin(), codes.end());
    summary.median = codes[(summary.files - 1) / 2];
    summary.maximum = codes[summary.files - 1];
    for (int code : codes) {
        if (code > summary.mean) {
            summary.outliers += 1;
        }
    }
    return summary;
}

string format_stats(const Summary &summary) {
    vector<pair<string, int>> fields = {
        {"files", summary.files},
        {"loc", summary.loc},
        {"code", summary.code},
        {"blank", summary.blank},
        {"comment", summary.comment},
        {"cplx", summary.cplx},
        {"mean", summary.mean},
        {"median", summary.median},
        {"max", summary.maximum},
        {"outliers", summary.outliers},
    };
    string line = "OK STATS";
    for (const auto &field : fields) {
        line += " " + field.first + "=" + to_string(field.second);
    }
    return line;
}

}  // namespace cse
