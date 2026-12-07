#include "app.h"

int luminance(const Color *color) {
    return (299 * color->r + 587 * color->g + 114 * color->b) / 1000;
}

int coverage_units(const Asset *asset) {
    int mask[CELLS];
    memset(mask, 0, sizeof(mask));
    for (int i = 0; i < asset->layer_count; ++i) {
        const Layer *layer = &asset->layers[i];
        int x0 = (layer->x * GRID) / asset->width;
        int x1 = ((layer->x + layer->w) * GRID) / asset->width;
        int y0 = (layer->y * GRID) / asset->height;
        int y1 = ((layer->y + layer->h) * GRID) / asset->height;
        if (x1 <= x0) {
            x1 = x0 + 1 < GRID ? x0 + 1 : GRID;
        }
        if (y1 <= y0) {
            y1 = y0 + 1 < GRID ? y0 + 1 : GRID;
        }
        for (int py = y0; py < y1; ++py) {
            int base = py * GRID;
            for (int px = x0; px < x1; ++px) {
                mask[base + px] = 1;
            }
        }
    }
    int covered = 0;
    for (int i = 0; i < CELLS; ++i) {
        covered += mask[i];
    }
    return covered;
}

int asset_score(const Asset *asset) {
    int covered = coverage_units(asset);
    int coverage = (covered * 10000) / CELLS;
    int low = luminance(&asset->bg);
    int high = low;
    for (int i = 0; i < asset->layer_count; ++i) {
        int value = luminance(&asset->layers[i].color);
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    int text_count = 0;
    int shape_count = 0;
    int label_total = 0;
    for (int i = 0; i < asset->layer_count; ++i) {
        if (asset->layers[i].kind == KIND_TEXT) {
            text_count += 1;
            label_total += asset->layers[i].label_len;
        } else {
            shape_count += 1;
        }
    }
    int detail = text_count * 55 + shape_count * 25 + label_total * 8;
    if (detail > 300) {
        detail = 300;
    }
    int a = asset->width * 9;
    int b = asset->height * 16;
    int diff = a > b ? a - b : b - a;
    int maximum = a > b ? a : b;
    int ratio = (diff * 1000) / maximum;
    int balance = (coverage > 4000 ? coverage - 4000 : 4000 - coverage) / 8;
    int bonus = asset->filters * 7;
    if (bonus > 35) {
        bonus = 35;
    }
    int score = 480 + (high - low) * 2 + detail - ratio / 3 - balance / 2 + bonus;
    if (score < 0) {
        return 0;
    }
    if (score > 1000) {
        return 1000;
    }
    return score;
}

void make_preview(const Asset *asset, Pixel pixels[CELLS]) {
    for (int i = 0; i < CELLS; ++i) {
        pixels[i].r = asset->bg.r;
        pixels[i].g = asset->bg.g;
        pixels[i].b = asset->bg.b;
    }
    for (int i = 0; i < asset->layer_count; ++i) {
        const Layer *layer = &asset->layers[i];
        int x0 = (layer->x * GRID) / asset->width;
        int x1 = ((layer->x + layer->w) * GRID) / asset->width;
        int y0 = (layer->y * GRID) / asset->height;
        int y1 = ((layer->y + layer->h) * GRID) / asset->height;
        if (x1 <= x0) {
            x1 = x0 + 1 < GRID ? x0 + 1 : GRID;
        }
        if (y1 <= y0) {
            y1 = y0 + 1 < GRID ? y0 + 1 : GRID;
        }
        int shift = 0;
        if (layer->kind == KIND_TEXT) {
            for (int j = 0; j < layer->label_len; ++j) {
                shift = (shift * 31 + layer->label[j]) % 251;
            }
            shift = shift % 17 - 8;
        }
        for (int py = y0; py < y1; ++py) {
            for (int px = x0; px < x1; ++px) {
                int jitter = (px + py) % 3 - 1;
                int r = layer->color.r + shift + jitter;
                int g = layer->color.g + shift + jitter;
                int b = layer->color.b + shift + jitter;
                if (r < 0) {
                    r = 0;
                } else if (r > 255) {
                    r = 255;
                }
                if (g < 0) {
                    g = 0;
                } else if (g > 255) {
                    g = 255;
                }
                if (b < 0) {
                    b = 0;
                } else if (b > 255) {
                    b = 255;
                }
                pixels[py * GRID + px].r = r;
                pixels[py * GRID + px].g = g;
                pixels[py * GRID + px].b = b;
            }
        }
    }
}

void export_values(const Asset *asset, int fmt, int *size, long long *checksum) {
    Pixel pixels[CELLS];
    int codes[CELLS];
    make_preview(asset, pixels);
    for (int i = 0; i < CELLS; ++i) {
        codes[i] = ((pixels[i].r >> 4) << 8) | ((pixels[i].g >> 4) << 4)
            | (pixels[i].b >> 4);
    }
    int runs = 1;
    for (int i = 1; i < CELLS; ++i) {
        if (codes[i] != codes[i - 1]) {
            runs += 1;
        }
    }
    int payload = runs * 5 + CELLS / 4;
    int label_total = 0;
    for (int i = 0; i < asset->layer_count; ++i) {
        label_total += asset->layers[i].label_len;
    }
    if (fmt == FMT_PNG) {
        *size = 200 + payload + label_total * 11 + asset->layer_count * 7;
    } else if (fmt == FMT_JPG) {
        *size = 120 + payload / 2 + asset->layer_count * 13 + asset->filters * 9;
    } else {
        *size = 100 + (payload * 3) / 4 + label_total * 5 + asset->filters * 11;
    }
    *checksum = 17;
    for (int i = 0; i < CELLS; ++i) {
        *checksum = (*checksum * 131 + codes[i] * 7 + i * 3) % CHECKSUM_MOD;
    }
    int salt = 0;
    if (fmt == FMT_JPG) {
        salt = 11;
    } else if (fmt == FMT_WEBP) {
        salt = 29;
    }
    *checksum = (*checksum + salt * 1000003LL) % CHECKSUM_MOD;
}

void cmd_export(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (count != 3) {
        snprintf(out, OUT_SIZE, "ERR SYNTAX");
        return;
    }
    Asset *asset = get_asset(state, tokens[1]);
    if (asset == NULL) {
        snprintf(out, OUT_SIZE, "ERR NOTFOUND");
        return;
    }
    int fmt = parse_format(tokens[2]);
    if (fmt == FMT_NONE) {
        snprintf(out, OUT_SIZE, "ERR FORMAT");
        return;
    }
    int size = 0;
    long long checksum = 0;
    export_values(asset, fmt, &size, &checksum);
    record_state(state);
    asset->last_format = fmt;
    asset->exports += 1;
    snprintf(out, OUT_SIZE, "EXPORTED %s %s %d %lld",
             asset->id, format_name(fmt), size, checksum);
}

static void ordered_scores(int scores[], int count) {
    for (int i = 1; i < count; ++i) {
        int value = scores[i];
        int j = i - 1;
        while (j >= 0 && scores[j] > value) {
            scores[j + 1] = scores[j];
            j -= 1;
        }
        scores[j + 1] = value;
    }
}

void stats_report(const State *state, char *out) {
    if (state->asset_count == 0) {
        snprintf(out, OUT_SIZE,
                 "STATS assets=0 layers=0 area=0 avg=0 median=0 top=- exports=0 png=0 jpg=0 webp=0");
        return;
    }
    int total_area = 0;
    int total_layers = 0;
    int total_exports = 0;
    int png = 0;
    int jpg = 0;
    int webp = 0;
    int scores[MAX_ASSETS];
    for (int i = 0; i < state->asset_count; ++i) {
        const Asset *asset = &state->assets[i];
        total_area += asset->width * asset->height;
        total_layers += asset->layer_count;
        total_exports += asset->exports;
        scores[i] = asset_score(asset);
        if (asset->exports > 0) {
            if (asset->last_format == FMT_PNG) {
                png += 1;
            } else if (asset->last_format == FMT_JPG) {
                jpg += 1;
            } else {
                webp += 1;
            }
        }
    }
    ordered_scores(scores, state->asset_count);
    int total_score = 0;
    for (int i = 0; i < state->asset_count; ++i) {
        total_score += scores[i];
    }
    int avg = total_score / state->asset_count;
    int median = scores[state->asset_count / 2];
    const Asset *best = &state->assets[0];
    int best_score = asset_score(best);
    for (int i = 1; i < state->asset_count; ++i) {
        const Asset *asset = &state->assets[i];
        int value = asset_score(asset);
        if (value > best_score
            || (value == best_score && strcmp(asset->id, best->id) < 0)) {
            best = asset;
            best_score = value;
        }
    }
    snprintf(out, OUT_SIZE,
             "STATS assets=%d layers=%d area=%d avg=%d median=%d top=%s exports=%d png=%d jpg=%d webp=%d",
             state->asset_count, total_layers, total_area, avg, median,
             best->id, total_exports, png, jpg, webp);
}
