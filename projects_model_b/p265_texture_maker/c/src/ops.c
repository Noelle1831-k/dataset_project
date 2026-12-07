#include "common.h"

static bool ops_mode(const char *text, const char *a, const char *b, const char *c, const char *d) {
    char mode[12];
    snprintf(mode, sizeof(mode), "%s", text);
    lex_upper(mode);
    return strcmp(mode, a) == 0 || strcmp(mode, b) == 0 || strcmp(mode, c) == 0 || strcmp(mode, d) == 0;
}

static StatusCode ops_texture(Registry *registry, const char *text, Texture **out) {
    char ident[MAX_ID + 1];
    StatusCode status = lex_decode_id(text, ident);
    if (status != ST_OK) return status;
    return reg_get(registry, ident, out);
}

StatusCode ops_create(Registry *registry, const TokenList *args, char *line, size_t cap) {
    char ident[MAX_ID + 1];
    int64_t width = 0, height = 0, seed = 0;
    StatusCode status = lex_decode_id(args->item[1], ident);
    if (status != ST_OK) return status;
    if (lex_to_int(args->item[2], 1, MAX_SIDE, &width) != ST_OK) return ST_BAD_ARG;
    if (lex_to_int(args->item[3], 1, MAX_SIDE, &height) != ST_OK) return ST_BAD_ARG;
    if (lex_to_int(args->item[4], 0, 2147483647, &seed) != ST_OK) return ST_BAD_ARG;
    if (reg_has(registry, ident)) return ST_EXISTS;
    Texture texture;
    memset(&texture, 0, sizeof(texture));
    status = dom_create(&texture, ident, (int)width, (int)height, seed);
    if (status != ST_OK) return status;
    status = reg_add(registry, &texture);
    if (status != ST_OK) {
        dom_free(&texture);
        return status;
    }
    snprintf(line, cap, "OK CREATE %s %d %d", ident, (int)width, (int)height);
    return ST_OK;
}

StatusCode ops_brush(Registry *registry, JournalLog *journal, const TokenList *args, char *line, size_t cap) {
    Texture *texture = NULL;
    StatusCode status = ops_texture(registry, args->item[1], &texture);
    if (status != ST_OK) return status;
    int64_t x = 0, y = 0, radius = 0, value = 0;
    if (lex_to_int(args->item[2], 0, texture->width - 1, &x) != ST_OK) return ST_BAD_ARG;
    if (lex_to_int(args->item[3], 0, texture->height - 1, &y) != ST_OK) return ST_BAD_ARG;
    if (lex_to_int(args->item[4], 0, 16, &radius) != ST_OK) return ST_BAD_ARG;
    if (lex_to_int(args->item[5], 0, 255, &value) != ST_OK) return ST_BAD_ARG;
    if (!ops_mode(args->item[6], "SET", "ADD", "SUB", "MAX")) return ST_MODE;
    char mode[12];
    snprintf(mode, sizeof(mode), "%s", args->item[6]);
    lex_upper(mode);
    jrn_record(journal, texture, "BRUSH");
    int changed = 0;
    int cx = (int)x, cy = (int)y, radius_i = (int)radius, value_i = (int)value;
    for (int py = (cy - radius_i > 0) ? cy - radius_i : 0; py < texture->height && py <= cy + radius_i; py++) {
        for (int px = (cx - radius_i > 0) ? cx - radius_i : 0; px < texture->width && px <= cx + radius_i; px++) {
            if ((px - cx) * (px - cx) + (py - cy) * (py - cy) > radius_i * radius_i) continue;
            int old = texture->grid[py * texture->width + px];
            int next = value_i;
            if (strcmp(mode, "ADD") == 0) next = dom_clamp8(old + value_i);
            else if (strcmp(mode, "SUB") == 0) next = dom_clamp8(old - value_i);
            else if (strcmp(mode, "MAX") == 0) next = old > value_i ? old : value_i;
            if (next != old) {
                texture->grid[py * texture->width + px] = next;
                changed++;
            }
        }
    }
    texture->revision++;
    snprintf(line, cap, "OK BRUSH %s %d %" PRId64, texture->ident, changed, dom_checksum(texture));
    return ST_OK;
}

