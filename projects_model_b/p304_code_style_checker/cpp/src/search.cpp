#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

set<string> filterKeys() {
    return {"id", "path", "lang", "grade", "status", "min_score", "max_score", "sort", "order", "limit"};
}

string upperText(string value) {
    for (char &ch : value) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return value;
}

string lowerText(string value) {
    for (char &ch : value) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return value;
}

int compareRows(const FileRecord &left, const FileRecord &right, const FilterSpec &spec) {
    int primary = 0;
    if (spec.sort == "score" || spec.sort == "lines") {
        i64 a = spec.sort == "score" ? left.score : left.lines;
        i64 b = spec.sort == "score" ? right.score : right.lines;
        primary = a < b ? -1 : a > b ? 1 : 0;
    } else {
        string a;
        string b;
        if (spec.sort == "id") {
            a = left.file_id;
            b = right.file_id;
        } else if (spec.sort == "path") {
            a = left.path;
            b = right.path;
        } else if (spec.sort == "lang") {
            a = left.lang;
            b = right.lang;
        } else {
            a = left.grade;
            b = right.grade;
        }
        primary = a < b ? -1 : a > b ? 1 : 0;
    }
    if (spec.order == "DESC") {
        primary = -primary;
    }
    if (primary != 0) {
        return primary;
    }
    if (left.path != right.path) {
        return left.path < right.path ? -1 : 1;
    }
    return left.file_id < right.file_id ? -1 : left.file_id > right.file_id ? 1 : 0;
}

}  // namespace

FilterSpec engine::srch_parse_filter(const vector<string> &tokens, string &error) {
    FilterSpec spec;
    PairResult parsed = lex_parse_pairs(tokens);
    if (!parsed.error.empty()) {
        error = parsed.error;
        return spec;
    }
    for (const Pair &pair : parsed.pairs) {
        if (filterKeys().count(pair.key) == 0) {
            error = "BAD_KEY";
            return spec;
        }
    }
    for (const Pair &pair : parsed.pairs) {
        if (pair.key == "id" || pair.key == "path" || pair.key == "lang") {
            DecodedText decoded = pair.key == "id" ? lex_decode_id(pair.value)
                                 : pair.key == "path" ? lex_decode_path(pair.value)
                                                      : lex_decode_lang(pair.value);
            if (!decoded.error.empty()) {
                error = decoded.error;
                return spec;
            }
            if (pair.key == "id") {
                spec.has_id = true;
                spec.id = decoded.value;
            } else if (pair.key == "path") {
                spec.has_path = true;
                spec.path = decoded.value;
            } else {
                spec.has_lang = true;
                spec.lang = decoded.value;
            }
        } else if (pair.key == "grade" || pair.key == "status"
                   || pair.key == "sort" || pair.key == "order") {
            string normalized = pair.key == "sort" ? lowerText(pair.value) : upperText(pair.value);
            bool allowed = false;
            if (pair.key == "grade") {
                allowed = normalized == "A" || normalized == "B" || normalized == "C"
                          || normalized == "D" || normalized == "F" || normalized == "-";
            } else if (pair.key == "status") {
                allowed = normalized == "PENDING" || normalized == "CLEAN"
                          || normalized == "REVIEW" || normalized == "BLOCK";
            } else if (pair.key == "sort") {
                allowed = normalized == "id" || normalized == "path" || normalized == "lang"
                          || normalized == "score" || normalized == "lines" || normalized == "grade";
            } else {
                allowed = normalized == "ASC" || normalized == "DESC";
            }
            if (!allowed) {
                error = "BAD_KEY";
                return spec;
            }
            if (pair.key == "grade") {
                spec.has_grade = true;
                spec.grade = normalized;
            } else if (pair.key == "status") {
                spec.has_status = true;
                spec.status = normalized;
            } else if (pair.key == "sort") {
                spec.sort = normalized;
            } else {
                spec.order = normalized;
            }
        } else if (pair.key == "limit") {
            DecodedInt decoded = lex_decode_int(pair.value, 1, 1000);
            if (!decoded.error.empty()) {
                error = decoded.error;
                return spec;
            }
            spec.limit = decoded.value;
        } else {
            DecodedInt decoded = lex_decode_int(pair.value, pair.key == "min_score" ? -1 : 0, 10000);
            if (!decoded.error.empty()) {
                error = decoded.error;
                return spec;
            }
            if (pair.key == "min_score") {
                spec.min_score = decoded.value;
            } else {
                spec.max_score = decoded.value;
            }
        }
    }
    if (spec.min_score > spec.max_score) {
        error = "BAD_RANGE";
    }
    return spec;
}

