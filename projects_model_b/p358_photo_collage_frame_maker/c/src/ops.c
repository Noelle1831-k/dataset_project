#include "common.h"

static void ops_fail(const char *code) {
    printf("ERR %s\n", code);
}

static bool allowed_key(const char *key) {
    return strcmp(key, "frame") == 0 || strcmp(key, "scale") == 0
        || strcmp(key, "layer") == 0 || strcmp(key, "x") == 0
        || strcmp(key, "y") == 0 || strcmp(key, "rotation") == 0;
}

int ops_register(Registry *reg, char *tokens[], int ntok) {
    if (ntok != 4 || !lex_valid_id(tokens[0])) { ops_fail("BAD_ARGS"); return 0; }
    int64_t width = 0, height = 0;
    Frame frame = FR_NONE;
    if (!lex_parse_int(tokens[1], 1, 4000, &width)
        || !lex_parse_int(tokens[2], 1, 4000, &height)
        || !lex_frame(tokens[3], &frame)) { ops_fail("BAD_ARGS"); return 0; }
    if (reg_find(reg, tokens[0]) >= 0) { ops_fail("DUP_ID"); return 0; }
    if (reg->count >= MAX_ITEMS) { ops_fail("CAPACITY"); return 0; }
    Photo photo;
    memset(&photo, 0, sizeof(photo));
    strncpy(photo.id, tokens[0], sizeof(photo.id) - 1);
    photo.native_w = width;
    photo.native_h = height;
    photo.frame = frame;
    photo.scale_bp = 10000;
    reg_add(reg, &photo);
    printf("OK REGISTER id=%s native=%" PRId64 "x%" PRId64 " frame=%s\n",
           photo.id, width, height, frame_name(frame));
    return 1;
}

int ops_place(Registry *reg, char *tokens[], int ntok) {
    if (ntok != 5 || !lex_valid_id(tokens[0])) { ops_fail("BAD_ARGS"); return 0; }
    int index = reg_find(reg, tokens[0]);
    if (index < 0) { ops_fail("NOT_FOUND"); return 0; }
    if (reg->items[index].placed) { ops_fail("ALREADY_PLACED"); return 0; }
    int64_t x = 0, y = 0, scale = 0, layer = 0;
    if (!lex_parse_int(tokens[1], -12000, 12000, &x)
        || !lex_parse_int(tokens[2], -12000, 12000, &y)
        || !lex_parse_int(tokens[3], 1000, 20000, &scale)
        || !lex_parse_int(tokens[4], 0, 9, &layer)) { ops_fail("BAD_ARGS"); return 0; }
    Photo *photo = &reg->items[index];
    photo->x = x;
    photo->y = y;
    photo->scale_bp = scale;
    photo->layer = layer;
    photo->placed = true;
    Dims dims = dom_dims(photo);
    printf("OK PLACE id=%s outer=%" PRId64 "x%" PRId64 " area=%" PRId64 " layer=%" PRId64 "\n",
           photo->id, dims.width, dims.height, dom_visible_area(photo), layer);
    return 1;
}

typedef struct { char key[16]; int64_t number; Frame frame; bool is_frame; } Change;

int ops_update(Registry *reg, char *tokens[], int ntok) {
    if (ntok < 2 || ntok > 7 || !lex_valid_id(tokens[0])) { ops_fail("BAD_ARGS"); return 0; }
    Change changes[6];
    int count = 0;
    for (int i = 1; i < ntok; ++i) {
        char *key = NULL, *raw = NULL;
        if (!lex_field(tokens[i], &key, &raw) || !allowed_key(key)) { ops_fail("BAD_ARGS"); return 0; }
        for (int j = 0; j < count; ++j) {
            if (strcmp(changes[j].key, key) == 0) { ops_fail("BAD_ARGS"); return 0; }
        }
        Change change;
        memset(&change, 0, sizeof(change));
        strncpy(change.key, key, sizeof(change.key) - 1);
        if (strcmp(key, "frame") == 0) {
            if (!lex_frame(raw, &change.frame)) { ops_fail("BAD_ARGS"); return 0; }
            change.is_frame = true;
        } else if (strcmp(key, "scale") == 0) {
            if (!lex_parse_int(raw, 1000, 20000, &change.number)) { ops_fail("BAD_ARGS"); return 0; }
        } else if (strcmp(key, "layer") == 0) {
            if (!lex_parse_int(raw, 0, 9, &change.number)) { ops_fail("BAD_ARGS"); return 0; }
        } else if (strcmp(key, "rotation") == 0) {
            if (!lex_parse_int(raw, 0, 270, &change.number)) { ops_fail("BAD_ARGS"); return 0; }
            if (change.number != 0 && change.number != 90 && change.number != 180
                && change.number != 270) { ops_fail("BAD_ARGS"); return 0; }
        } else if (!lex_parse_int(raw, -12000, 12000, &change.number)) {
            ops_fail("BAD_ARGS"); return 0;
        }
        changes[count++] = change;
    }
    int index = reg_find(reg, tokens[0]);
    if (index < 0) { ops_fail("NOT_FOUND"); return 0; }
    if (!reg->items[index].placed) {
        for (int i = 0; i < count; ++i) {
            if (strcmp(changes[i].key, "frame") != 0) { ops_fail("NOT_PLACED"); return 0; }
        }
    }
    Photo staged = reg->items[index];
    for (int i = 0; i < count; ++i) {
        if (changes[i].is_frame) staged.frame = changes[i].frame;
        else if (strcmp(changes[i].key, "scale") == 0) staged.scale_bp = changes[i].number;
        else if (strcmp(changes[i].key, "layer") == 0) staged.layer = changes[i].number;
        else if (strcmp(changes[i].key, "rotation") == 0) staged.rotation = changes[i].number;
        else if (strcmp(changes[i].key, "x") == 0) staged.x = changes[i].number;
        else staged.y = changes[i].number;
    }
    reg->items[index] = staged;
    Photo *photo = &reg->items[index];
    Dims dims = dom_dims(photo);
    printf("OK UPDATE id=%s frame=%s scale=%" PRId64 " layer=%" PRId64 " x=%" PRId64
           " y=%" PRId64 " rot=%" PRId64 " outer=%" PRId64 "x%" PRId64 " area=%" PRId64 "\n",
           photo->id, frame_name(photo->frame), photo->scale_bp, photo->layer, photo->x,
           photo->y, photo->rotation, dims.width, dims.height, dom_visible_area(photo));
    return 1;
}

int ops_remove(Registry *reg, char *tokens[], int ntok) {
    if (ntok != 1 || !lex_valid_id(tokens[0])) { ops_fail("BAD_ARGS"); return 0; }
    if (!reg_remove(reg, tokens[0])) { ops_fail("NOT_FOUND"); return 0; }
    printf("OK REMOVE id=%s\n", tokens[0]);
    return 1;
}
