#include "app.hpp"

namespace analytics {

static int speedOf(const std::string &mode) {
    if (mode == "walk") {
        return 80;
    }
    if (mode == "bike") {
        return 250;
    }
    if (mode == "drive") {
        return 600;
    }
    return 400;
}

static int delayBpOf(const std::string &mode) {
    if (mode == "walk") {
        return 0;
    }
    if (mode == "bike") {
        return 25;
    }
    if (mode == "drive") {
        return 60;
    }
    return 45;
}

static int waitBaseOf(const std::string &mode) {
    if (mode == "drive") {
        return 1;
    }
    if (mode == "transit") {
        return 5;
    }
    return 0;
}

int estimate(const std::string &mode, int dist, int start, int traffic) {
    int speed = speedOf(mode);
    int base = (dist + speed - 1) / speed;
    int delaybp = traffic * delayBpOf(mode);
    int travel = (base * (10000 + delaybp) + 9999) / 10000;
    int wait = waitBaseOf(mode);
    if (mode == "transit") {
        wait = 5 + start % 6;
    }
    return travel + wait;
}

bool hasDelay(const Record &rec) {
    return rec.actual >= 0;
}

int delayOf(const Record &rec) {
    return rec.actual - rec.dur;
}

Stats collectStats(const std::vector<Record> &records) {
    Stats out;
    out.n = static_cast<int>(records.size());
    out.total = 0;
    out.mean = 0;
    out.median = 0;
    out.maxv = 0;
    out.onTime = 0;
    out.delayed = 0;
    for (std::size_t i = 0; i < records.size(); i += 1) {
        const Record &rec = records[i];
        out.total += rec.dur;
        if (!hasDelay(rec)) {
            continue;
        }
        if (delayOf(rec) <= 5) {
            out.onTime += 1;
        } else {
            out.delayed += 1;
        }
    }
    if (out.n == 0) {
        return out;
    }
    std::vector<int> durs;
    for (std::size_t i = 0; i < records.size(); i += 1) {
        durs.push_back(records[i].dur);
    }
    std::sort(durs.begin(), durs.end());
    out.mean = out.total / out.n;
    out.median = durs[(out.n - 1) / 2];
    out.maxv = durs[records.size() - 1];
    return out;
}

std::string formatStats(const std::vector<Record> &records) {
    Stats s = collectStats(records);
    char buf[128];
    std::snprintf(buf, sizeof(buf), "STATS %d %d %d %d %d %d %d",
                  s.n, s.total, s.mean, s.median, s.maxv, s.onTime, s.delayed);
    return std::string(buf);
}

}
