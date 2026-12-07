#include "app.hpp"

int coverage_bps(int subject, int pixels) {
    if (pixels <= 0) {
        return 0;
    }
    return (subject * 10000) / pixels;
}

int subject_mean(const Image &image) {
    int total = 0;
    int count = 0;
    for (size_t i = 0; i < image.pixels.size(); ++i) {
        if (image.mask[i] == 0) {
            total += image.pixels[i];
            count += 1;
        }
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

std::string bbox_text(const Image &image) {
    Box box = bbox_of(image);
    if (!box.found) {
        return "-";
    }
    return std::to_string(box.x1) + "," + std::to_string(box.y1) + "," +
           std::to_string(box.x2) + "," + std::to_string(box.y2);
}

std::vector<std::string> cmd_query(Store &store, History &history, const std::vector<std::string> &args) {
    (void)history;
    need_argc(args, 1);
    std::string image_id = need_id(args[0]);
    Image &image = store.lookup(image_id);
    int subj = image.subject_count();
    int pixels = static_cast<int>(image.pixels.size());
    int background = pixels - subj;
    int ratio = coverage_bps(subj, pixels);
    int mean = subject_mean(image);
    return {"IMG " + image_id + " " + std::to_string(image.width) + " " +
            std::to_string(image.height) + " " + std::to_string(subj) + " " +
            std::to_string(background) + " " + std::to_string(ratio) + " " +
            std::to_string(mean) + " " + bbox_text(image)};
}
