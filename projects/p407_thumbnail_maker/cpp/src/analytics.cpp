#include "app.hpp"

int luminance(const Color &color) {
    return (299 * color.r + 587 * color.g + 114 * color.b) / 1000;
}

int coverageUnits(const Asset &asset) {
    std::vector<int> mask(static_cast<size_t>(CELLS), 0);
    for (const Layer &layer : asset.layers) {
        int x0 = (layer.x * GRID) / asset.width;
        int x1 = ((layer.x + layer.w) * GRID) / asset.width;
        int y0 = (layer.y * GRID) / asset.height;
        int y1 = ((layer.y + layer.h) * GRID) / asset.height;
        if (x1 <= x0) {
            x1 = std::min(GRID, x0 + 1);
        }
        if (y1 <= y0) {
            y1 = std::min(GRID, y0 + 1);
        }
        for (int py = y0; py < y1; ++py) {
            int base = py * GRID;
            for (int px = x0; px < x1; ++px) {
                mask[static_cast<size_t>(base + px)] = 1;
            }
        }
    }
    int covered = 0;
    for (int value : mask) {
        covered += value;
    }
    return covered;
}

int assetScore(const Asset &asset) {
    int covered = coverageUnits(asset);
    int coverage = (covered * 10000) / CELLS;
    int low = luminance(asset.bg);
    int high = low;
    for (const Layer &layer : asset.layers) {
        int value = luminance(layer.color);
        low = std::min(low, value);
        high = std::max(high, value);
    }
    int textCount = 0;
    int shapeCount = 0;
    int labelTotal = 0;
    for (const Layer &layer : asset.layers) {
        if (layer.kind == "text") {
            textCount += 1;
            labelTotal += static_cast<int>(layer.label.size());
        } else {
            shapeCount += 1;
        }
    }
    int detail = std::min(300, textCount * 55 + shapeCount * 25 + labelTotal * 8);
    int a = asset.width * 9;
    int b = asset.height * 16;
    int ratio = (std::abs(a - b) * 1000) / std::max(a, b);
    int balance = std::abs(coverage - 4000) / 8;
    int bonus = std::min(35, asset.filters * 7);
    int score = 480 + (high - low) * 2 + detail - ratio / 3 - balance / 2 + bonus;
    return std::max(0, std::min(1000, score));
}

std::vector<Pixel> preview(const Asset &asset) {
    std::vector<Pixel> pixels(static_cast<size_t>(CELLS));
    for (int index = 0; index < CELLS; ++index) {
        pixels[static_cast<size_t>(index)] = {asset.bg.r, asset.bg.g, asset.bg.b};
    }
    for (const Layer &layer : asset.layers) {
        int x0 = (layer.x * GRID) / asset.width;
        int x1 = ((layer.x + layer.w) * GRID) / asset.width;
        int y0 = (layer.y * GRID) / asset.height;
        int y1 = ((layer.y + layer.h) * GRID) / asset.height;
        if (x1 <= x0) {
            x1 = std::min(GRID, x0 + 1);
        }
        if (y1 <= y0) {
            y1 = std::min(GRID, y0 + 1);
        }
        int shift = 0;
        if (layer.kind == "text") {
            for (char ch : layer.label) {
                shift = (shift * 31 + ch) % 251;
            }
            shift = shift % 17 - 8;
        }
        for (int py = y0; py < y1; ++py) {
            for (int px = x0; px < x1; ++px) {
                int jitter = (px + py) % 3 - 1;
                int r = std::max(0, std::min(255, layer.color.r + shift + jitter));
                int g = std::max(0, std::min(255, layer.color.g + shift + jitter));
                int b = std::max(0, std::min(255, layer.color.b + shift + jitter));
                pixels[static_cast<size_t>(py * GRID + px)] = {r, g, b};
            }
        }
    }
    return pixels;
}

std::vector<int> quantized(const std::vector<Pixel> &pixels) {
    std::vector<int> codes;
    codes.reserve(pixels.size());
    for (const Pixel &pixel : pixels) {
        int code = ((pixel.r >> 4) << 8) | ((pixel.g >> 4) << 4) | (pixel.b >> 4);
        codes.push_back(code);
    }
    return codes;
}

