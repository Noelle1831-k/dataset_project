#include "app.hpp"

using namespace std;

static string failure(const string &code) {
    return "ERR " + code;
}

static string createImage(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return failure("BAD_ARGS");
    }
    const string &iid = tokens[1];
    if (!validId(iid)) {
        return failure("BAD_ID");
    }
    vector<long long> nums;
    if (!parseArgs(tokens, 2, 5, nums)) {
        return failure("BAD_ARGS");
    }
    long long w = nums[0], h = nums[1], r = nums[2], g = nums[3], b = nums[4];
    if (w < 1 || w > MAX_DIM || h < 1 || h > MAX_DIM) {
        return failure("RANGE");
    }
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        return failure("RANGE");
    }
    if (store.has(iid)) {
        return failure("DUP_ID");
    }
    if (store.count() >= MAX_IMAGES) {
        return failure("CAPACITY");
    }
    history.record(iid, nullptr);
    Image image;
    image.iid = iid;
    image.w = static_cast<int>(w);
    image.h = static_cast<int>(h);
    image.pix.assign(static_cast<size_t>(w * h * 3), 0);
    for (size_t pos = 0; pos < image.pix.size(); pos += 3) {
        image.pix[pos] = static_cast<int>(r);
        image.pix[pos + 1] = static_cast<int>(g);
        image.pix[pos + 2] = static_cast<int>(b);
    }
    store.add(image);
    return "OK CREATE " + iid + " " + to_string(w) + " " + to_string(h);
}

static string setPixel(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return failure("BAD_ARGS");
    }
    const string &iid = tokens[1];
    if (!validId(iid)) {
        return failure("BAD_ID");
    }
    vector<long long> nums;
    if (!parseArgs(tokens, 2, 5, nums)) {
        return failure("BAD_ARGS");
    }
    Image *image = store.get(iid);
    if (image == nullptr) {
        return failure("NO_IMAGE");
    }
    long long x = nums[0], y = nums[1], r = nums[2], g = nums[3], b = nums[4];
    if (x < 0 || x >= image->w || y < 0 || y >= image->h) {
        return failure("RANGE");
    }
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        return failure("RANGE");
    }
    Image previous = image->clone();
    history.record(iid, &previous);
    image->put(static_cast<int>(x), static_cast<int>(y), static_cast<int>(r),
               static_cast<int>(g), static_cast<int>(b));
    return "OK SET " + iid + " " + to_string(x) + " " + to_string(y);
}

static string adjustImage(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return failure("BAD_ARGS");
    }
    const string &iid = tokens[1];
    if (!validId(iid)) {
        return failure("BAD_ID");
    }
    vector<long long> nums;
    if (!parseArgs(tokens, 2, 3, nums)) {
        return failure("BAD_ARGS");
    }
    Image *image = store.get(iid);
    if (image == nullptr) {
        return failure("NO_IMAGE");
    }
    long long bright = nums[0], contrast = nums[1], saturation = nums[2];
    if (bright < -255 || bright > 255 || contrast < 0 || contrast > 20000 ||
        saturation < 0 || saturation > 20000) {
        return failure("RANGE");
    }
    Image previous = image->clone();
    history.record(iid, &previous);
    for (size_t pos = 0; pos < image->pix.size(); pos += 3) {
        int r = clamp(128 + divTrunc((image->pix[pos] - 128) * contrast, 10000) + bright);
        int g = clamp(128 + divTrunc((image->pix[pos + 1] - 128) * contrast, 10000) + bright);
        int b = clamp(128 + divTrunc((image->pix[pos + 2] - 128) * contrast, 10000) + bright);
        int gray = luma(r, g, b);
        r = clamp(gray + divTrunc((r - gray) * saturation, 10000));
        g = clamp(gray + divTrunc((g - gray) * saturation, 10000));
        b = clamp(gray + divTrunc((b - gray) * saturation, 10000));
        image->pix[pos] = r;
        image->pix[pos + 1] = g;
        image->pix[pos + 2] = b;
    }
    return "OK ADJUST " + iid + " " + to_string(image->w) + " " + to_string(image->h);
}

