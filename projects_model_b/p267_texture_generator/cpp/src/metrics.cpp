#include "common.hpp"

namespace engine {

using namespace std;

namespace {

i64 noise_hash(i64 a, i64 b, i64 c) {
    i64 x = (a * 1103515245LL + b * 12345LL + c * 7919LL) % kHashMod;
    x = (x * 48271LL + 12345LL) % kHashMod;
    x = (x * 16807LL + 7LL) % kHashMod;
    return x;
}

i64 raw_sample(const Texture &tex, i64 index) {
    i64 base = noise_hash(tex.seed, index, tex.scale);
    i64 grain = noise_hash(tex.seed + 31, index, tex.octaves);
    i64 value = base % 256;
    value += ((grain % 128) * tex.octaves) / 8;
    i64 delta = value - 128;
    if (delta >= 0) {
        delta = (delta * tex.contrast) / 100;
    } else {
        delta = -(((-delta) * tex.contrast) / 100);
    }
    value = 128 + delta;
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

}  // namespace

vector<i64> render_pixels(const Texture &tex) {
    vector<i64> raw;
    raw.reserve(static_cast<size_t>(kGrid));
    for (i64 i = 0; i < kGrid; i += 1) {
        raw.push_back(raw_sample(tex, i));
    }
    if (tex.tiling != "SEAMLESS") {
        return raw;
    }
    vector<i64> out;
    out.reserve(static_cast<size_t>(kGrid));
    for (i64 i = 0; i < kGrid; i += 1) {
        i64 next = raw[static_cast<size_t>((i + 1) % kGrid)];
        out.push_back((raw[static_cast<size_t>(i)] + next) / 2);
    }
    return out;
}

Metrics evaluate_metrics(const vector<i64> &pixels) {
    Metrics met;
    vector<i64> ordered = pixels;
    std::sort(ordered.begin(), ordered.end());
    i64 total = 0;
    i64 energy = 0;
    i64 covered = 0;
    i64 checksum = 0;
    std::set<i64> distinct;
    for (size_t i = 0; i < pixels.size(); i += 1) {
        total += pixels[i];
        energy += pixels[i] * pixels[i];
        if (pixels[i] >= 128) {
            covered += 1;
        }
        checksum += pixels[i] * static_cast<i64>(i + 1);
        distinct.insert(pixels[i]);
    }
    i64 count = static_cast<i64>(pixels.size());
    met.mean = total / count;
    met.median = ordered[static_cast<size_t>((count - 1) / 2)];
    met.minimum = ordered.front();
    met.maximum = ordered.back();
    met.spread = met.maximum - met.minimum;
    met.energy = energy / count;
    met.coverage_bp = covered * 10000 / count;
    met.unique = static_cast<i64>(distinct.size());
    met.checksum = checksum % 1000000;
    return met;
}

vector<i64> histogram(const vector<i64> &pixels) {
    vector<i64> counts(static_cast<size_t>(kBins), 0);
    for (i64 value : pixels) {
        i64 bin = (value * kBins) / 256;
        counts[static_cast<size_t>(bin)] += 1;
    }
    vector<i64> out;
    i64 count = static_cast<i64>(pixels.size());
    for (i64 bucket : counts) {
        out.push_back(bucket * 10000 / count);
    }
    return out;
}

vector<string> format_report(const Texture &tex) {
    vector<i64> pixels = render_pixels(tex);
    Metrics met = evaluate_metrics(pixels);
    vector<i64> bins = histogram(pixels);
    vector<string> lines;
    lines.push_back("REPORT id=" + tex.tid + " blend=" + tex.blend + " tiling=" + tex.tiling);
    lines.push_back("METRICS mean=" + to_string(met.mean) + " median=" + to_string(met.median)
        + " min=" + to_string(met.minimum) + " max=" + to_string(met.maximum)
        + " spread=" + to_string(met.spread) + " energy=" + to_string(met.energy)
        + " coverage_bp=" + to_string(met.coverage_bp) + " unique=" + to_string(met.unique)
        + " checksum=" + to_string(met.checksum));
    string hist = "HISTOGRAM";
    for (size_t i = 0; i < bins.size(); i += 1) {
        hist += " b" + to_string(i) + "=" + to_string(bins[i]);
    }
    lines.push_back(hist);
    return lines;
}

vector<string> format_report_all(const Registry &reg) {
    i64 count = reg.count();
    if (count == 0) {
        return {"REPORT ALL count=0"};
    }
    i64 seam = 0;
    i64 checksum = 0;
    for (const Texture &tex : reg.values()) {
        if (tex.tiling == "SEAMLESS") {
            seam += 1;
        }
        checksum += evaluate_metrics(render_pixels(tex)).checksum;
    }
    return {
        "REPORT ALL count=" + to_string(count),
        "STATS avg_contrast=" + to_string(reg.total_of("contrast") / count)
            + " avg_scale=" + to_string(reg.total_of("scale") / count)
            + " avg_octaves=" + to_string(reg.total_of("octaves") / count)
            + " seam_bp=" + to_string(seam * 10000 / count)
            + " checksum=" + to_string(checksum % 1000000),
    };
}

vector<string> format_filter(const vector<Texture> &items) {
    vector<string> lines;
    lines.push_back("FILTER count=" + to_string(static_cast<i64>(items.size())));
    for (const Texture &tex : items) {
        lines.push_back("ITEM " + tex.render_key());
    }
    return lines;
}

vector<string> format_leaderboard(const string &key, const vector<Texture> &items) {
    vector<string> lines;
    lines.push_back("LEADERBOARD key=" + key + " top=" + to_string(static_cast<i64>(items.size())));
    for (size_t i = 0; i < items.size(); i += 1) {
        lines.push_back("RANK pos=" + to_string(static_cast<i64>(i + 1)) + " id=" + items[i].tid
            + " value=" + to_string(items[i].value_of(key)));
    }
    return lines;
}

}  // namespace engine