void exportValues(const Asset &asset, const std::string &fmt, int &size, long long &checksum) {
    std::vector<Pixel> pixels = preview(asset);
    std::vector<int> codes = quantized(pixels);
    int runs = 1;
    for (int index = 1; index < CELLS; ++index) {
        if (codes[static_cast<size_t>(index)] != codes[static_cast<size_t>(index - 1)]) {
            runs += 1;
        }
    }
    int payload = runs * 5 + CELLS / 4;
    int labelTotal = 0;
    for (const Layer &layer : asset.layers) {
        labelTotal += static_cast<int>(layer.label.size());
    }
    if (fmt == "png") {
        size = 200 + payload + labelTotal * 11 + static_cast<int>(asset.layers.size()) * 7;
    } else if (fmt == "jpg") {
        size = 120 + payload / 2 + static_cast<int>(asset.layers.size()) * 13 + asset.filters * 9;
    } else {
        size = 100 + (payload * 3) / 4 + labelTotal * 5 + asset.filters * 11;
    }
    checksum = 17;
    for (int index = 0; index < CELLS; ++index) {
        checksum = (checksum * 131 + codes[static_cast<size_t>(index)] * 7 + index * 3)
            % CHECKSUM_MOD;
    }
    int salt = 0;
    if (fmt == "jpg") {
        salt = 11;
    } else if (fmt == "webp") {
        salt = 29;
    }
    checksum = (checksum + salt * 1000003LL) % CHECKSUM_MOD;
}

std::string cmdExport(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    Asset *asset = getAsset(state, tokens[1]);
    if (asset == nullptr) {
        return "ERR NOTFOUND";
    }
    std::string fmt = parseFormat(tokens[2]);
    if (fmt.empty()) {
        return "ERR FORMAT";
    }
    int size = 0;
    long long checksum = 0;
    exportValues(*asset, fmt, size, checksum);
    recordState(state);
    asset->last_format = fmt;
    asset->exports += 1;
    return "EXPORTED " + asset->id + " " + fmt + " " + std::to_string(size) + " "
        + std::to_string(checksum);
}

std::string statsReport(const State &state) {
    if (state.assets.empty()) {
        return "STATS assets=0 layers=0 area=0 avg=0 median=0 top=- exports=0 png=0 jpg=0 webp=0";
    }
    int totalArea = 0;
    int totalLayers = 0;
    int totalExports = 0;
    int png = 0;
    int jpg = 0;
    int webp = 0;
    std::vector<int> scores;
    for (const Asset &asset : state.assets) {
        totalArea += asset.width * asset.height;
        totalLayers += static_cast<int>(asset.layers.size());
        totalExports += asset.exports;
        scores.push_back(assetScore(asset));
        if (asset.exports > 0) {
            if (asset.last_format == "png") {
                png += 1;
            } else if (asset.last_format == "jpg") {
                jpg += 1;
            } else {
                webp += 1;
            }
        }
    }
    std::sort(scores.begin(), scores.end());
    int totalScore = 0;
    for (int value : scores) {
        totalScore += value;
    }
    int avg = totalScore / static_cast<int>(scores.size());
    int median = scores[scores.size() / 2];
    const Asset *best = &state.assets[0];
    int bestScore = assetScore(*best);
    for (size_t index = 1; index < state.assets.size(); ++index) {
        const Asset &asset = state.assets[index];
        int value = assetScore(asset);
        if (value > bestScore || (value == bestScore && asset.id < best->id)) {
            best = &asset;
            bestScore = value;
        }
    }
    return "STATS assets=" + std::to_string(state.assets.size())
        + " layers=" + std::to_string(totalLayers)
        + " area=" + std::to_string(totalArea)
        + " avg=" + std::to_string(avg)
        + " median=" + std::to_string(median)
        + " top=" + best->id
        + " exports=" + std::to_string(totalExports)
        + " png=" + std::to_string(png)
        + " jpg=" + std::to_string(jpg)
        + " webp=" + std::to_string(webp);
}
