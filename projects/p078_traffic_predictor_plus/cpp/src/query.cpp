#include "app.hpp"

int hourAverage(const Segment &segment, int hour) {
    int count = segment.obsCnt[hour];
    if (count <= 0) {
        return 0;
    }
    return segment.obsSum[hour] / count;
}

int incidentPenalty(const Segment &segment, int hour) {
    int penalty = 0;
    for (std::size_t i = 0; i < segment.incidents.size(); i += 1) {
        const Incident &entry = segment.incidents[i];
        if (entry.hour > hour) {
            continue;
        }
        int distance = hour - entry.hour;
        if (distance > INCIDENT_WINDOW) {
            continue;
        }
        int value = entry.severity * 400 - distance * 80;
        if (value > 0) {
            penalty += value;
        }
    }
    return penalty;
}

int predictScore(const Segment &segment, int hour) {
    int average = hourAverage(segment, hour);
    int base = (average * 10000) / segment.capacity;
    if (base > 15000) {
        base = 15000;
    }
    int trend = 0;
    if (hour > 0 && segment.obsCnt[hour - 1] > 0) {
        int previous = hourAverage(segment, hour - 1);
        int delta = average - previous;
        if (delta >= 0) {
            trend = (delta * 3000) / segment.capacity;
        } else {
            int magnitude = ((-delta) * 3000) / segment.capacity;
            trend = -magnitude;
        }
    }
    int score = base + trend + incidentPenalty(segment, hour);
    if (score < 0) {
        score = 0;
    }
    if (score > MAX_SCORE) {
        score = MAX_SCORE;
    }
    return score;
}

int travelCost(const Segment &segment, int hour) {
    long long raw = static_cast<long long>(segment.length) *
                    static_cast<long long>(1000 + predictScore(segment, hour));
    long long cost = raw / 1000;
    if (cost < 1) {
        cost = 1;
    }
    return static_cast<int>(cost);
}

bool shortestPath(const Store &store, const std::string &source,
                  const std::string &target, int hour, long long &cost,
                  int &hops, std::vector<std::string> &path) {
    path.clear();
    if (source == target) {
        cost = 0;
        hops = 0;
        path.push_back(source);
        return true;
    }
    typedef std::pair<long long, int> Dist;
    typedef std::pair<Dist, std::string> Node;
    std::map<std::string, Dist> labels;
    std::map<std::string, std::string> parent;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node> > queue;
    labels[source] = Dist(0, 0);
    parent[source] = "";
    queue.push(Node(Dist(0, 0), source));
    while (!queue.empty()) {
        Node top = queue.top();
        queue.pop();
        long long curCost = top.first.first;
        int curHops = top.first.second;
        std::string node = top.second;
        std::map<std::string, Dist>::iterator found = labels.find(node);
        if (found == labels.end()) {
            continue;
        }
        if (found->second.first != curCost || found->second.second != curHops) {
            continue;
        }
        if (node == target) {
            break;
        }
        std::vector<Segment> options = store.outgoing(node);
        for (std::size_t i = 0; i < options.size(); i += 1) {
            const Segment &segment = options[i];
            long long ncost = curCost + static_cast<long long>(travelCost(segment, hour));
            int nhops = curHops + 1;
            std::map<std::string, Dist>::iterator old = labels.find(segment.to);
            bool improve = old == labels.end() || ncost < old->second.first ||
                           (ncost == old->second.first && nhops < old->second.second);
            if (!improve) {
                continue;
            }
            labels[segment.to] = Dist(ncost, nhops);
            parent[segment.to] = node;
            queue.push(Node(Dist(ncost, nhops), segment.to));
        }
    }
    std::map<std::string, Dist>::iterator final = labels.find(target);
    if (final == labels.end()) {
        return false;
    }
    cost = final->second.first;
    hops = final->second.second;
    std::string cursor = target;
    while (true) {
        path.push_back(cursor);
        if (cursor == source) {
            break;
        }
        cursor = parent[cursor];
    }
    std::reverse(path.begin(), path.end());
    return true;
}
