#include "app.hpp"

Segment::Segment() : length(1), capacity(1) {
    for (int i = 0; i < OBS_HOURS; i += 1) {
        obsCnt[i] = 0;
        obsSum[i] = 0;
    }
}

Segment::Segment(const std::string &id, const std::string &src,
                 const std::string &dst, int len, int cap)
    : sid(id), from(src), to(dst), length(len), capacity(cap) {
    for (int i = 0; i < OBS_HOURS; i += 1) {
        obsCnt[i] = 0;
        obsSum[i] = 0;
    }
}

void Segment::addObservation(int hour, int flow) {
    obsCnt[hour] += 1;
    obsSum[hour] += flow;
}

Store::Store() : obsTotal(0), incTotal(0) {}

int Store::size() const {
    return static_cast<int>(segments.size());
}

bool Store::full() const {
    return size() >= MAX_SEGMENTS;
}

bool Store::has(const std::string &sid) const {
    return segments.find(sid) != segments.end();
}

Segment *Store::get(const std::string &sid) {
    std::map<std::string, Segment>::iterator it = segments.find(sid);
    if (it == segments.end()) {
        return nullptr;
    }
    return &it->second;
}

const Segment *Store::get(const std::string &sid) const {
    std::map<std::string, Segment>::const_iterator it = segments.find(sid);
    if (it == segments.end()) {
        return nullptr;
    }
    return &it->second;
}

void Store::insert(const Segment &segment) {
    segments[segment.sid] = segment;
}

std::vector<std::string> Store::ids() const {
    std::vector<std::string> result;
    std::map<std::string, Segment>::const_iterator it = segments.begin();
    while (it != segments.end()) {
        result.push_back(it->first);
        ++it;
    }
    return result;
}

std::vector<Segment> Store::allSegments() const {
    std::vector<Segment> result;
    for (std::map<std::string, Segment>::const_iterator it = segments.begin();
         it != segments.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

std::vector<Segment> Store::outgoing(const std::string &node) const {
    std::vector<Segment> result;
    for (std::map<std::string, Segment>::const_iterator it = segments.begin();
         it != segments.end(); ++it) {
        if (it->second.from == node) {
            result.push_back(it->second);
        }
    }
    return result;
}
