#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : a > b ? 1 : 0;
}

int64_t met_metric_value(const Image *image, const char *field) {
    if (strcmp(field, "w") == 0) return image->width;
    if (strcmp(field, "h") == 0) return image->height;
    if (strcmp(field, "rev") == 0) return image->revision;
    return dom_ink(image);
}

bool met_int_field(const Image *image, const char *field, int64_t *value) {
    if (strcmp(field, "w") == 0) *value = image->width;
    else if (strcmp(field, "h") == 0) *value = image->height;
    else if (strcmp(field, "bg") == 0) *value = image->bg;
    else if (strcmp(field, "bright") == 0) *value = image->bright;
    else if (strcmp(field, "contrast") == 0) *value = image->contrast;
    else if (strcmp(field, "rev") == 0) *value = image->revision;
    else if (strcmp(field, "texts") == 0) *value = image->texts;
    else if (strcmp(field, "textlen") == 0) *value = image->textlen;
    else if (strcmp(field, "shapes") == 0) *value = image->shapes;
    else if (strcmp(field, "area") == 0) *value = image->area;
    else if (strcmp(field, "ink") == 0) *value = dom_ink(image);
    else return false;
    return true;
}

void met_render_row(const Image *image, char *output, size_t cap) {
    snprintf(output, cap,
             "ROW id=%s w=%" PRId64 " h=%" PRId64 " rev=%" PRId64
             " ink=%" PRId64 " state=%s",
             image->id, image->width, image->height, image->revision,
             dom_ink(image), dom_state_name(image));
}

void met_inspect(const Image *image, char *output, size_t cap) {
    snprintf(output, cap,
             "IMAGE id=%s state=%s w=%" PRId64 " h=%" PRId64 " bg=%" PRId64
             " bright=%" PRId64 " contrast=%" PRId64 " rot=%" PRId64
             " filter=%s texts=%" PRId64 " textlen=%" PRId64
             " shapes=%" PRId64 " area=%" PRId64 " ink=%" PRId64
             " rev=%" PRId64 " hash=%" PRId64,
             image->id, dom_state_name(image), image->width, image->height,
             image->bg, image->bright, image->contrast, image->rotation,
             image->filter_name, image->texts, image->textlen, image->shapes,
             image->area, dom_ink(image), image->revision, image->checksum);
}

void met_stats(const Registry *registry, char *output, size_t cap) {
    Image images[REG_MAX];
    Image active[REG_MAX];
    int total = reg_collect_all(registry, images, REG_MAX);
    int total_active = reg_collect_active(registry, active, REG_MAX);
    int removed = total - total_active;
    int64_t widths[REG_MAX];
    int64_t width_sum = 0;
    int64_t revision_sum = 0;
    int64_t max_revision = 0;
    for (int index = 0; index < total; index++) {
        widths[index] = images[index].width;
        width_sum += images[index].width;
        revision_sum += images[index].revision;
        if (images[index].revision > max_revision) max_revision = images[index].revision;
    }
    qsort(widths, (size_t)total, sizeof(int64_t), compare_i64);
    int64_t mean_width = total == 0 ? 0 : width_sum / total;
    int64_t median_width = total == 0 ? 0 : widths[(total - 1) / 2];
    int64_t p90_width = total == 0 ? 0 : widths[((total - 1) * 90) / 100];
    int64_t mean_revision = total == 0 ? 0 : revision_sum / total;
    int64_t inksum = 0;
    for (int index = 0; index < total_active; index++) {
        inksum += dom_ink(&active[index]);
    }
    int64_t mean_ink = total_active == 0 ? 0 : inksum / total_active;
    int64_t outliers = 0;
    for (int index = 0; index < total_active; index++) {
        if (dom_ink(&active[index]) > mean_ink) outliers++;
    }
    int filters = reg_filter_distinct(registry);
    snprintf(output, cap,
             "STATS total=%d active=%d removed=%d mean_w=%" PRId64
             " median_w=%" PRId64 " p90_w=%" PRId64 " mean_rev=%" PRId64
             " max_rev=%" PRId64 " inksum=%" PRId64 " outliers=%" PRId64
             " filters=%d",
             total, total_active, removed, mean_width, median_width, p90_width,
             mean_revision, max_revision, inksum, outliers, filters);
}