StatusCode ops_noise(Registry *registry, JournalLog *journal, const TokenList *args, char *line, size_t cap) {
    Texture *texture = NULL;
    StatusCode status = ops_texture(registry, args->item[1], &texture);
    if (status != ST_OK) return status;
    int64_t scale = 0, intensity = 0, bias = 0;
    if (lex_to_int(args->item[2], 1, 32, &scale) != ST_OK) return ST_BAD_ARG;
    if (lex_to_int(args->item[3], 0, 128, &intensity) != ST_OK) return ST_BAD_ARG;
    if (lex_to_int(args->item[4], -64, 64, &bias) != ST_OK) return ST_BAD_ARG;
    jrn_record(journal, texture, "NOISE");
    int span = (int)(2 * intensity + 1);
    int changed = 0;
    int minimum = 255, maximum = 0;
    for (int y = 0; y < texture->height; y++) {
        for (int x = 0; x < texture->width; x++) {
            int64_t cell = dom_hash32(x / (int)scale, y / (int)scale, texture->seed, 11);
            int64_t delta = cell % span - intensity + bias;
            int old = texture->grid[y * texture->width + x];
            int next = dom_clamp8(old + delta);
            if (next != old) {
                texture->grid[y * texture->width + x] = next;
                changed++;
            }
        }
    }
    for (int i = 0; i < texture->width * texture->height; i++) {
        if (texture->grid[i] < minimum) minimum = texture->grid[i];
        if (texture->grid[i] > maximum) maximum = texture->grid[i];
    }
    texture->revision++;
    snprintf(line, cap, "OK NOISE %s %d %d %d", texture->ident, changed, minimum, maximum);
    return ST_OK;
}

StatusCode ops_blend(Registry *registry, JournalLog *journal, const TokenList *args, char *line, size_t cap) {
    Texture *target = NULL;
    Texture *source = NULL;
    StatusCode status = ops_texture(registry, args->item[1], &target);
    if (status != ST_OK) return status;
    status = ops_texture(registry, args->item[2], &source);
    if (status != ST_OK) return status;
    int64_t weight = 0;
    if (lex_to_int(args->item[4], 0, 100, &weight) != ST_OK) return ST_BAD_ARG;
    if (!ops_mode(args->item[3], "MIX", "ADD", "MUL", "DIFF")) return ST_MODE;
    if (target->width != source->width || target->height != source->height) return ST_STATE;
    char mode[12];
    snprintf(mode, sizeof(mode), "%s", args->item[3]);
    lex_upper(mode);
    jrn_record(journal, target, "BLEND");
    for (int y = 0; y < target->height; y++) {
        for (int x = 0; x < target->width; x++) {
            int a = target->grid[y * target->width + x];
            int b = source->grid[y * source->width + x];
            int next = abs(a - b);
            if (strcmp(mode, "MIX") == 0) next = (int)((a * weight + b * (100 - weight)) / 100);
            else if (strcmp(mode, "ADD") == 0) next = (a + b > 255) ? 255 : a + b;
            else if (strcmp(mode, "MUL") == 0) next = a * b / 255;
            target->grid[y * target->width + x] = next;
        }
    }
    target->revision++;
    snprintf(line, cap, "OK BLEND %s %s %" PRId64, target->ident, mode, dom_checksum(target));
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, JournalLog *journal, const TokenList *args, char *line, size_t cap) {
    Texture *texture = NULL;
    StatusCode status = ops_texture(registry, args->item[1], &texture);
    if (status != ST_OK) return status;
    int64_t steps = 0;
    if (lex_to_int(args->item[2], 1, 100, &steps) != ST_OK) return ST_BAD_ARG;
    status = jrn_restore(journal, texture, (int)steps);
    if (status != ST_OK) return status;
    snprintf(line, cap, "OK ROLLBACK %s %" PRId64 " %" PRId64, texture->ident, steps, dom_checksum(texture));
    return ST_OK;
}
