#include "common.h"

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_define(OperationEngine *engine, const TokenLine *line) {
    if (line->count != 7) {
        printf("ERR ARG\n");
        return;
    }
    const char *filter_id = line->tokens[1];
    if (!lex_valid_id(filter_id)) {
        printf("ERR ARG\n");
        return;
    }
    const char *category = line->tokens[2];
    if (!lex_valid_category(category)) {
        printf("ERR CATEGORY\n");
        return;
    }
    int64_t strength = 0;
    if (!lex_decode_range(line->tokens[3], 0, 10000, &strength)) {
        printf("ERR RANGE\n");
        return;
    }
    int64_t r_shift = 0;
    int64_t g_shift = 0;
    int64_t b_shift = 0;
    if (!lex_decode_range(line->tokens[4], -255, 255, &r_shift)
        || !lex_decode_range(line->tokens[5], -255, 255, &g_shift)
        || !lex_decode_range(line->tokens[6], -255, 255, &b_shift)) {
        printf("ERR RANGE\n");
        return;
    }
    bool updated = reg_find_filter(&engine->registry, filter_id) != NULL;
    if (!updated && engine->registry.filter_count >= FILTER_MAX) {
        printf("ERR FULL\n");
        return;
    }
    if (!jrn_record_filter(&engine->journal, &engine->registry, filter_id)) {
        printf("ERR HISTORY\n");
        return;
    }
    Filter preset;
    memset(&preset, 0, sizeof(preset));
    lex_copy_token(preset.filter_id, filter_id);
    strcpy(preset.category, category);
    preset.strength_bp = strength;
    preset.r_shift = r_shift;
    preset.g_shift = g_shift;
    preset.b_shift = b_shift;
    reg_put_filter(&engine->registry, &preset);
    printf("OK DEFINE %s category=%s strength=%" PRId64
           " delta=%" PRId64 ",%" PRId64 ",%" PRId64 " updated=%d\n",
           filter_id, category, strength, r_shift, g_shift, b_shift, updated ? 1 : 0);
}

