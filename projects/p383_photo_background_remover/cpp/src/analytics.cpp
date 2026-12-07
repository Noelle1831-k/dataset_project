#include "app.hpp"

int global_mean(const Store &store) {
    int total = 0;
    int count = 0;
    for (size_t i = 0; i < store.order.size(); ++i) {
        const Image &image = store.images[i];
        for (size_t j = 0; j < image.pixels.size(); ++j) {
            total += image.pixels[j];
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

void totals(const Store &store, int &pixels, int &subject, int &background) {
    pixels = 0;
    subject = 0;
    for (size_t i = 0; i < store.order.size(); ++i) {
        const Image &image = store.images[i];
        pixels += static_cast<int>(image.pixels.size());
        subject += image.subject_count();
    }
    background = pixels - subject;
}

std::vector<std::string> cmd_stats(Store &store, History &history, const std::vector<std::string> &args) {
    (void)history;
    need_argc(args, 0);
    int pixels = 0;
    int subject = 0;
    int background = 0;
    totals(store, pixels, subject, background);
    int mean = global_mean(store);
    std::vector<std::string> lines;
    lines.push_back("STATS images=" + std::to_string(store.count()) +
                    " pixels=" + std::to_string(pixels) +
                    " subject=" + std::to_string(subject) +
                    " background=" + std::to_string(background) +
                    " mean=" + std::to_string(mean));
    return lines;
}
