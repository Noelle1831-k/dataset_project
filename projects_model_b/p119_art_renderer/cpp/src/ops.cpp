#include "common.hpp"

using namespace std;
using namespace engine;

Status ops::create(Registry &registry, Journal &journal, const vector<string> &args,
                   vector<string> &lines) {
    if (args.size() != 4) {
        return Status::Args;
    }
    string key;
    i64 cols = 0;
    i64 rows = 0;
    i64 palette = 0;
    if (!lex::resolveId(args[0], key)) {
        return Status::Id;
    }
    if (!lex::parseInt(args[1], 1, kDimMax, cols) || !lex::parseInt(args[2], 1, kDimMax, rows) ||
        !lex::parseInt(args[3], 0, kPaletteMod - 1, palette)) {
        return Status::Range;
    }
    if (reg::find(registry, key) != nullptr) {
        return Status::Dup;
    }
    registry.seq += 1;
    const i64 seq = registry.seq;
    reg::add(registry, dom::makeLayer(key, cols, rows, palette, seq));
    jrn::record(journal, "CREATE", key, nullptr);
    lines.push_back("OK CREATE id=" + key + " seq=" + to_string(seq));
    return Status::Ok;
}

Status ops::stroke(Registry &registry, Journal &journal, const vector<string> &args,
                   vector<string> &lines) {
    if (args.size() != 3) {
        return Status::Args;
    }
    string key;
    i64 count = 0;
    i64 energy = 0;
    if (!lex::resolveId(args[0], key)) {
        return Status::Id;
    }
    if (!lex::parseInt(args[1], 1, kStrokeMax, count) ||
        !lex::parseInt(args[2], 0, kIntensityMax, energy)) {
        return Status::Range;
    }
    Layer *layer = reg::find(registry, key);
    if (layer == nullptr) {
        return Status::NotFound;
    }
    if (!isLive(*layer)) {
        return Status::State;
    }
    jrn::record(journal, "STROKE", key, layer);
    layer->strokes += count;
    const i64 gain = (count * energy) / 1000;
    layer->intensity = min(kIntensityMax, layer->intensity + gain);
    lines.push_back(met::packetLine(key, layer->strokes, layer->intensity));
    return Status::Ok;
}

Status ops::filter(Registry &registry, Journal &journal, const vector<string> &args,
                   vector<string> &lines) {
    if (args.size() != 3) {
        return Status::Args;
    }
    string key;
    string kind;
    i64 amount = 0;
    if (!lex::resolveId(args[0], key)) {
        return Status::Id;
    }
    if (!lex::resolveKind(args[1], kind)) {
        return Status::Syntax;
    }
    if (!lex::parseInt(args[2], 0, kIntensityMax, amount)) {
        return Status::Range;
    }
    Layer *layer = reg::find(registry, key);
    if (layer == nullptr) {
        return Status::NotFound;
    }
    if (!isLive(*layer)) {
        return Status::State;
    }
    jrn::record(journal, "FILTER", key, layer);
    i64 intensity = 0;
    i64 palette = 0;
    i64 total = 0;
    dom::applyFilter(*layer, kind, amount, intensity, palette, total);
    layer->intensity = intensity;
    layer->palette = palette;
    layer->filterTotal = total;
    layer->filterCount += 1;
    lines.push_back("OK FILTER id=" + key + " kind=" + kind + " intensity=" +
                    to_string(layer->intensity) + " filters=" + to_string(layer->filterCount) +
                    " score=" + to_string(met::score(*layer)));
    return Status::Ok;
}

Status ops::remove(Registry &registry, Journal &journal, const vector<string> &args,
                   vector<string> &lines) {
    if (args.size() != 1) {
        return Status::Args;
    }
    string key;
    if (!lex::resolveId(args[0], key)) {
        return Status::Id;
    }
    Layer *layer = reg::find(registry, key);
    if (layer == nullptr) {
        return Status::NotFound;
    }
    if (!isLive(*layer)) {
        return Status::State;
    }
    jrn::record(journal, "REMOVE", key, nullptr);
    layer->live = false;
    lines.push_back("OK REMOVE id=" + key + " archived=" + to_string(reg::liveCount(registry)));
    return Status::Ok;
}

Status ops::rollback(Registry &registry, Journal &journal, const vector<string> &args,
                     vector<string> &lines) {
    if (args.size() != 1) {
        return Status::Args;
    }
    i64 steps = 0;
    if (!lex::parseInt(args[0], 1, kStrokeMax, steps)) {
        return Status::Range;
    }
    if (jrn::depth(journal) == 0) {
        return Status::Empty;
    }
    i64 undone = 0;
    Status status = jrn::rollback(registry, journal, steps, undone);
    if (status != Status::Ok) {
        return status;
    }
    lines.push_back("OK ROLLBACK undone=" + to_string(undone) +
                    " live=" + to_string(reg::liveCount(registry)));
    return Status::Ok;
}
