#include "app.hpp"

using namespace std;

long long truncDiv(long long num, long long den) {
    if (den == 0) {
        return 0;
    }
    if (num < 0) {
        return -((-num) / den);
    }
    return num / den;
}

long long medianOf(vector<long long> &points) {
    long long n = (long long)points.size();
    if (n == 0) {
        return 0;
    }
    long long mid = n / 2;
    if (n % 2 == 1) {
        return points[(size_t)mid];
    }
    return truncDiv(points[(size_t)(mid - 1)] + points[(size_t)mid], 2);
}

string gradeOf(long long eval, long long count) {
    if (count == 0) {
        return "N";
    }
    if (eval >= 500) {
        return "S";
    }
    if (eval >= 300) {
        return "A";
    }
    if (eval >= 100) {
        return "B";
    }
    if (eval >= 0) {
        return "C";
    }
    return "D";
}

Agg aggregate(const Store &st) {
    Agg agg;
    agg.count = storeCount(st);
    agg.sum = 0;
    agg.risk = 0;
    agg.low = 0;
    agg.high = 0;
    bool first = true;
    vector<long long> points;
    for (const Play &play : st.plays) {
        long long value = play.points;
        points.push_back(value);
        agg.sum += value;
        agg.risk += play.risk;
        if (first) {
            agg.low = value;
            agg.high = value;
            first = false;
            continue;
        }
        if (value < agg.low) {
            agg.low = value;
        }
        if (value > agg.high) {
            agg.high = value;
        }
    }
    sort(points.begin(), points.end());
    agg.mean = agg.count > 0 ? truncDiv(agg.sum, agg.count) : 0;
    agg.median = medianOf(points);
    agg.eval = agg.sum * 5 - agg.risk * 2 + agg.count * 10;
    agg.grade = gradeOf(agg.eval, agg.count);
    return agg;
}

vector<string> doStats(const Store &st) {
    vector<string> lines;
    Agg agg = aggregate(st);
    lines.push_back("ST " + to_string(agg.count) + " " + to_string(agg.sum)
                    + " " + to_string(agg.mean) + " " + to_string(agg.median)
                    + " " + to_string(agg.low) + " " + to_string(agg.high)
                    + " " + to_string(agg.risk) + " " + to_string(agg.eval)
                    + " " + agg.grade);
    lines.push_back("CFG " + st.name + " " + to_string(st.target) + " "
                    + to_string(st.maxTurns) + " " + to_string(st.turnSeq)
                    + " " + to_string(storeFreeSlots(st)));
    return lines;
}
