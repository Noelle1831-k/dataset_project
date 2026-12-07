#include "app.hpp"

#include <sstream>

using namespace std;

static string statLine(const Image &image) {
    Stats stats = imageStats(image);
    ostringstream out;
    out << "STAT " << image.iid << " pixels=" << stats.n
        << " avgR=" << stats.avgR << " avgG=" << stats.avgG
        << " avgB=" << stats.avgB << " avgL=" << stats.avgL
        << " medL=" << stats.medL << " minL=" << stats.minL
        << " maxL=" << stats.maxL << " check=" << stats.check;
    return out.str();
}

static string histLine(const Image &image) {
    vector<int> bins = histogram(image);
    ostringstream out;
    out << "HIST " << image.iid;
    for (size_t index = 0; index < bins.size(); index += 1) {
        out << " b" << index << "=" << bins[index];
    }
    return out.str();
}

static vector<string> listLines(Store &store) {
    vector<string> lines;
    lines.push_back("LIST " + to_string(store.count()));
    for (Image *image : store.allImages()) {
        lines.push_back("IMG " + image->iid + " " + to_string(image->w) + " " +
                        to_string(image->h) + " " + to_string(image->w * image->h));
    }
    return lines;
}

static string joinLines(const vector<string> &lines) {
    string result;
    for (size_t index = 0; index < lines.size(); index += 1) {
        if (index > 0) {
            result += "\n";
        }
        result += lines[index];
    }
    return result;
}

string queryExecute(Store &store, const vector<string> &tokens) {
    if (tokens.size() < 3) {
        return "ERR BAD_ARGS";
    }
    const string &target = tokens[1];
    if (target == "ALL") {
        if (tokens.size() == 3 && tokens[2] == "LIST") {
            return joinLines(listLines(store));
        }
        if (tokens.size() == 5 && tokens[2] == "TOP") {
            long long k = 0;
            const string &metric = tokens[4];
            if (!parseIntStrict(tokens[3], k)) {
                return "ERR BAD_ARGS";
            }
            if (!metricSupported(metric)) {
                return "ERR METRIC";
            }
            if (k < 1 || k > MAX_IMAGES) {
                return "ERR RANGE";
            }
            return joinLines(topLines(store.allImages(), static_cast<int>(k), metric));
        }
        return "ERR BAD_ARGS";
    }
    if (!validId(target)) {
        return "ERR BAD_ID";
    }
    if (tokens.size() != 3) {
        return "ERR BAD_ARGS";
    }
    Image *image = store.get(target);
    if (image == nullptr) {
        return "ERR NO_IMAGE";
    }
    if (tokens[2] == "STAT") {
        return statLine(*image);
    }
    if (tokens[2] == "HIST") {
        return histLine(*image);
    }
    return "ERR BAD_ARGS";
}
