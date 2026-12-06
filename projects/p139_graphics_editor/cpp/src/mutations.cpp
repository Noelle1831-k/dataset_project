#include "app.hpp"

namespace gfx {

static long long floorDiv(long long value, long long divisor) {
    long long q = value / divisor;
    long long r = value % divisor;
    if (r != 0 && value < 0) {
        q -= 1;
    }
    return q;
}

long long scalePixels(long long pixels, long long newArea, long long oldArea) {
    if (oldArea <= 0 || newArea <= 0) {
        return 0;
    }
    long long value = pixels * newArea;
    if (value < 0) {
        return 0;
    }
    return value / oldArea;
}

std::string makeLayer(Store &store, const std::string &ident, const std::string &wTok, const std::string &hTok) {
    if (store.has(ident)) {
        return "DUP";
    }
    if (!isValidId(ident)) {
        return "BADID";
    }
    long long w = 0;
    long long h = 0;
    if (!parseRanged(wTok, 1, MAX_DIM, w) || !parseRanged(hTok, 1, MAX_DIM, h)) {
        return "RANGE";
    }
    store.add(buildLayerRecord(ident, w, h));
    return "";
}

std::string cropLayer(Store &store, const std::string &ident, const std::string &xTok, const std::string &yTok, const std::string &cwTok, const std::string &chTok) {
    Layer *layer = store.get(ident);
    if (layer == 0) {
        return "NOENT";
    }
    long long x = 0;
    long long y = 0;
    long long cw = 0;
    long long ch = 0;
    if (!parseRanged(xTok, 0, MAX_DIM, x) || !parseRanged(yTok, 0, MAX_DIM, y)) {
        return "RANGE";
    }
    if (!parseRanged(cwTok, 1, MAX_DIM, cw) || !parseRanged(chTok, 1, MAX_DIM, ch)) {
        return "RANGE";
    }
    if (x + cw > layer->w || y + ch > layer->h) {
        return "RANGE";
    }
    long long oldArea = layer->w * layer->h;
    long long oldRev = layer->rev;
    layer->pixels = scalePixels(layer->pixels, cw * ch, oldArea);
    layer->w = cw;
    layer->h = ch;
    if (oldRev > 1) {
        layer->parent = layer->id + "@" + std::to_string(oldRev);
    } else {
        layer->parent = "-";
    }
    layer->rev = oldRev + 1;
    return "";
}

std::string resizeLayer(Store &store, const std::string &ident, const std::string &nwTok, const std::string &nhTok) {
    Layer *layer = store.get(ident);
    if (layer == 0) {
        return "NOENT";
    }
    long long nw = 0;
    long long nh = 0;
    if (!parseRanged(nwTok, 1, MAX_DIM, nw) || !parseRanged(nhTok, 1, MAX_DIM, nh)) {
        return "RANGE";
    }
    long long oldArea = layer->w * layer->h;
    layer->pixels = scalePixels(layer->pixels, nw * nh, oldArea);
    layer->w = nw;
    layer->h = nh;
    layer->rev += 1;
    return "";
}

std::string rotateLayer(Store &store, const std::string &ident, const std::string &degTok) {
    Layer *layer = store.get(ident);
    if (layer == 0) {
        return "NOENT";
    }
    long long deg = 0;
    if (!parseIntStrict(degTok, deg)) {
        return "RANGE";
    }
    if (deg != 0 && deg != 90 && deg != 180 && deg != 270) {
        return "RANGE";
    }
    if (deg == 90 || deg == 270) {
        long long oldW = layer->w;
        layer->w = layer->h;
        layer->h = oldW;
    }
    layer->angle = deg;
    layer->rev += 1;
    return "";
}

std::string adjustLayer(Store &store, const std::string &ident, const std::string &field, const std::string &deltaTok) {
    Layer *layer = store.get(ident);
    if (layer == 0) {
        return "NOENT";
    }
    if (field != "bright" && field != "contrast") {
        return "BADARGS";
    }
    long long delta = 0;
    if (!parseRanged(deltaTok, -MAX_ADJUST, MAX_ADJUST, delta)) {
        return "RANGE";
    }
    if (field == "bright") {
        long long target = layer->bright + delta;
        if (target > MAX_ADJUST) {
            target = MAX_ADJUST;
        }
        if (target < -MAX_ADJUST) {
            target = -MAX_ADJUST;
        }
        layer->bright = target;
    } else {
        long long target = layer->contrast + delta;
        if (target > MAX_ADJUST) {
            target = MAX_ADJUST;
        }
        if (target < -MAX_ADJUST) {
            target = -MAX_ADJUST;
        }
        layer->contrast = target;
    }
    long long mag = (delta < 0 ? -delta : delta) * layer->w;
    long long nudge = mag / 8;
    if (delta < 0) {
        layer->pixels += -nudge;
    } else {
        layer->pixels += nudge;
    }
    layer->rev += 1;
    return "";
}

std::string annotateLayer(Store &store, const std::string &ident, const std::string &tag, const std::string &fontTok, const std::string &shape) {
    Layer *layer = store.get(ident);
    if (layer == 0) {
        return "NOENT";
    }
    if (!isValidToken(tag) || !isValidToken(shape)) {
        return "BADARGS";
    }
    long long font = 0;
    if (!parseRanged(fontTok, 1, 99, font)) {
        return "RANGE";
    }
    layer->tag = tag;
    layer->font = font;
    layer->shape = shape;
    layer->rev += 1;
    return "";
}

std::string applyFilter(Store &store, const std::string &ident, const std::string &kind) {
    Layer *layer = store.get(ident);
    if (layer == 0) {
        return "NOENT";
    }
    if (kind != "sharpen" && kind != "blur" && kind != "sepia" && kind != "invert") {
        return "BADARGS";
    }
    long long area = layer->w * layer->h;
    if (kind == "sharpen") {
        layer->pixels += floorDiv(layer->pixels, 10) + 1;
    } else if (kind == "blur") {
        layer->pixels = floorDiv(layer->pixels, 3);
    } else if (kind == "sepia") {
        layer->pixels = floorDiv(layer->pixels * 3, 2);
    } else {
        layer->pixels = area * 100 - layer->pixels;
        if (layer->pixels < 0) {
            layer->pixels = 0;
        }
    }
    layer->rev += 1;
    return "";
}

}
