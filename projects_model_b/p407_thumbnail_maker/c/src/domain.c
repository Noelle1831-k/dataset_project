#include "common.h"

Entity dom_build_entity(const char *ident, int width, int height,
                        const char *title, const char *style,
                        const char *filter_name) {
    Entity entity;
    memset(&entity, 0, sizeof(entity));
    snprintf(entity.ident, sizeof(entity.ident), "%s", ident);
    snprintf(entity.title, sizeof(entity.title), "%s", title);
    snprintf(entity.style, sizeof(entity.style), "%s", style);
    snprintf(entity.filter_name, sizeof(entity.filter_name), "%s", filter_name);
    snprintf(entity.state, sizeof(entity.state), "DRAFT");
    entity.width = width;
    entity.height = height;
    entity.revision = 1;
    return entity;
}

int64_t dom_score_for(int width, int height, const char *title,
                      const char *style, const char *filter_name) {
    int64_t area = (int64_t)width * (int64_t)height;
    int64_t resolution = area / 200;
    int64_t aspect = (int64_t)width * 10000 / (int64_t)height;
    int64_t deviation = llabs(aspect - 17778);
    int64_t aspect_points = 3000 - deviation / 2;
    int64_t title_points = (int64_t)strlen(title) * 50;
    int style_bonus = 200;
    int filter_bonus = 0;
    int64_t total;
    if (resolution > 6000) {
        resolution = 6000;
    }
    if (aspect_points < 0) {
        aspect_points = 0;
    }
    if (title_points > 1200) {
        title_points = 1200;
    }
    if (strcmp(style, "BOLD") == 0) {
        style_bonus = 500;
    } else if (strcmp(style, "VIVID") == 0) {
        style_bonus = 300;
    }
    if (strcmp(filter_name, "WARM") == 0) {
        filter_bonus = 150;
    } else if (strcmp(filter_name, "COOL") == 0) {
        filter_bonus = 200;
    } else if (strcmp(filter_name, "MONO") == 0) {
        filter_bonus = 100;
    }
    total = resolution + aspect_points + title_points + style_bonus + filter_bonus;
    return total > 10000 ? 10000 : total;
}

int64_t dom_checksum_for(const Entity *entity) {
    char text[128];
    size_t i;
    int64_t value = 17;
    snprintf(text, sizeof(text), "%s|%d|%d|%s|%s|%s", entity->ident,
             entity->width, entity->height, entity->title,
             entity->style, entity->filter_name);
    for (i = 0; text[i] != '\0'; i++) {
        value = (value * 131 + (unsigned char)text[i]) % HASH_MOD;
    }
    return (value * 131 + 23) % HASH_MOD;
}

void dom_apply_render(Entity *entity) {
    entity->score = (int)dom_score_for(entity->width, entity->height,
        entity->title, entity->style, entity->filter_name);
    entity->checksum = dom_checksum_for(entity);
    snprintf(entity->state, sizeof(entity->state), "READY");
    entity->renders += 1;
}
