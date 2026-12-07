#include "common.h"

static const char *TERRAIN_NAMES[] = {"plain", "forest", "hill", "mountain"};
static const char *OWNER_NAMES[] = {"neutral", "empire", "enemy"};

int64_t dom_terrain_bp(const char *terrain) {
  if (strcmp(terrain, "forest") == 0) return 150;
  if (strcmp(terrain, "hill") == 0) return 200;
  if (strcmp(terrain, "mountain") == 0) return 300;
  return 100;
}

int64_t dom_power(const Territory *territory) {
  int64_t base = territory->defense * dom_terrain_bp(territory->terrain) / 100;
  return territory->owner == 2 ? base + 50 : base;
}

const char *dom_owner_name(int owner) {
  if (owner < 0 || owner > 2) return OWNER_NAMES[0];
  return OWNER_NAMES[owner];
}

int dom_make_world(Territory *world, int regions) {
  for (int tid = 1; tid <= regions; ++tid) {
    Territory *territory = &world[tid - 1];
    territory->tid = tid;
    snprintf(territory->terrain, sizeof(territory->terrain), "%s",
             TERRAIN_NAMES[(tid - 1) % 4]);
    territory->value = 40 + ((tid * 37) % 160);
    territory->defense = 20 + ((tid * 53) % 130);
    territory->owner = tid == 1 ? 1 : (tid % 11 == 0 ? 2 : 0);
  }
  return regions;
}

void dom_clone(Territory *target, const Territory *source) {
  *target = *source;
}

void dom_token(const Territory *territory, char *out, size_t capacity) {
  snprintf(out, capacity,
           "REGION id=%d terrain=%s value=%" PRId64 " defense=%" PRId64
           " owner=%s power=%" PRId64,
           territory->tid, territory->terrain, territory->value, territory->defense,
           dom_owner_name(territory->owner), dom_power(territory));
}

void lb_add(LineBuffer *buffer, const char *text) {
  if (buffer->count >= MAX_LINES) return;
  snprintf(buffer->lines[buffer->count], LINE_LEN, "%s", text);
  buffer->count += 1;
}
