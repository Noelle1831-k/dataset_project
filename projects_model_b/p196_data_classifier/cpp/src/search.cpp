#include "common.hpp"

using namespace std;
using namespace engine;

static vector<Sample> filter_by_label(const vector<Sample> &samples,
                                      const string &label) {
    vector<Sample> members;
    for (const Sample &item : samples) {
        if (item.label == label) {
            members.push_back(item);
        }
    }
    return members;
}

pair<string, i64> engine::nearest_centroid(const Model &model, i64 x, i64 y) {
    pair<string, i64> best;
    bool first = true;
    for (const auto &entry : model) {
        i64 distance = squared_distance(x, y, entry.second.x, entry.second.y);
        if (first || distance < best.second) {
            best.first = entry.first;
            best.second = distance;
            first = false;
        }
    }
    return best;
}

Model engine::rebuild_model(const vector<Sample> &samples) {
    map<string, vector<Sample>> grouped;
    for (const Sample &item : samples) {
        grouped[item.label].push_back(item);
    }
    Model model;
    for (const auto &entry : grouped) {
        model[entry.first] = centroid_of(entry.second);
    }
    return model;
}

vector<ClassRow> engine::rank_classes(const vector<Sample> &samples,
                                      const Model &model, int limit,
                                      int min_count) {
    vector<ClassRow> rows;
    for (const auto &entry : model) {
        vector<Sample> members = filter_by_label(samples, entry.first);
        int count = static_cast<int>(members.size());
        if (count < min_count) {
            continue;
        }
        i64 spread = 0;
        for (const Sample &member : members) {
            spread += squared_distance(member.x, member.y,
                                       entry.second.x, entry.second.y);
        }
        ClassRow row;
        row.label = entry.first;
        row.count = count;
        row.cx = entry.second.x;
        row.cy = entry.second.y;
        row.spread = spread;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const ClassRow &left, const ClassRow &right) {
        if (left.count != right.count) {
            return left.count > right.count;
        }
        return left.label < right.label;
    });
    if (limit >= 0 && static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}
