#include "common.h"

static ReportData met_statistics(const Texture *texture) {
    ReportData data;
    memset(&data, 0, sizeof(data));
    data.count = texture->width * texture->height;
    int *ordered = (int *)malloc((size_t)data.count * sizeof(int));
    if (ordered == NULL) return data;
    memcpy(ordered, texture->grid, (size_t)data.count * sizeof(int));
    for (int i = 1; i < data.count; i++) {
        int value = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > value) {
            ordered[j + 1] = ordered[j];
            j--;
        }
        ordered[j + 1] = value;
    }
    for (int i = 0; i < data.count; i++) data.total += ordered[i];
    data.minimum = ordered[0];
    data.maximum = ordered[data.count - 1];
    data.mean_bp = data.total * 100 / data.count;
    if (data.count % 2 == 0) data.median = (ordered[data.count / 2 - 1] + ordered[data.count / 2]) / 2;
    else data.median = ordered[data.count / 2];
    int index = (90 * data.count + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= data.count) index = data.count - 1;
    data.p90 = ordered[index];
    data.edge = dom_edge_error(texture);
    data.checksum = dom_checksum(texture);
    srch_histogram(texture, data.bands);
    free(ordered);
    return data;
}

void met_report(const Texture *texture, int history_depth) {
    ReportData data = met_statistics(texture);
    printf("REPORT %s\n", texture->ident);
    printf("SIZE %d %d\n", texture->width, texture->height);
    printf("MIN %d\n", data.minimum);
    printf("MAX %d\n", data.maximum);
    printf("MEAN_BP %" PRId64 "\n", data.mean_bp);
    printf("MEDIAN %d\n", data.median);
    printf("P90 %d\n", data.p90);
    printf("EDGE_ERR %" PRId64 "\n", data.edge);
    printf("SUM %" PRId64 "\n", data.total);
    printf("CHECKSUM %" PRId64 "\n", data.checksum);
    printf("BANDS %d %d %d %d\n", data.bands[0], data.bands[1], data.bands[2], data.bands[3]);
    printf("HISTORY %d\nEND\n", history_depth);
}

void met_leaderboard(Registry *registry, const char *metric, int limit) {
    LeaderRow rows[MAX_TEXTURES];
    int used = srch_leaderboard(registry, metric, limit, rows, MAX_TEXTURES);
    printf("LEADERBOARD %s %d\n", metric, used);
    for (int i = 0; i < used; i++) {
        printf("%d %s %" PRId64 "\n", i + 1, rows[i].ident, rows[i].value);
    }
    printf("END\n");
}
