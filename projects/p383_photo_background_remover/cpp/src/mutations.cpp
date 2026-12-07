#include "app.hpp"

std::vector<std::string> cmd_def(Store &store, History &history, const std::vector<std::string> &args) {
    need_argc(args, 4);
    std::string image_id = need_id(args[0]);
    int width = parse_int(args[1]);
    int height = parse_int(args[2]);
    int seed = parse_int(args[3]);
    in_range(width, 1, MAX_DIM);
    in_range(height, 1, MAX_DIM);
    in_range(seed, 0, 1000);
    if (store.find_index(image_id) >= 0) {
        throw Err("EXISTS", image_id);
    }
    if (store.count() >= MAX_IMAGES) {
        throw Err("RANGE");
    }
    history.push_absent("DEF", image_id);
    Image image = store.create(image_id, width, height, seed);
    return {"OK DEF " + image.image_id + " " + std::to_string(image.width) +
            " " + std::to_string(image.height)};
}

std::vector<std::string> cmd_bg(Store &store, History &history, const std::vector<std::string> &args) {
    need_argc(args, 2);
    std::string image_id = need_id(args[0]);
    int tolerance = parse_int(args[1]);
    in_range(tolerance, 0, 255);
    Image &image = store.lookup(image_id);
    history.push_snapshot("BG", image_id, image);
    int tone = corners_tone(image);
    image.bg_tone = tone;
    int bgcount = 0;
    for (size_t i = 0; i < image.pixels.size(); ++i) {
        int diff = image.pixels[i] - tone;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff <= tolerance) {
            image.mask[i] = 1;
            bgcount += 1;
        } else {
            image.mask[i] = 0;
        }
    }
    return {"OK BG " + image_id + " " + std::to_string(tone) + " " + std::to_string(bgcount)};
}

std::vector<std::string> cmd_select(Store &store, History &history, const std::vector<std::string> &args) {
    need_argc(args, 5);
    std::string image_id = need_id(args[0]);
    int x1 = parse_int(args[1]);
    int y1 = parse_int(args[2]);
    int x2 = parse_int(args[3]);
    int y2 = parse_int(args[4]);
    if (x1 > x2 || y1 > y2) {
        throw Err("RANGE");
    }
    Image &image = store.lookup(image_id);
    if (x1 >= image.width || y1 >= image.height || x2 < 0 || y2 < 0) {
        throw Err("RANGE");
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (y1 < 0) {
        y1 = 0;
    }
    if (x2 >= image.width) {
        x2 = image.width - 1;
    }
    if (y2 >= image.height) {
        y2 = image.height - 1;
    }
    history.push_snapshot("SELECT", image_id, image);
    for (int y = y1; y <= y2; ++y) {
        for (int x = x1; x <= x2; ++x) {
            image.mask[static_cast<size_t>(image.index(x, y))] = 0;
        }
    }
    int subj = image.subject_count();
    return {"OK SELECT " + image_id + " " + std::to_string(x1) + " " + std::to_string(y1) +
            " " + std::to_string(x2) + " " + std::to_string(y2) + " " + std::to_string(subj)};
}

std::vector<std::string> cmd_replace(Store &store, History &history, const std::vector<std::string> &args) {
    need_argc(args, 2);
    std::string image_id = need_id(args[0]);
    int color = parse_int(args[1]);
    in_range(color, -1, 255);
    Image &image = store.lookup(image_id);
    history.push_snapshot("REPLACE", image_id, image);
    image.replace_color = color;
    return {"OK REPLACE " + image_id + " " + std::to_string(color)};
}

std::vector<std::string> cmd_crop(Store &store, History &history, const std::vector<std::string> &args) {
    need_argc(args, 1);
    std::string image_id = need_id(args[0]);
    Image &image = store.lookup(image_id);
    Box box = bbox_of(image);
    if (!box.found) {
        throw Err("EMPTY", image_id);
    }
    int new_w = box.x2 - box.x1 + 1;
    int new_h = box.y2 - box.y1 + 1;
    history.push_snapshot("CROP", image_id, image);
    std::vector<int> pixels;
    std::vector<int> mask;
    for (int y = box.y1; y <= box.y2; ++y) {
        for (int x = box.x1; x <= box.x2; ++x) {
            int old = image.index(x, y);
            pixels.push_back(image.pixels[static_cast<size_t>(old)]);
            mask.push_back(image.mask[static_cast<size_t>(old)]);
        }
    }
    image.width = new_w;
    image.height = new_h;
    image.pixels = pixels;
    image.mask = mask;
    return {"OK CROP " + image_id + " " + std::to_string(box.x1) + " " + std::to_string(box.y1) +
            " " + std::to_string(box.x2) + " " + std::to_string(box.y2) +
            " " + std::to_string(new_w) + " " + std::to_string(new_h)};
}
