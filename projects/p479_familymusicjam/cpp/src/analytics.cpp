#include "app.hpp"

using namespace std;
using namespace jam;

namespace jam {

int lowerMedian(vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    int idx = (int)(values.size() - 1) / 2;
    return values[idx];
}

Stats computeStats(const vector<Track> &rows) {
    Stats st;
    st.count = (int)rows.size();
    st.totalDuration = 0;
    st.totalScore = 0;
    st.meanTempo = 0;
    st.medianDuration = 0;
    st.minTempo = 0;
    st.maxTempo = 0;
    st.muted = 0;
    st.instruments = 0;
    long long tempoSum = 0;
    vector<int> durations;
    bool hasTempo = false;
    vector<string> seen;
    for (size_t i = 0; i < rows.size(); i++) {
        const Track &track = rows[i];
        st.totalDuration += track.duration;
        st.totalScore += trackScore(track);
        tempoSum += track.tempo;
        durations.push_back(track.duration);
        if (track.muted == 1) {
            st.muted++;
        }
        if (!hasTempo) {
            st.minTempo = track.tempo;
            st.maxTempo = track.tempo;
            hasTempo = true;
        } else {
            if (track.tempo < st.minTempo) {
                st.minTempo = track.tempo;
            }
            if (track.tempo > st.maxTempo) {
                st.maxTempo = track.tempo;
            }
        }
        bool known = false;
        for (size_t k = 0; k < seen.size(); k++) {
            if (seen[k] == track.instrument) {
                known = true;
                break;
            }
        }
        if (!known) {
            seen.push_back(track.instrument);
        }
    }
    st.instruments = (int)seen.size();
    st.medianDuration = lowerMedian(durations);
    if (st.count > 0) {
        st.meanTempo = (int)(tempoSum / st.count);
    }
    return st;
}

string formatStats(const Stats &st) {
    return "STATS count=" + to_string(st.count) + " total_duration=" +
           to_string(st.totalDuration) + " mean_tempo=" + to_string(st.meanTempo) +
           " median_duration=" + to_string(st.medianDuration) + " min_tempo=" +
           to_string(st.minTempo) + " max_tempo=" + to_string(st.maxTempo) +
           " muted=" + to_string(st.muted) + " instruments=" + to_string(st.instruments) +
           " total_score=" + to_string(st.totalScore);
}

vector<string> doStats(const Store &store, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        return {string("ERR ") + ERR_SYNTAX};
    }
    vector<Track> rows = store.all();
    return {formatStats(computeStats(rows))};
}

}  // namespace jam