vector<string> engine::srch_filter(const Registry &registry, const vector<string> &tokens) {
    string error;
    FilterSpec spec = srch_parse_filter(vector<string>(tokens.begin() + 1, tokens.end()), error);
    if (!error.empty()) {
        return {"ERR " + error};
    }
    vector<FileRecord> rows;
    for (const FileRecord &record : registry.records()) {
        if (spec.has_id && record.file_id != spec.id) {
            continue;
        }
        if (spec.has_path && record.path != spec.path) {
            continue;
        }
        if (spec.has_lang && record.lang != spec.lang) {
            continue;
        }
        if (spec.has_grade && record.grade != spec.grade) {
            continue;
        }
        if (spec.has_status && record.status != spec.status) {
            continue;
        }
        if (record.score < spec.min_score || record.score > spec.max_score) {
            continue;
        }
        rows.push_back(record);
    }
    sort(rows.begin(), rows.end(), [&spec](const FileRecord &left, const FileRecord &right) {
        return compareRows(left, right, spec) < 0;
    });
    if (static_cast<i64>(rows.size()) > spec.limit) {
        rows.resize(static_cast<size_t>(spec.limit));
    }
    vector<string> lines = {"OK FILTER count=" + to_string(rows.size())};
    for (const FileRecord &record : rows) {
        lines.push_back("ROW id=" + record.file_id + " path=" + record.path
                        + " lang=" + record.lang + " lines=" + to_string(record.lines)
                        + " score=" + to_string(record.score) + " grade=" + record.grade
                        + " status=" + record.status + " audits=" + to_string(record.audits));
    }
    return lines;
}

vector<string> engine::srch_leaderboard(const Registry &registry, const vector<string> &tokens) {
    i64 limit = 5;
    bool seen_limit = false;
    bool has_lang = false;
    string lang;
    for (size_t index = 1; index < tokens.size(); ++index) {
        const string &token = tokens[index];
        if (token.find('=') != string::npos) {
            PairResult parsed = lex_parse_pairs({token});
            if (!parsed.error.empty() || !lex_pair_has(parsed, "lang")) {
                return {"ERR BAD_KEY"};
            }
            if (has_lang) {
                return {"ERR SYNTAX"};
            }
            DecodedText decoded = lex_decode_lang(lex_pair_get(parsed, "lang"));
            if (!decoded.error.empty()) {
                return {"ERR " + decoded.error};
            }
            lang = decoded.value;
            has_lang = true;
        } else {
            if (seen_limit) {
                return {"ERR SYNTAX"};
            }
            DecodedInt decoded = lex_decode_int(token, 1, 50);
            if (!decoded.error.empty()) {
                return {"ERR " + decoded.error};
            }
            limit = decoded.value;
            seen_limit = true;
        }
    }
    vector<FileRecord> rows = registry.audited();
    if (has_lang) {
        vector<FileRecord> selected;
        for (const FileRecord &record : rows) {
            if (record.lang == lang) {
                selected.push_back(record);
            }
        }
        rows = selected;
    }
    sort(rows.begin(), rows.end(), [](const FileRecord &left, const FileRecord &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.path != right.path) {
            return left.path < right.path;
        }
        return left.file_id < right.file_id;
    });
    if (static_cast<i64>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    vector<string> lines = {"OK LEADERBOARD count=" + to_string(rows.size())};
    for (size_t index = 0; index < rows.size(); ++index) {
        const FileRecord &record = rows[index];
        lines.push_back("RANK pos=" + to_string(index + 1) + " id=" + record.file_id
                        + " score=" + to_string(record.score) + " path=" + record.path
                        + " grade=" + record.grade);
    }
    return lines;
}
