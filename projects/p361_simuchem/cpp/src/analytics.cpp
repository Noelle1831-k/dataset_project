#include "app.hpp"

long long medianOf(const vector<long long> &values) {
    int n = (int)values.size();
    if (n == 0) {
        return 0;
    }
    vector<long long> ordered = values;
    sort(ordered.begin(), ordered.end());
    if (n % 2 == 1) {
        return ordered[n / 2];
    }
    return ordered[n / 2 - 1];
}

Stats collectStats(Store &st) {
    Stats stats;
    stats.count = (int)st.runs.size();
    stats.rateSum = 0;
    stats.absDeltaSum = 0;
    stats.activationSum = 0;
    vector<long long> rates;
    for (size_t i = 0; i < st.runs.size(); i += 1) {
        const RunRecord &rec = st.runs[i];
        stats.rateSum += (long long)rec.rate;
        long long delta = (long long)rec.deltaE;
        if (delta < 0) {
            stats.absDeltaSum += -delta;
        } else {
            stats.absDeltaSum += delta;
        }
        stats.activationSum += (long long)rec.activation;
        rates.push_back((long long)rec.rate);
    }
    if (stats.count > 0) {
        stats.meanRate = stats.rateSum / stats.count;
        stats.meanActivation = stats.activationSum / stats.count;
        stats.maxRate = st.runs[0].rate;
        stats.minRate = st.runs[0].rate;
        stats.maxActivation = st.runs[0].activation;
        stats.minActivation = st.runs[0].activation;
        for (size_t i = 1; i < st.runs.size(); i += 1) {
            if (st.runs[i].rate > stats.maxRate) {
                stats.maxRate = st.runs[i].rate;
            }
            if (st.runs[i].rate < stats.minRate) {
                stats.minRate = st.runs[i].rate;
            }
            if (st.runs[i].activation > stats.maxActivation) {
                stats.maxActivation = st.runs[i].activation;
            }
            if (st.runs[i].activation < stats.minActivation) {
                stats.minActivation = st.runs[i].activation;
            }
        }
        stats.firstId = st.runs.front().runId;
        stats.lastId = st.runs.back().runId;
    } else {
        stats.meanRate = 0;
        stats.meanActivation = 0;
        stats.maxRate = 0;
        stats.minRate = 0;
        stats.maxActivation = 0;
        stats.minActivation = 0;
        stats.firstId = 0;
        stats.lastId = 0;
    }
    stats.medianRate = medianOf(rates);
    countByVerdict(st, stats.exergic, stats.endergic, stats.neutral);
    return stats;
}

void formatStats(const Stats &stats, vector<string> &out) {
    char buf[256];
    out.push_back("STATS " + to_string(stats.count));
    out.push_back("ID " + to_string(stats.firstId) + " " + to_string(stats.lastId));
    out.push_back("SUM " + to_string(stats.rateSum) + " " + to_string(stats.absDeltaSum) +
                  " " + to_string(stats.activationSum));
    out.push_back("MEAN " + to_string(stats.meanRate) + " " + to_string(stats.meanActivation));
    out.push_back("MEDIAN " + to_string(stats.medianRate));
    out.push_back("MAX " + to_string(stats.maxRate) + " " + to_string(stats.maxActivation));
    out.push_back("MIN " + to_string(stats.minRate) + " " + to_string(stats.minActivation));
    snprintf(buf, sizeof(buf), "VERD %d %d %d", stats.exergic, stats.endergic, stats.neutral);
    out.push_back(string(buf));
}

string formatRun(const RunRecord &rec) {
    char buf[256];
    snprintf(buf, sizeof(buf), "RUN %d %s %s %d %d %d %d %s",
             rec.runId, rec.reactant.c_str(), rec.catalyst.c_str(),
             rec.deltaE, rec.activation, rec.rate, rec.yieldPct, rec.verdict.c_str());
    return string(buf);
}
