#include "app.hpp"

namespace mutations {

std::string handleAdd(Store &data, History &hist, const std::vector<std::string> &toks) {
    if (toks.size() != 6) {
        return "ERR ARGS";
    }
    std::string rid;
    std::string mode;
    std::string code;
    int dist = 0;
    int start = 0;
    int traffic = 0;
    if (!parser::parseId(toks[1], rid, code)) {
        return "ERR " + code;
    }
    if (!parser::parseMode(toks[2], mode, code)) {
        return "ERR " + code;
    }
    if (!parser::parseInt(toks[3], 1, 200000, dist, code)) {
        return "ERR " + code;
    }
    if (!parser::parseInt(toks[4], 0, 1439, start, code)) {
        return "ERR " + code;
    }
    if (!parser::parseInt(toks[5], 0, 100, traffic, code)) {
        return "ERR " + code;
    }
    if (data.has(rid)) {
        return "ERR DUP";
    }
    int dur = analytics::estimate(mode, dist, start, traffic);
    Record rec;
    rec.id = rid;
    rec.mode = mode;
    rec.dist = dist;
    rec.start = start;
    rec.traffic = traffic;
    rec.dur = dur;
    rec.actual = -1;
    if (!data.insert(rec)) {
        return "ERR STATE";
    }
    hist.recordAdd(rid);
    return "OK " + rid + " " + std::to_string(dur);
}

std::string handleUpd(Store &data, History &hist, const std::vector<std::string> &toks) {
    if (toks.size() != 4) {
        return "ERR ARGS";
    }
    std::string rid;
    std::string code;
    int dist = 0;
    int traffic = 0;
    if (!parser::parseId(toks[1], rid, code)) {
        return "ERR " + code;
    }
    if (!parser::parseInt(toks[2], 1, 200000, dist, code)) {
        return "ERR " + code;
    }
    if (!parser::parseInt(toks[3], 0, 100, traffic, code)) {
        return "ERR " + code;
    }
    Record *rec = data.get(rid);
    if (rec == nullptr) {
        return "ERR NOENT";
    }
    Record prev = *rec;
    rec->dist = dist;
    rec->traffic = traffic;
    rec->dur = analytics::estimate(rec->mode, dist, rec->start, traffic);
    rec->actual = -1;
    hist.recordUpdate(prev);
    return "OK " + rid + " " + std::to_string(rec->dur);
}

std::string handleDel(Store &data, History &hist, const std::vector<std::string> &toks) {
    if (toks.size() != 2) {
        return "ERR ARGS";
    }
    std::string rid;
    std::string code;
    if (!parser::parseId(toks[1], rid, code)) {
        return "ERR " + code;
    }
    Record *rec = data.get(rid);
    if (rec == nullptr) {
        return "ERR NOENT";
    }
    hist.recordDelete(*rec);
    data.remove(rid);
    return "OK " + rid;
}

std::string handleDone(Store &data, History &hist, const std::vector<std::string> &toks) {
    if (toks.size() != 3) {
        return "ERR ARGS";
    }
    std::string rid;
    std::string code;
    int actual = 0;
    if (!parser::parseId(toks[1], rid, code)) {
        return "ERR " + code;
    }
    if (!parser::parseInt(toks[2], 0, 100000, actual, code)) {
        return "ERR " + code;
    }
    Record *rec = data.get(rid);
    if (rec == nullptr) {
        return "ERR NOENT";
    }
    int prev = rec->actual;
    rec->actual = actual;
    hist.recordDone(rid, prev);
    return "OK " + rid + " " + std::to_string(actual - rec->dur);
}

}
