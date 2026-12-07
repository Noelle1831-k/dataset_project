#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_free(Registry *registry) {
    free(registry->templates);
    free(registry->photos);
    memset(registry, 0, sizeof(*registry));
}

static bool grow_templates(Registry *registry) {
    size_t capacity = registry->template_cap == 0 ? 4 : registry->template_cap * 2;
    Template *next = NULL;
    if (capacity <= registry->template_cap) {
        return false;
    }
    next = (Template *)realloc(registry->templates, capacity * sizeof(Template));
    if (next == NULL) {
        return false;
    }
    registry->templates = next;
    registry->template_cap = capacity;
    return true;
}

static bool grow_photos(Registry *registry) {
    size_t capacity = registry->photo_cap == 0 ? 8 : registry->photo_cap * 2;
    Photo *next = NULL;
    if (capacity <= registry->photo_cap) {
        return false;
    }
    next = (Photo *)realloc(registry->photos, capacity * sizeof(Photo));
    if (next == NULL) {
        return false;
    }
    registry->photos = next;
    registry->photo_cap = capacity;
    return true;
}

bool reg_clone(const Registry *source, Registry *target) {
    reg_init(target);
    target->template_count = source->template_count;
    target->photo_count = source->photo_count;
    if (source->template_count > 0) {
        target->templates = (Template *)malloc(source->template_count * sizeof(Template));
        if (target->templates == NULL) {
            reg_free(target);
            return false;
        }
        memcpy(target->templates, source->templates,
               source->template_count * sizeof(Template));
        target->template_cap = source->template_count;
    }
    if (source->photo_count > 0) {
        target->photos = (Photo *)malloc(source->photo_count * sizeof(Photo));
        if (target->photos == NULL) {
            reg_free(target);
            return false;
        }
        memcpy(target->photos, source->photos, source->photo_count * sizeof(Photo));
        target->photo_cap = source->photo_count;
    }
    return true;
}

Template *reg_get_template(const Registry *registry, const char *id) {
    size_t index = 0;
    for (; index < registry->template_count; ++index) {
        if (strcmp(registry->templates[index].id, id) == 0) {
            return &registry->templates[index];
        }
    }
    return NULL;
}

Photo *reg_get_photo(const Registry *registry, const char *id) {
    size_t index = 0;
    for (; index < registry->photo_count; ++index) {
        if (strcmp(registry->photos[index].id, id) == 0) {
            return &registry->photos[index];
        }
    }
    return NULL;
}

bool reg_slot_used(const Registry *registry, const char *template_id, int64_t slot) {
    size_t index = 0;
    for (; index < registry->photo_count; ++index) {
        const Photo *photo = &registry->photos[index];
        if (strcmp(photo->template_id, template_id) == 0 && photo->slot == slot) {
            return true;
        }
    }
    return false;
}

StatusCode reg_add_template(Registry *registry, const Template *layout) {
    if (reg_get_template(registry, layout->id) != NULL) {
        return ST_EXISTS;
    }
    if (registry->template_count == registry->template_cap && !grow_templates(registry)) {
        return ST_RANGE;
    }
    registry->templates[registry->template_count] = *layout;
    registry->template_count += 1;
    return ST_OK;
}

StatusCode reg_add_photo(Registry *registry, const Photo *photo) {
    if (reg_get_photo(registry, photo->id) != NULL) {
        return ST_EXISTS;
    }
    if (reg_slot_used(registry, photo->template_id, photo->slot)) {
        return ST_FULL;
    }
    if (registry->photo_count == registry->photo_cap && !grow_photos(registry)) {
        return ST_RANGE;
    }
    registry->photos[registry->photo_count] = *photo;
    registry->photo_count += 1;
    return ST_OK;
}

StatusCode reg_replace_photo(Registry *registry, const Photo *photo) {
    Photo *target = reg_get_photo(registry, photo->id);
    if (target == NULL) {
        return ST_NOT_FOUND;
    }
    *target = *photo;
    return ST_OK;
}
