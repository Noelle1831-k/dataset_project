#include "common.hpp"

using namespace std;
using namespace engine;

const char *engine::statusCode(Status status) {
    switch (status) {
        case Status::Args: return "E_ARGS";
        case Status::Id: return "E_ID";
        case Status::Range: return "E_RANGE";
        case Status::Dup: return "E_DUP";
        case Status::NotFound: return "E_NOT_FOUND";
        case Status::State: return "E_STATE";
        case Status::Empty: return "E_EMPTY";
        case Status::Syntax: return "E_SYNTAX";
        case Status::Cmd: return "E_CMD";
        default: return "E_OK";
    }
}

bool engine::isLive(const Layer &layer) {
    return layer.live;
}

Layer dom::makeLayer(const string &id, i64 cols, i64 rows, i64 palette, i64 seq) {
    Layer layer;
    layer.id = id;
    layer.cols = cols;
    layer.rows = rows;
    layer.palette = palette;
    layer.strokes = 0;
    layer.intensity = kDefaultIntensity;
    layer.filterCount = 0;
    layer.filterTotal = 0;
    layer.seq = seq;
    layer.live = true;
    return layer;
}

i64 dom::density(const Layer &layer) {
    i64 span = layer.cols + layer.rows;
    i64 value = (layer.strokes * kScoreCap) / span;
    return value > kScoreCap ? kScoreCap : value;
}

void dom::applyFilter(const Layer &layer, const string &kind, i64 amount,
                      i64 &intensity, i64 &palette, i64 &filterTotal) {
    intensity = layer.intensity;
    palette = layer.palette;
    filterTotal = layer.filterTotal;
    if (kind == "BLUR") {
        intensity = intensity - amount / 4;
        if (intensity < 0) {
            intensity = 0;
        }
        filterTotal += amount / 3;
    } else if (kind == "SHARPEN") {
        intensity = intensity + amount / 2;
        if (intensity > kIntensityMax) {
            intensity = kIntensityMax;
        }
        filterTotal += amount;
    } else if (kind == "POSTERIZE") {
        palette = (palette + amount / 50) % kPaletteMod;
        filterTotal += amount / 2;
    } else if (kind == "GRAIN") {
        filterTotal += (amount * 2) / 3;
    } else {
        filterTotal += amount + amount / 4;
    }
}
