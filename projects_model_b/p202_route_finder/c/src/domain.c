#include "common.h"

const char *ROAD_FIELDS[3] = {"distance", "traffic", "quality"};
const int ROAD_FIELD_COUNT = 3;

bool dom_bounds(const char *field, int64_t *low, int64_t *high) {
    if (strcmp(field, "distance") == 0) {
        *low = 1;
        *high = 100000;
    } else if (strcmp(field, "traffic") == 0 || strcmp(field, "quality") == 0) {
        *low = 0;
        *high = 100;
    } else {
        return false;
    }
    return true;
}

bool dom_route_mode(const char *mode) {
    return strcmp(mode, "distance") == 0 || strcmp(mode, "time") == 0
        || strcmp(mode, "quality") == 0;
}

bool dom_rank_mode(const char *mode) {
    return strcmp(mode, "quality") == 0 || strcmp(mode, "speed") == 0
        || strcmp(mode, "efficiency") == 0;
}

Road dom_make(const char *id, const char *src, const char *dst,
              int64_t distance, int64_t traffic, int64_t quality) {
    Road road;
    memset(&road, 0, sizeof(road));
    snprintf(road.id, sizeof(road.id), "%s", id);
    snprintf(road.src, sizeof(road.src), "%s", src);
    snprintf(road.dst, sizeof(road.dst), "%s", dst);
    road.distance = distance;
    road.traffic = traffic;
    road.quality = quality;
    return road;
}

bool dom_road_valid(const Road *road) {
    int i;
    if (!lex_valid_name(road->id) || !lex_valid_name(road->src)
            || !lex_valid_name(road->dst)) {
        return false;
    }
    for (i = 0; i < ROAD_FIELD_COUNT; ++i) {
        int64_t low;
        int64_t high;
        int64_t value = dom_get_value(road, ROAD_FIELDS[i]);
        dom_bounds(ROAD_FIELDS[i], &low, &high);
        if (value < low || value > high) {
            return false;
        }
    }
    return true;
}

bool dom_set_value(Road *road, const char *field, int64_t value) {
    if (strcmp(field, "distance") == 0) {
        road->distance = value;
    } else if (strcmp(field, "traffic") == 0) {
        road->traffic = value;
    } else if (strcmp(field, "quality") == 0) {
        road->quality = value;
    } else {
        return false;
    }
    return true;
}

int64_t dom_get_value(const Road *road, const char *field) {
    if (strcmp(field, "distance") == 0) {
        return road->distance;
    }
    if (strcmp(field, "traffic") == 0) {
        return road->traffic;
    }
    return road->quality;
}

void dom_render(const Road *road, char *buffer, size_t size) {
    snprintf(buffer, size, "%s %s %s %" PRId64 " %" PRId64 " %" PRId64,
             road->id, road->src, road->dst, road->distance,
             road->traffic, road->quality);
}