static string applyFilter(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() < 3) {
        return failure("BAD_ARGS");
    }
    const string &iid = tokens[1];
    if (!validId(iid)) {
        return failure("BAD_ID");
    }
    Image *image = store.get(iid);
    if (image == nullptr) {
        return failure("NO_IMAGE");
    }
    const string &name = tokens[2];
    if (name != "invert" && name != "gray" && name != "sepia" && name != "threshold") {
        return failure("FILTER");
    }
    long long arg = 0;
    if (name == "threshold") {
        if (tokens.size() != 4) {
            return failure("BAD_ARGS");
        }
        if (!parseIntStrict(tokens[3], arg)) {
            return failure("BAD_ARGS");
        }
        if (arg < 0 || arg > 255) {
            return failure("RANGE");
        }
    } else if (tokens.size() != 3) {
        return failure("BAD_ARGS");
    }
    Image previous = image->clone();
    history.record(iid, &previous);
    for (size_t pos = 0; pos < image->pix.size(); pos += 3) {
        int r = image->pix[pos];
        int g = image->pix[pos + 1];
        int b = image->pix[pos + 2];
        if (name == "invert") {
            image->pix[pos] = 255 - r;
            image->pix[pos + 1] = 255 - g;
            image->pix[pos + 2] = 255 - b;
        } else if (name == "gray") {
            int value = luma(r, g, b);
            image->pix[pos] = value;
            image->pix[pos + 1] = value;
            image->pix[pos + 2] = value;
        } else if (name == "sepia") {
            image->pix[pos] = clamp(divTrunc(r * 3930 + g * 7690 + b * 1680, 10000));
            image->pix[pos + 1] = clamp(divTrunc(r * 3490 + g * 6860 + b * 1680, 10000));
            image->pix[pos + 2] = clamp(divTrunc(r * 2720 + g * 5340 + b * 1310, 10000));
        } else {
            int value = luma(r, g, b) >= arg ? 255 : 0;
            image->pix[pos] = value;
            image->pix[pos + 1] = value;
            image->pix[pos + 2] = value;
        }
    }
    return "OK FILTER " + iid + " " + name;
}

static string cropImage(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 7) {
        return failure("BAD_ARGS");
    }
    vector<long long> nums;
    if (!parseArgs(tokens, 3, 4, nums)) {
        return failure("BAD_ARGS");
    }
    Image *image = store.get(tokens[1]);
    if (image == nullptr) {
        return failure("NO_IMAGE");
    }
    long long x = nums[0], y = nums[1], w = nums[2], h = nums[3];
    if (x < 0 || y < 0 || w < 1 || h < 1 || x + w > image->w || y + h > image->h) {
        return failure("RANGE");
    }
    Image previous = image->clone();
    history.record(image->iid, &previous);
    Image cropped;
    cropped.iid = image->iid;
    cropped.w = static_cast<int>(w);
    cropped.h = static_cast<int>(h);
    cropped.pix.reserve(static_cast<size_t>(w * h * 3));
    for (long long yy = y; yy < y + h; yy += 1) {
        for (long long xx = x; xx < x + w; xx += 1) {
            int r, g, b;
            image->pixel(static_cast<int>(xx), static_cast<int>(yy), r, g, b);
            cropped.pix.push_back(r);
            cropped.pix.push_back(g);
            cropped.pix.push_back(b);
        }
    }
    store.images[image->iid] = cropped;
    return "OK CROP " + cropped.iid + " " + to_string(w) + " " + to_string(h);
}

static string resizeImage(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return failure("BAD_ARGS");
    }
    vector<long long> nums;
    if (!parseArgs(tokens, 3, 2, nums)) {
        return failure("BAD_ARGS");
    }
    Image *image = store.get(tokens[1]);
    if (image == nullptr) {
        return failure("NO_IMAGE");
    }
    long long nw = nums[0], nh = nums[1];
    if (nw < 1 || nw > MAX_DIM || nh < 1 || nh > MAX_DIM) {
        return failure("RANGE");
    }
    Image previous = image->clone();
    history.record(image->iid, &previous);
    Image resized;
    resized.iid = image->iid;
    resized.w = static_cast<int>(nw);
    resized.h = static_cast<int>(nh);
    resized.pix.reserve(static_cast<size_t>(nw * nh * 3));
    for (long long yy = 0; yy < nh; yy += 1) {
        int sy = static_cast<int>((yy * image->h) / nh);
        for (long long xx = 0; xx < nw; xx += 1) {
            int sx = static_cast<int>((xx * image->w) / nw);
            int r, g, b;
            image->pixel(sx, sy, r, g, b);
            resized.pix.push_back(r);
            resized.pix.push_back(g);
            resized.pix.push_back(b);
        }
    }
    store.images[image->iid] = resized;
    return "OK RESIZE " + resized.iid + " " + to_string(nw) + " " + to_string(nh);
}

static string transformImage(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() < 3) {
        return failure("BAD_ARGS");
    }
    const string &iid = tokens[1];
    if (!validId(iid)) {
        return failure("BAD_ID");
    }
    const string &mode = tokens[2];
    if (mode == "CROP") {
        return cropImage(store, history, tokens);
    }
    if (mode == "RESIZE") {
        return resizeImage(store, history, tokens);
    }
    if (mode == "DELETE") {
        if (tokens.size() != 3) {
            return failure("BAD_ARGS");
        }
        Image *image = store.get(iid);
        if (image == nullptr) {
            return failure("NO_IMAGE");
        }
        Image previous = image->clone();
        history.record(iid, &previous);
        store.remove(iid);
        return "OK DELETE " + iid;
    }
    return failure("BAD_ARGS");
}

string mutate(Store &store, History &history, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (command == "CREATE") {
        return createImage(store, history, tokens);
    }
    if (command == "SET") {
        return setPixel(store, history, tokens);
    }
    if (command == "ADJUST") {
        return adjustImage(store, history, tokens);
    }
    if (command == "FILTER") {
        return applyFilter(store, history, tokens);
    }
    if (command == "TRANSFORM") {
        return transformImage(store, history, tokens);
    }
    return failure("UNKNOWN_CMD");
}