void ops_load(OperationEngine *engine, const TokenLine *line) {
    if (line->count != 7) {
        printf("ERR ARG\n");
        return;
    }
    const char *image_id = line->tokens[1];
    if (!lex_valid_id(image_id)) {
        printf("ERR ARG\n");
        return;
    }
    int64_t width = 0;
    int64_t height = 0;
    int64_t red = 0;
    int64_t green = 0;
    int64_t blue = 0;
    if (!lex_decode_range(line->tokens[2], 1, 4096, &width)
        || !lex_decode_range(line->tokens[3], 1, 4096, &height)
        || !lex_decode_range(line->tokens[4], 0, 255, &red)
        || !lex_decode_range(line->tokens[5], 0, 255, &green)
        || !lex_decode_range(line->tokens[6], 0, 255, &blue)) {
        printf("ERR RANGE\n");
        return;
    }
    if (reg_find_image(&engine->registry, image_id) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (engine->registry.image_count >= IMAGE_MAX) {
        printf("ERR FULL\n");
        return;
    }
    if (!jrn_record_image(&engine->journal, &engine->registry, image_id)) {
        printf("ERR HISTORY\n");
        return;
    }
    Image image;
    memset(&image, 0, sizeof(image));
    lex_copy_token(image.image_id, image_id);
    image.width = width;
    image.height = height;
    image.r = red;
    image.g = green;
    image.b = blue;
    reg_put_image(&engine->registry, &image);
    printf("OK LOAD %s size=%" PRId64 "x%" PRId64 " base=%" PRId64
           ",%" PRId64 ",%" PRId64 "\n",
           image_id, width, height, red, green, blue);
}

void ops_apply(OperationEngine *engine, const TokenLine *line) {
    if (line->count != 4) {
        printf("ERR ARG\n");
        return;
    }
    const char *image_id = line->tokens[1];
    const char *filter_id = line->tokens[2];
    if (!lex_valid_id(image_id) || !lex_valid_id(filter_id)) {
        printf("ERR ARG\n");
        return;
    }
    Image *image = reg_find_image(&engine->registry, image_id);
    if (image == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    if (reg_find_filter(&engine->registry, filter_id) == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    int64_t mix = 0;
    if (!lex_decode_range(line->tokens[3], 1, 10000, &mix)) {
        printf("ERR RANGE\n");
        return;
    }
    if (image->layer_count >= LAYER_MAX) {
        printf("ERR FULL\n");
        return;
    }
    if (!jrn_record_image(&engine->journal, &engine->registry, image_id)) {
        printf("ERR HISTORY\n");
        return;
    }
    Layer *layer = &image->layers[image->layer_count];
    lex_copy_token(layer->filter_id, filter_id);
    layer->mix_bp = mix;
    image->layer_count += 1;
    image->revision += 1;
    printf("OK APPLY %s slot=%d filter=%s mix=%" PRId64 "\n",
           image_id, image->layer_count, filter_id, mix);
}

void ops_adjust(OperationEngine *engine, const TokenLine *line) {
    if (line->count != 4) {
        printf("ERR ARG\n");
        return;
    }
    const char *image_id = line->tokens[1];
    if (!lex_valid_id(image_id)) {
        printf("ERR ARG\n");
        return;
    }
    Image *image = reg_find_image(&engine->registry, image_id);
    if (image == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    int64_t slot = 0;
    if (!lex_decode_range(line->tokens[2], 1, LAYER_MAX, &slot)
        || slot > image->layer_count) {
        printf("ERR SLOT\n");
        return;
    }
    int64_t mix = 0;
    if (!lex_decode_range(line->tokens[3], 0, 10000, &mix)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!jrn_record_image(&engine->journal, &engine->registry, image_id)) {
        printf("ERR HISTORY\n");
        return;
    }
    int index = (int)slot - 1;
    if (mix == 0) {
        for (int i = index; i + 1 < image->layer_count; ++i) {
            image->layers[i] = image->layers[i + 1];
        }
        image->layer_count -= 1;
        image->revision += 1;
        printf("OK ADJUST %s slot=%" PRId64 " removed=1\n", image_id, slot);
        return;
    }
    image->layers[index].mix_bp = mix;
    image->revision += 1;
    printf("OK ADJUST %s slot=%" PRId64 " mix=%" PRId64 "\n", image_id, slot, mix);
}

void ops_inspect(OperationEngine *engine, const TokenLine *line) {
    if (line->count != 2) {
        printf("ERR ARG\n");
        return;
    }
    const char *image_id = line->tokens[1];
    if (!lex_valid_id(image_id)) {
        printf("ERR ARG\n");
        return;
    }
    Image *image = reg_find_image(&engine->registry, image_id);
    if (image == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    int64_t color[3];
    dom_compose_color(image, engine->registry.filters,
                      engine->registry.filter_count, color);
    printf("IMAGE %s size=%" PRId64 "x%" PRId64 " base=%" PRId64
           ",%" PRId64 ",%" PRId64 " layers=%d revision=%d\n",
           image_id, image->width, image->height, image->r, image->g,
           image->b, image->layer_count, image->revision);
    printf("RESULT rgb=%" PRId64 ",%" PRId64 ",%" PRId64 " luma=%" PRId64 "\n",
           color[0], color[1], color[2], dom_luma(color[0], color[1], color[2]));
    int64_t mixes[LAYER_MAX];
    for (int i = 0; i < image->layer_count; ++i) {
        mixes[i] = image->layers[i].mix_bp;
    }
    met_print_mix(mixes, image->layer_count);
    for (int i = 0; i < image->layer_count; ++i) {
        const Layer *layer = &image->layers[i];
        const Filter *preset = reg_find_filter(&engine->registry, layer->filter_id);
        if (preset == NULL) {
            continue;
        }
        int64_t effect[3];
        dom_layer_effect(preset, layer->mix_bp, effect);
        printf("LAYER slot=%d filter=%s mix=%" PRId64 " effect=%" PRId64
               ",%" PRId64 ",%" PRId64 "\n",
               i + 1, layer->filter_id, layer->mix_bp,
               effect[0], effect[1], effect[2]);
    }
}

void ops_search(OperationEngine *engine, const TokenLine *line) {
    if (line->count != 3) {
        printf("ERR ARG\n");
        return;
    }
    const char *category = line->tokens[1];
    if (strcmp(category, "ALL") != 0 && !lex_valid_category(category)) {
        printf("ERR CATEGORY\n");
        return;
    }
    int64_t minimum = 0;
    if (!lex_decode_range(line->tokens[2], 0, 10000, &minimum)) {
        printf("ERR RANGE\n");
        return;
    }
    srch_run(&engine->registry, category, minimum);
}

void ops_rollback(OperationEngine *engine, const TokenLine *line) {
    if (line->count != 2) {
        printf("ERR ARG\n");
        return;
    }
    int64_t steps = 0;
    if (!lex_decode_range(line->tokens[1], 1, 1000000, &steps)) {
        printf("ERR RANGE\n");
        return;
    }
    int undone = jrn_rollback(&engine->journal, &engine->registry, steps);
    printf("ROLLBACK undone=%d remaining=%d\n", undone, jrn_size(&engine->journal));
}
