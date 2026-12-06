#include "app.hpp"

using namespace std;

ImageStats image_statistics(const Image &image) {
    ImageStats stats;
    stats.count = static_cast<int>(image.pixels.size());
    stats.smallest = 255;
    stats.largest = 0;
    stats.total = 0;
    for (int value : image.pixels) {
        stats.total += value;
        if (value < stats.smallest) {
            stats.smallest = value;
        }
        if (value > stats.largest) {
            stats.largest = value;
        }
    }
    stats.mean = static_cast<int>(stats.total / stats.count);
    stats.focus = focus_score(image);
    return stats;
}

string stats_command(Store &store, const string &ident) {
    Image *image = store.get(ident);
    if (image == nullptr) {
        return "ERR NO_IMAGE";
    }
    ImageStats stats = image_statistics(*image);
    return "STATS " + image->ident + " " + to_string(stats.count) + " "
        + to_string(stats.smallest) + " " + to_string(stats.largest) + " "
        + to_string(stats.total) + " " + to_string(stats.mean) + " "
        + to_string(stats.focus);
}
