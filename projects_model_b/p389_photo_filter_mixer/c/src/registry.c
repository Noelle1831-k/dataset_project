#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(Registry));
}

Filter *reg_find_filter(Registry *registry, const char *filter_id) {
    for (int i = 0; i < registry->filter_count; ++i) {
        if (strcmp(registry->filters[i].filter_id, filter_id) == 0) {
            return &registry->filters[i];
        }
    }
    return NULL;
}

Image *reg_find_image(Registry *registry, const char *image_id) {
    for (int i = 0; i < registry->image_count; ++i) {
        if (strcmp(registry->images[i].image_id, image_id) == 0) {
            return &registry->images[i];
        }
    }
    return NULL;
}

bool reg_put_filter(Registry *registry, const Filter *preset) {
    Filter *existing = reg_find_filter(registry, preset->filter_id);
    if (existing != NULL) {
        *existing = *preset;
        return true;
    }
    if (registry->filter_count >= FILTER_MAX) {
        return false;
    }
    registry->filters[registry->filter_count] = *preset;
    registry->filter_count += 1;
    return true;
}

bool reg_put_image(Registry *registry, const Image *image) {
    Image *existing = reg_find_image(registry, image->image_id);
    if (existing != NULL) {
        *existing = *image;
        return true;
    }
    if (registry->image_count >= IMAGE_MAX) {
        return false;
    }
    registry->images[registry->image_count] = *image;
    registry->image_count += 1;
    return true;
}

bool reg_drop_filter(Registry *registry, const char *filter_id) {
    for (int i = 0; i < registry->filter_count; ++i) {
        if (strcmp(registry->filters[i].filter_id, filter_id) == 0) {
            for (int j = i + 1; j < registry->filter_count; ++j) {
                registry->filters[j - 1] = registry->filters[j];
            }
            registry->filter_count -= 1;
            return true;
        }
    }
    return false;
}

bool reg_drop_image(Registry *registry, const char *image_id) {
    for (int i = 0; i < registry->image_count; ++i) {
        if (strcmp(registry->images[i].image_id, image_id) == 0) {
            for (int j = i + 1; j < registry->image_count; ++j) {
                registry->images[j - 1] = registry->images[j];
            }
            registry->image_count -= 1;
            return true;
        }
    }
    return false;
}

int reg_filter_count(const Registry *registry) {
    return registry->filter_count;
}

int reg_image_count(const Registry *registry) {
    return registry->image_count;
}

int64_t reg_usage(const Registry *registry, const char *filter_id) {
    int64_t total = 0;
    for (int i = 0; i < registry->image_count; ++i) {
        const Image *image = &registry->images[i];
        for (int j = 0; j < image->layer_count; ++j) {
            if (strcmp(image->layers[j].filter_id, filter_id) == 0) {
                total += 1;
            }
        }
    }
    return total;
}

int64_t reg_total_layers(const Registry *registry) {
    int64_t total = 0;
    for (int i = 0; i < registry->image_count; ++i) {
        total += registry->images[i].layer_count;
    }
    return total;
}
