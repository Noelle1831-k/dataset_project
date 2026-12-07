#include "common.h"

typedef struct {
    bool has_placed, has_frame, has_layer, has_min, has_max, has_limit;
    bool seen_placed, seen_frame, seen_layer, seen_min, seen_max, seen_sort, seen_order, seen_limit;
    bool descending;
    int64_t placed, layer, min_scale, max_scale, limit;
    Frame frame;
    char sort[8];
} FilterParams;

static bool parse_filter(char *tokens[], int ntok, FilterParams *params) {
    memset(params, 0, sizeof(*params));
    strcpy(params->sort, "id");
    for (int i = 0; i < ntok; ++i) {
        char *key = NULL, *raw = NULL;
        if (!lex_field(tokens[i], &key, &raw)) return false;
        if (strcmp(key, "placed") == 0) {
            if (params->seen_placed || !lex_parse_int(raw, 0, 1, &params->placed)) return false;
            params->seen_placed = true;
            params->has_placed = true;
        } else if (strcmp(key, "frame") == 0) {
            if (params->seen_frame || !lex_frame(raw, &params->frame)) return false;
            params->seen_frame = true;
            params->has_frame = true;
        } else if (strcmp(key, "layer") == 0) {
            if (params->seen_layer || !lex_parse_int(raw, 0, 9, &params->layer)) return false;
            params->seen_layer = true;
            params->has_layer = true;
        } else if (strcmp(key, "min_scale") == 0) {
            if (params->seen_min || !lex_parse_int(raw, 1000, 20000, &params->min_scale)) return false;
            params->seen_min = true;
            params->has_min = true;
        } else if (strcmp(key, "max_scale") == 0) {
            if (params->seen_max || !lex_parse_int(raw, 1000, 20000, &params->max_scale)) return false;
            params->seen_max = true;
            params->has_max = true;
        } else if (strcmp(key, "sort") == 0) {
            if (params->seen_sort) return false;
            for (char *p = raw; *p != '\0'; ++p) *p = (char)tolower((unsigned char)*p);
            if (strcmp(raw, "id") != 0 && strcmp(raw, "area") != 0
                && strcmp(raw, "scale") != 0 && strcmp(raw, "layer") != 0) return false;
            strncpy(params->sort, raw, sizeof(params->sort) - 1);
            params->seen_sort = true;
        } else if (strcmp(key, "order") == 0) {
            if (params->seen_order) return false;
            for (char *p = raw; *p != '\0'; ++p) *p = (char)tolower((unsigned char)*p);
            if (strcmp(raw, "asc") == 0) params->descending = false;
            else if (strcmp(raw, "desc") == 0) params->descending = true;
            else return false;
            params->seen_order = true;
        } else if (strcmp(key, "limit") == 0) {
            if (params->seen_limit || !lex_parse_int(raw, 1, 128, &params->limit)) return false;
            params->seen_limit = true;
            params->has_limit = true;
        } else {
            return false;
        }
    }
    if (params->has_min && params->has_max && params->min_scale > params->max_scale) return false;
    return true;
}

static int photo_compare(const FilterParams *params, const Photo *a, const Photo *b) {
    int compare = 0;
    if (strcmp(params->sort, "id") == 0) {
        compare = strcmp(a->id, b->id);
        if (compare != 0) return params->descending ? -compare : compare;
        return 0;
    }
    int64_t av = 0, bv = 0;
    if (strcmp(params->sort, "area") == 0) {
        av = dom_visible_area(a); bv = dom_visible_area(b);
    } else if (strcmp(params->sort, "scale") == 0) {
        av = a->scale_bp; bv = b->scale_bp;
    } else {
        av = a->layer; bv = b->layer;
    }
    if (av != bv) {
        if (params->descending) return av > bv ? -1 : 1;
        return av < bv ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static void render_item(const Photo *photo) {
    Dims dims = dom_dims(photo);
    printf("ITEM id=%s frame=%s placed=%d layer=%" PRId64 " x=%" PRId64 " y=%" PRId64
           " scale_bp=%" PRId64 " rot=%" PRId64 " outer=%" PRId64 "x%" PRId64 " area=%" PRId64 "\n",
           photo->id, frame_name(photo->frame), photo->placed ? 1 : 0, photo->layer,
           photo->x, photo->y, photo->scale_bp, photo->rotation, dims.width,
           dims.height, dom_visible_area(photo));
}

int srch_run_filter(const Registry *reg, char *tokens[], int ntok) {
    FilterParams params;
    if (!parse_filter(tokens, ntok, &params)) { printf("ERR BAD_ARGS\n"); return 0; }
    Photo all[MAX_ITEMS], selected[MAX_ITEMS];
    int total_count = reg_collect(reg, all);
    int count = 0;
    for (int i = 0; i < total_count; ++i) {
        Photo *photo = &all[i];
        if (params.has_placed && (photo->placed ? 1 : 0) != params.placed) continue;
        if (params.has_frame && photo->frame != params.frame) continue;
        if (params.has_layer && photo->layer != params.layer) continue;
        if (params.has_min && photo->scale_bp < params.min_scale) continue;
        if (params.has_max && photo->scale_bp > params.max_scale) continue;
        selected[count++] = *photo;
    }
    int total = count;
    for (int i = 1; i < count; ++i) {
        Photo key = selected[i];
        int j = i - 1;
        while (j >= 0 && photo_compare(&params, &selected[j], &key) > 0) {
            selected[j + 1] = selected[j];
            --j;
        }
        selected[j + 1] = key;
    }
    int shown = count;
    if (params.has_limit && shown > params.limit) shown = (int)params.limit;
    printf("FILTER count=%d total=%d\n", shown, total);
    for (int i = 0; i < shown; ++i) render_item(&selected[i]);
    return 1;
}
