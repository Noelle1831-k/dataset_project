#include "common.h"

void sl_clear(StrList *list) {
    list->count = 0;
}

int sl_push(StrList *list, const char *text) {
    if (list->count >= MAX_LINES) {
        return 0;
    }
    snprintf(list->lines[list->count], LINE_CAP, "%s", text);
    list->count += 1;
    return 1;
}

void met_evaluate(const Layout *layout, Metrics *out) {
    int64_t areas[MAX_FRAMES];
    memset(out, 0, sizeof(*out));
    out->frames = layout->frames.count;
    out->canvas = (int64_t)layout->width * (int64_t)layout->height;
    for (int i = 0; i < out->frames; ++i) {
        const Frame *frame = &layout->frames.items[i];
        int64_t area = dom_area(frame);
        out->total += area;
        out->border_px += dom_ring_px(frame);
        areas[i] = area;
    }
    out->used = out->total < out->canvas ? out->total : out->canvas;
    out->coverage = out->canvas <= 0 ? 0 : (out->used * 10000) / out->canvas;
    if (out->frames > 0) {
        out->mean = out->total / out->frames;
    }
    for (int i = 1; i < out->frames; ++i) {
        int64_t key = areas[i];
        int j = i - 1;
        while (j >= 0 && areas[j] > key) {
            areas[j + 1] = areas[j];
            j -= 1;
        }
        areas[j + 1] = key;
    }
    if (out->frames > 0) {
        int mid = out->frames / 2;
        if (out->frames % 2 == 1) {
            out->median = areas[mid];
        } else {
            out->median = (areas[mid - 1] + areas[mid]) / 2;
        }
    }
    if (out->mean > 0) {
        for (int i = 0; i < out->frames; ++i) {
            int64_t area = areas[i];
            if (area * 2 < out->mean) {
                out->small += 1;
            }
            if (area > 2 * out->mean) {
                out->large += 1;
            }
        }
    }
}

void met_format_frame(const char *layout_id, const Frame *frame, char *buf, size_t cap) {
    int cx = 0;
    int cy = 0;
    dom_center(frame, &cx, &cy);
    snprintf(buf, cap,
             "FRAME %s %s x=%d y=%d w=%d h=%d border=%d z=%d area=%" PRId64 " center=%d,%d",
             layout_id, frame->photo, frame->x, frame->y, frame->w, frame->h,
             frame->border, frame->zorder, dom_area(frame), cx, cy);
}

void met_format_fit(const Layout *layout, char *buf, size_t cap) {
    Metrics stats;
    met_evaluate(layout, &stats);
    snprintf(buf, cap,
             "FIT %s frames=%d coverage_bps=%" PRId64 " used_px=%" PRId64 " free_px=%" PRId64,
             layout->ident, stats.frames, stats.coverage, stats.used,
             stats.canvas - stats.used);
}

void met_format_rank(int index, const Frame *frame, char *buf, size_t cap) {
    snprintf(buf, cap, "RANK %d %s area=%" PRId64 " border=%d z=%d",
             index, frame->photo, dom_area(frame), frame->border, frame->zorder);
}

void met_format_report(const Layout *layout, int bordered, const Frame *hero,
                       char *buf, size_t cap) {
    Metrics stats;
    met_evaluate(layout, &stats);
    snprintf(buf, cap,
             "REPORT %s canvas=%dx%d frames=%d used_px=%" PRId64 " coverage_bps=%" PRId64
             " mean_area=%" PRId64 " median_area=%" PRId64 " border_px=%" PRId64
             " bordered=%d hero=%s small=%d large=%d",
             layout->ident, layout->width, layout->height, stats.frames, stats.used,
             stats.coverage, stats.mean, stats.median, stats.border_px, bordered,
             hero == NULL ? "-" : hero->photo, stats.small, stats.large);
}
