#include "common.h"

int64_t dom_area(const Shape *shape)
{
    return shape->width * shape->height;
}

bool dom_valid_id(int64_t value)
{
    return value >= 1 && value <= INT64_C(1000000000);
}

bool dom_valid_kind(const char *kind)
{
    return strcmp(kind, "rect") == 0 || strcmp(kind, "ellipse") == 0 ||
           strcmp(kind, "path") == 0;
}

bool dom_valid_field(const char *field)
{
    return strcmp(field, "w") == 0 || strcmp(field, "h") == 0 ||
           strcmp(field, "fill") == 0;
}

bool dom_valid_value(const char *field, int64_t value)
{
    if (strcmp(field, "w") == 0 || strcmp(field, "h") == 0) {
        return value >= 1 && value <= 4096;
    }
    return value >= 0 && value <= 10000;
}

StatusCode dom_build_shape(int64_t id, const char *kind, int64_t width,
                           int64_t height, int64_t fill, Shape *out)
{
    if (!dom_valid_id(id) || !dom_valid_kind(kind)) { return ST_BAD_ARG; }
    if (!dom_valid_value("w", width) || !dom_valid_value("h", height)) {
        return ST_BAD_ARG;
    }
    if (!dom_valid_value("fill", fill)) { return ST_BAD_ARG; }
    out->id = id;
    snprintf(out->kind, sizeof(out->kind), "%s", kind);
    out->width = width;
    out->height = height;
    out->fill = fill;
    return ST_OK;
}

void dom_shape_line(const Shape *shape, char *out, size_t capacity)
{
    snprintf(out, capacity,
             "SHAPE id=%" PRId64 " kind=%s w=%" PRId64 " h=%" PRId64
             " fill=%" PRId64 " area=%" PRId64,
             shape->id, shape->kind, shape->width, shape->height,
             shape->fill, dom_area(shape));
}
