#include "common.h"

static int cmp_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_evaluate(const FitRecord *records, int count, int pieces, int slots, Summary *out) {
    int values[MAX_PIECES];
    int i;
    int total = 0;
    int denom;
    memset(out, 0, sizeof(*out));
    out->slots = slots;
    out->pieces = pieces;
    for (i = 0; i < count; ++i) {
        values[i] = records[i].points;
        total += records[i].points;
        if (records[i].cls == CLASS_EXACT) ++out->exact;
        else if (records[i].cls == CLASS_PARTIAL) ++out->partial;
        else if (records[i].cls == CLASS_MISMATCH) ++out->mismatch;
        else ++out->off;
    }
    out->score = total;
    denom = slots > 0 ? slots * 100 : 100;
    out->fit_bp = total * 10000 / denom;
    if (out->fit_bp > 10000) out->fit_bp = 10000;
    if (count > 0) {
        int index;
        int threshold;
        out->mean = total / count;
        qsort(values, (size_t)count, sizeof(int), cmp_int);
        out->median = values[(count - 1) / 2];
        index = (9 * count + 9) / 10 - 1;
        if (index >= count) index = count - 1;
        out->p90 = values[index];
        threshold = out->mean / 2;
        out->outliers = 0;
        for (i = 0; i < count; ++i) {
            if (values[i] < threshold) ++out->outliers;
        }
    }
    out->state = dom_state_name(pieces, out->exact, slots);
}

void met_print_score(const Summary *summary, const char *alert) {
    printf("SCORE state=%s exact=%d partial=%d mismatch=%d off=%d slots=%d pieces=%d "
           "score=%d fit_bp=%d mean=%d median=%d p90=%d outliers=%d alert=%s\n",
           summary->state, summary->exact, summary->partial, summary->mismatch,
           summary->off, summary->slots, summary->pieces, summary->score,
           summary->fit_bp, summary->mean, summary->median, summary->p90,
           summary->outliers, alert);
}

void met_print_list(const FitRecord *records, int count, int total) {
    int i;
    printf("LIST count=%d\n", total);
    for (i = 0; i < count; ++i) {
        const FitRecord *record = &records[i];
        printf("PIECE id=%s shape=%s x=%d y=%d rot=%d fit=%d class=%s\n",
               record->piece.id, dom_shape_name(record->piece.shape),
               record->piece.x, record->piece.y, record->piece.rot,
               record->points, dom_class_name(record->cls));
    }
}
