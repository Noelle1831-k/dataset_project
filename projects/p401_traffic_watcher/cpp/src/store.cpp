#include "app.hpp"

using namespace std;

const int MAX_SEGMENTS = 128;

Segment::Segment()
    : lanes(1), length(10), speed(10), volume(0), occupancy(0),
      incidents(0), score(0), status("FREE"), delay(0) {
}

Segment::Segment(const string &id, const string &label, int lane_count,
                 int length_m, int speed_kmh)
    : sid(id), name(label), lanes(lane_count), length(length_m),
      speed(speed_kmh), volume(0), occupancy(0), incidents(0), score(0),
      status("FREE"), delay(0) {
}

string score_status(int score) {
    if (score < 2500) {
        return "FREE";
    }
    if (score < 5000) {
        return "MODERATE";
    }
    if (score < 7500) {
        return "HEAVY";
    }
    return "SEVERE";
}

int compute_score(int lanes, int volume, int occupancy, int incidents) {
    int capacity = lanes * 1800;
    int flow = (volume * 10000) / capacity;
    if (flow > 10000) {
        flow = 10000;
    }
    int base = (2 * flow + 3 * occupancy) / 5;
    int score = base + incidents * 500;
    if (score > 10000) {
        score = 10000;
    }
    return score;
}

int compute_delay(int length_m, int speed_kmh, int score) {
    long long numerator = static_cast<long long>(length_m) * 36 * score;
    long long denominator = static_cast<long long>(speed_kmh) * 100000;
    return static_cast<int>(numerator / denominator);
}

void Segment::refresh() {
    score = compute_score(lanes, volume, occupancy, incidents);
    status = score_status(score);
    delay = compute_delay(length, speed, score);
}

int Store::count() const {
    return static_cast<int>(segments.size());
}

bool Store::has(const string &sid) const {
    return segments.find(sid) != segments.end();
}

Segment *Store::get(const string &sid) {
    map<string, Segment>::iterator it = segments.find(sid);
    if (it == segments.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::add(const Segment &segment) {
    if (count() >= MAX_SEGMENTS) {
        return false;
    }
    segments[segment.sid] = segment;
    return true;
}

bool Store::remove(const string &sid) {
    map<string, Segment>::iterator it = segments.find(sid);
    if (it == segments.end()) {
        return false;
    }
    segments.erase(it);
    return true;
}

vector<Segment> Store::all_segments() const {
    vector<Segment> result;
    for (map<string, Segment>::const_iterator it = segments.begin();
         it != segments.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

vector<Segment> Store::snapshot() const {
    return all_segments();
}

void Store::restore(const vector<Segment> &snapshot) {
    segments.clear();
    for (const Segment &segment : snapshot) {
        segments[segment.sid] = segment;
    }
}
