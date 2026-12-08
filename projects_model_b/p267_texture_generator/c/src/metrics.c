#include "common.h"

int64_t met_hash(int64_t a, int64_t b, int64_t c) {
    int64_t x = (a * 1103515245LL + b * 12345LL + c * 7919LL) % HASH_MOD;
    x = (x * 48271LL + 12345LL) % HASH_MOD;
    x = (x * 16807LL + 7LL) % HASH_MOD;
    return x;
}

int64_t met_raw_sample(const Texture *tex, int64_t index) {
    int64_t base = met_hash(tex->seed, index, tex->scale);
    int64_t grain = met_hash(tex->seed + 31, index, tex->octaves);
    int64_t value = base % 256;
    value += ((grain % 128) * tex->octaves) / 8;
    int64_t delta = value - 128;
    if (delta >= 0) {
        delta = (delta * tex->contrast) / 100;
    } else {
        delta = -(((-delta) * tex->contrast) / 100);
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

void met_render_pixels(const Texture *tex, int64_t *pixels) {
    int64_t raw[GRID_SIZE];
    for (int i = 0; i < GRID_SIZE; i += 1) {
        raw[i] = met_raw_sample(tex, (int64_t)i);
    }
    for (int i = 0; i < GRID_SIZE; i += 1) {
        if (tex->tiling == TILE_SEAMLESS) {
            pixels[i] = (raw[i] + raw[(i + 1) % GRID_SIZE]) / 2;
        } else {
            pixels[i] = raw[i];
        }
    }
}

void met_evaluate(const int64_t *pixels, int n, Metrics *out) {
    int64_t ordered[GRID_SIZE];
    for (int i = 0; i < n; i += 1) {
        ordered[i] = pixels[i];
    }
    for (int i = 1; i < n; i += 1) {
        int64_t key = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > key) {
            ordered[j + 1] = ordered[j];
            j -= 1;
        }
        ordered[j + 1] = key;
    }
    int64_t total = 0;
    int64_t energy = 0;
    int64_t covered = 0;
    int64_t checksum = 0;
    int seen[256];
    memset(seen, 0, sizeof seen);
    int64_t unique = 0;
    for (int i = 0; i < n; i += 1) {
        int64_t value = pixels[i];
        total += value;
        energy += value * value;
        if (value >= 128) {
            covered += 1;
        }
        checksum += value * (int64_t)(i + 1);
        if (seen[value] == 0) {
            seen[value] = 1;
            unique += 1;
        }
    }
    out->mean = total / n;
    out->median = ordered[(n - 1) / 2];
    out->minimum = ordered[0];
    out->maximum = ordered[n - 1];
    out->spread = out->maximum - out->minimum;
    out->energy = energy / n;
    out->coverage_bp = covered * 10000 / n;
    out->unique = unique;
    out->checksum = checksum % 1000000;
}

void met_histogram(const int64_t *pixels, int n, int64_t *bins) {
    for (int i = 0; i < HIST_BINS; i += 1) {
        bins[i] = 0;
    }
    for (int i = 0; i < n; i += 1) {
        int64_t bin = (pixels[i] * HIST_BINS) / 256;
        bins[bin] += 1;
    }
    for (int i = 0; i < HIST_BINS; i += 1) {
        bins[i] = bins[i] * 10000 / n;
    }
}

void ob_init(OutBuf *buf) {
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
}

void ob_free(OutBuf *buf) {
    free(buf->data);
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
}

static void ob_reserve(OutBuf *buf, size_t need) {
    if (need <= buf->cap) {
        return;
    }
    size_t cap = buf->cap == 0 ? 256 : buf->cap;
    while (cap < need) {
        cap *= 2;
    }
    char *grown = (char *)realloc(buf->data, cap);
    if (grown == NULL) {
        return;
    }
    buf->data = grown;
    buf->cap = cap;
}

void ob_append(OutBuf *buf, const char *text) {
    size_t need = buf->len + strlen(text) + 1;
    ob_reserve(buf, need);
    if (need > buf->cap) {
        return;
    }
    size_t len = strlen(text);
    memcpy(buf->data + buf->len, text, len);
    buf->len += len;
    buf->data[buf->len] = '\0';
}

void ob_appendf(OutBuf *buf, const char *fmt, ...) {
    char tmp[512];
    va_list args;
    va_start(args, fmt);
    vsnprintf(tmp, sizeof tmp, fmt, args);
    va_end(args);
    ob_append(buf, tmp);
}

void ob_newline(OutBuf *buf) {
    ob_append(buf, "\n");
}

void met_format_report(const Texture *tex, OutBuf *out) {
    int64_t pixels[GRID_SIZE];
    int64_t bins[HIST_BINS];
    Metrics met;
    met_render_pixels(tex, pixels);
    met_evaluate(pixels, GRID_SIZE, &met);
    met_histogram(pixels, GRID_SIZE, bins);
    ob_appendf(out, "REPORT id=%s blend=%s tiling=%s\n",
               tex->id, dom_blend_name(tex->blend), dom_tiling_name(tex->tiling));
    ob_appendf(out,
               "METRICS mean=%" PRId64 " median=%" PRId64 " min=%" PRId64 " max=%" PRId64
               " spread=%" PRId64 " energy=%" PRId64 " coverage_bp=%" PRId64
               " unique=%" PRId64 " checksum=%" PRId64 "\n",
               met.mean, met.median, met.minimum, met.maximum, met.spread,
               met.energy, met.coverage_bp, met.unique, met.checksum);
    ob_append(out, "HISTOGRAM");
    for (int i = 0; i < HIST_BINS; i += 1) {
        ob_appendf(out, " b%d=%" PRId64, i, bins[i]);
    }
    ob_newline(out);
}

void met_format_report_all(const RegState *reg, OutBuf *out) {
    int count = reg_count(reg);
    if (count == 0) {
        ob_append(out, "REPORT ALL count=0\n");
        return;
    }
    int seam = 0;
    int64_t checksum = 0;
    for (int i = 0; i < count; i += 1) {
        if (reg->items[i].tiling == TILE_SEAMLESS) {
            seam += 1;
        }
        int64_t pixels[GRID_SIZE];
        Metrics met;
        met_render_pixels(&reg->items[i], pixels);
        met_evaluate(pixels, GRID_SIZE, &met);
        checksum += met.checksum;
    }
    ob_appendf(out, "REPORT ALL count=%d\n", count);
    ob_appendf(out,
               "STATS avg_contrast=%" PRId64 " avg_scale=%" PRId64 " avg_octaves=%" PRId64
               " seam_bp=%" PRId64 " checksum=%" PRId64 "\n",
               reg_total(reg, "contrast") / count, reg_total(reg, "scale") / count,
               reg_total(reg, "octaves") / count, (int64_t)seam * 10000 / count,
               checksum % 1000000);
}

void met_format_filter(const Texture *items, int n, OutBuf *out) {
    ob_appendf(out, "FILTER count=%d\n", n);
    char rendered[256];
    for (int i = 0; i < n; i += 1) {
        dom_render_key(&items[i], rendered, sizeof rendered);
        ob_appendf(out, "ITEM %s\n", rendered);
    }
}

void met_format_leaderboard(const char *key, const Texture *items, int n, OutBuf *out) {
    ob_appendf(out, "LEADERBOARD key=%s top=%d\n", key, n);
    for (int i = 0; i < n; i += 1) {
        ob_appendf(out, "RANK pos=%d id=%s value=%" PRId64 "\n",
                   i + 1, items[i].id, dom_value_of(&items[i], key));
    }
}
