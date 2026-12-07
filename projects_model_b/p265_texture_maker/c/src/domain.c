#include "common.h"

int64_t dom_hash32(int x, int y, int64_t seed, int salt) {
    uint32_t n = (uint32_t)((uint64_t)(uint32_t)x * 374761393ULL
        + (uint64_t)(uint32_t)y * 668265263ULL
        + (uint64_t)(uint32_t)seed * 1442695041ULL
        + (uint64_t)(uint32_t)salt * 2246822519ULL);
    n = (uint32_t)((n ^ (n >> 13)) * 1274126177U);
    return (int64_t)(n ^ (n >> 16));
}

int dom_clamp8(int64_t value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return (int)value;
}

StatusCode dom_create(Texture *texture, const char *ident, int width, int height, int64_t seed) {
    texture->grid = (int *)malloc((size_t)width * (size_t)height * sizeof(int));
    if (texture->grid == NULL) return ST_INTERNAL;
    strcpy(texture->ident, ident);
    texture->width = width;
    texture->height = height;
    texture->seed = seed;
    texture->revision = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            texture->grid[y * width + x] = (int)(dom_hash32(x, y, seed, 3) % 256);
        }
    }
    return ST_OK;
}

int64_t dom_checksum(const Texture *texture) {
    int64_t total = 0;
    for (int y = 0; y < texture->height; y++) {
        for (int x = 0; x < texture->width; x++) {
            total += (int64_t)texture->grid[y * texture->width + x] * ((x + 1) * (y + 3) + 1);
        }
    }
    return total;
}

int64_t dom_edge_error(const Texture *texture) {
    int64_t total = 0;
    for (int y = 0; y < texture->height; y++) {
        int left = texture->grid[y * texture->width];
        int right = texture->grid[y * texture->width + texture->width - 1];
        total += abs(left - right);
    }
    for (int x = 0; x < texture->width; x++) {
        int top = texture->grid[x];
        int bottom = texture->grid[(texture->height - 1) * texture->width + x];
        total += abs(top - bottom);
    }
    return total;
}

void dom_free(Texture *texture) {
    free(texture->grid);
    texture->grid = NULL;
}
