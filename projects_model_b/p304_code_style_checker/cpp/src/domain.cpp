#include "common.hpp"

using namespace std;
using namespace engine;

FileRecord engine::dom_make_record(const string &id, const string &path,
                                   const string &lang, i64 lines) {
    FileRecord record;
    record.file_id = id;
    record.path = path;
    record.lang = lang;
    record.lines = lines;
    return record;
}

FileRecord engine::dom_clone(const FileRecord &record) {
    FileRecord copy = record;
    return copy;
}

string engine::dom_grade_for(i64 score) {
    if (score >= 9300) {
        return "A";
    }
    if (score >= 8500) {
        return "B";
    }
    if (score >= 7500) {
        return "C";
    }
    if (score >= 6000) {
        return "D";
    }
    return "F";
}

string engine::dom_status_for(i64 score, i64 indent, i64 naming, i64 unused, i64 docs) {
    if (indent == 0 && naming == 0 && unused == 0 && docs == 0) {
        return "CLEAN";
    }
    if (score < 7000) {
        return "BLOCK";
    }
    return "REVIEW";
}

void engine::dom_apply_audit(FileRecord &record, const vector<i64> &counts) {
    record.indent = counts[0];
    record.naming = counts[1];
    record.unused = counts[2];
    record.docs = counts[3];
    i64 weighted = record.indent * 12 + record.naming * 18
                 + record.unused * 25 + record.docs * 30;
    i64 penalty = min<i64>(10000, (weighted * 100) / record.lines);
    record.score = 10000 - penalty;
    record.grade = dom_grade_for(record.score);
    record.status = dom_status_for(record.score, record.indent, record.naming,
                                   record.unused, record.docs);
    record.audits += 1;
}
