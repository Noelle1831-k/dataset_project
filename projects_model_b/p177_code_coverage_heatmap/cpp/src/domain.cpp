#include "../src/common.hpp"

using namespace std;
using namespace engine;

i64 engine::coverage_bps(i64 covered, i64 total) {
    if (total <= 0) {
        return 0;
    }
    return covered * BPS_SCALE / total;
}

string engine::heat_for(i64 bps) {
    if (bps < CRITICAL_BELOW) {
        return HEAT_CRITICAL;
    }
    if (bps < LOW_BELOW) {
        return HEAT_LOW;
    }
    if (bps < MODERATE_BELOW) {
        return HEAT_MODERATE;
    }
    return HEAT_HIGH;
}

optional<FileRecord> engine::build_record(const string &file_id,
                                          const string &path,
                                          i64 total, i64 covered) {
    if (file_id.empty() || path.empty() || total < 1 || total > MAX_TOTAL) {
        return nullopt;
    }
    if (covered < 0 || covered > total) {
        return nullopt;
    }
    FileRecord record;
    record.file_id = file_id;
    record.path = path;
    record.total = total;
    record.covered = covered;
    record.bps = coverage_bps(covered, total);
    record.heat = heat_for(record.bps);
    return record;
}

optional<FileRecord> engine::replace_measurements(const FileRecord &record,
                                                  i64 total, i64 covered) {
    return build_record(record.file_id, record.path, total, covered);
}

bool engine::is_valid_record(const FileRecord &record) {
    if (record.file_id.empty() || record.path.empty()) {
        return false;
    }
    if (record.total < 1 || record.covered < 0 || record.covered > record.total) {
        return false;
    }
    i64 expected = coverage_bps(record.covered, record.total);
    return record.bps == expected && record.heat == heat_for(expected);
}
