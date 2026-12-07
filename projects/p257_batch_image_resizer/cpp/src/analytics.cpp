#include "app.hpp"

struct Stats {
    int total;
    int pending;
    int done;
    long long done_pixels;
    long long done_bytes;
    long long source_bytes;
    long long saved;
    long long avg_bp;
    int best_id;
};

static Stats collectStats(const State &state) {
    Stats values = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    values.total = static_cast<int>(state.images.size());
    std::map<int, Image>::const_iterator it;
    for (it = state.images.begin(); it != state.images.end(); ++it) {
        const Image &item = it->second;
        if (item.status == "PENDING") {
            values.pending += 1;
            continue;
        }
        values.done += 1;
        values.done_pixels += static_cast<long long>(item.out_w) * item.out_h;
        values.done_bytes += item.out_bytes;
        values.source_bytes += sourceBytes(item);
    }
    values.saved = values.source_bytes - values.done_bytes;
    if (values.source_bytes > 0) {
        values.avg_bp = values.done_bytes * 10000 / values.source_bytes;
    }
    long long best_value = 0;
    for (it = state.images.begin(); it != state.images.end(); ++it) {
        const Image &item = it->second;
        if (item.status != "DONE") {
            continue;
        }
        if (values.best_id == 0 || item.saved > best_value) {
            values.best_id = item.image_id;
            best_value = item.saved;
        }
    }
    return values;
}

std::string statsLine(const State &state) {
    Stats values = collectStats(state);
    std::ostringstream line;
    line << "STATS total=" << values.total
         << " pending=" << values.pending
         << " done=" << values.done
         << " done_pixels=" << values.done_pixels
         << " done_bytes=" << values.done_bytes
         << " source_bytes=" << values.source_bytes
         << " saved=" << values.saved
         << " avg_bp=" << values.avg_bp
         << " best_id=" << values.best_id;
    return line.str();
}

long long averagePixels(const State &state) {
    Stats values = collectStats(state);
    if (values.done == 0) {
        return 0;
    }
    return values.done_pixels / values.done;
}

std::string savingBand(const State &state) {
    Stats values = collectStats(state);
    if (values.source_bytes == 0) {
        return "EMPTY";
    }
    if (values.saved > 0) {
        return "POSITIVE";
    }
    if (values.saved < 0) {
        return "NEGATIVE";
    }
    return "ZERO";
}
