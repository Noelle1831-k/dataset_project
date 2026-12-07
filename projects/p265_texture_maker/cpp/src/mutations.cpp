#include "app.hpp"

static const char *kBlendModes[] = {"SET", "ADD", "MUL", "SUB"};

int blend_target(const string &mode, int current, int value) {
    if (mode == "SET") {
        return value;
    }
    if (mode == "ADD") {
        return clamp_value(current + value);
    }
    if (mode == "MUL") {
        return clamp_value((current * value) / 255);
    }
    return clamp_value(current - value);
}

bool do_new(const vector<string> &args, HistoryState &history, Canvas &canvas,
            string &reply) {
    int width = 0;
    int height = 0;
    int base = 0;
    if (!int_arg(args, 0, width) || !int_arg(args, 1, height) || !int_arg(args, 2, base)) {
        reply = "ERR ARG";
        return false;
    }
    if (!valid_dim(width) || !valid_dim(height) || !valid_value(base)) {
        reply = "ERR RANGE";
        return false;
    }
    history.clear();
    canvas = Canvas(width, height, base);
    reply = "OK NEW " + to_string(width) + " " + to_string(height);
    return true;
}

string do_set(Canvas *canvas, HistoryState &history, const vector<string> &args) {
    if (canvas == NULL) {
        return "ERR NO_CANVAS";
    }
    if (args.size() < 3) {
        return "ERR ARG";
    }
    int x = 0;
    int y = 0;
    int value = 0;
    if (!int_arg(args, 0, x) || !int_arg(args, 1, y) || !int_arg(args, 2, value)) {
        return "ERR ARG";
    }
    if (!valid_coord(x, canvas->width) || !valid_coord(y, canvas->height)) {
        return "ERR RANGE";
    }
    if (!valid_value(value)) {
        return "ERR RANGE";
    }
    history.push(*canvas);
    canvas->put(x, y, value);
    return "OK SET " + to_string(x) + " " + to_string(y);
}

string do_rect(Canvas *canvas, HistoryState &history, const vector<string> &args) {
    Region region;
    string err;
    if (!resolve_region(canvas, args, region, err)) {
        return err;
    }
    int value = 0;
    if (!int_arg(args, 4, value)) {
        return "ERR ARG";
    }
    if (!valid_value(value)) {
        return "ERR RANGE";
    }
    history.push(*canvas);
    int painted = 0;
    for (int y = region.y0; y <= region.y1; y += 1) {
        int row = y * canvas->width;
        for (int x = region.x0; x <= region.x1; x += 1) {
            canvas->grid[static_cast<size_t>(row + x)] = value;
            painted += 1;
        }
    }
    return "OK RECT " + to_string(painted);
}

string do_noise(Canvas *canvas, HistoryState &history, const vector<string> &args) {
    if (canvas == NULL) {
        return "ERR NO_CANVAS";
    }
    if (args.size() < 3) {
        return "ERR ARG";
    }
    int seed = 0;
    int amplitude = 0;
    int cell = 0;
    if (!int_arg(args, 0, seed) || !int_arg(args, 1, amplitude) || !int_arg(args, 2, cell)) {
        return "ERR ARG";
    }
    if (!in_range(seed, 0, 1000000000) || !valid_value(amplitude) || !in_range(cell, 1, 32)) {
        return "ERR RANGE";
    }
    history.push(*canvas);
    int span = 2 * amplitude + 1;
    int painted = 0;
    for (int y = 0; y < canvas->height; y += 1) {
        int row = y * canvas->width;
        for (int x = 0; x < canvas->width; x += 1) {
            int offset = mix_hash(seed, x, y, cell) % span - amplitude;
            canvas->grid[static_cast<size_t>(row + x)] =
                clamp_value(canvas->grid[static_cast<size_t>(row + x)] + offset);
            painted += 1;
        }
    }
    return "OK NOISE " + to_string(painted);
}

string do_blend(Canvas *canvas, HistoryState &history, const vector<string> &args) {
    if (canvas == NULL) {
        return "ERR NO_CANVAS";
    }
    if (args.size() < 7) {
        return "ERR ARG";
    }
    string mode = upper_copy(args[0]);
    bool known = false;
    for (size_t i = 0; i < sizeof(kBlendModes) / sizeof(kBlendModes[0]); i += 1) {
        if (mode == kBlendModes[i]) {
            known = true;
            break;
        }
    }
    if (!known) {
        return "ERR MODE";
    }
    vector<string> tail(args.begin() + 1, args.end());
    Region region;
    string err;
    if (!resolve_region(canvas, tail, region, err)) {
        return err;
    }
    int value = 0;
    int alpha = 0;
    if (!int_arg(args, 5, value) || !int_arg(args, 6, alpha)) {
        return "ERR ARG";
    }
    if (!valid_value(value) || !in_range(alpha, 0, 10000)) {
        return "ERR RANGE";
    }
    history.push(*canvas);
    int painted = 0;
    for (int y = region.y0; y <= region.y1; y += 1) {
        int row = y * canvas->width;
        for (int x = region.x0; x <= region.x1; x += 1) {
            int current = canvas->grid[static_cast<size_t>(row + x)];
            int target = blend_target(mode, current, value);
            canvas->grid[static_cast<size_t>(row + x)] =
                (current * (10000 - alpha) + target * alpha) / 10000;
            painted += 1;
        }
    }
    return "OK BLEND " + to_string(painted);
}
