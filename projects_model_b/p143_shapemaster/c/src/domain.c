#include "common.h"

const char *const KIND_NAMES[KIND_COUNT] = {"RECT", "CIRCLE", "TRI", "POLY"};
const char *const TINT_NAMES[TINT_COUNT] = {"RED", "BLUE", "GREEN", "GOLD", "GRAY"};
const char *const SORT_NAMES[SORT_COUNT] = {"id", "area", "layer"};

static const char *const DEFINE_KEYS[] = {
    "id", "kind", "x", "y", "w", "h", "layer", "tint"};
static const char *const UPDATE_KEYS[] = {
    "id", "kind", "x", "y", "w", "h", "layer", "tint"};

static StatusCode check_geometry(const Shape *shape) {
  if (shape->x < -10000 || shape->x > 10000 || shape->y < -10000 || shape->y > 10000) {
    return lex_fail(ST_BAD_ARG, "RANGE");
  }
  if (shape->w < 1 || shape->w > 10000 || shape->h < 1 || shape->h > 10000) {
    return lex_fail(ST_BAD_ARG, "RANGE");
  }
  if (shape->layer < 0 || shape->layer > 9) return lex_fail(ST_BAD_ARG, "RANGE");
  return ST_OK;
}

i64 dom_area(const Shape *shape) {
  i64 cell = shape->w * shape->h;
  if (strcmp(shape->kind, "TRI") == 0) return cell / 2;
  if (strcmp(shape->kind, "CIRCLE") == 0) return (3 * cell) / 4;
  if (strcmp(shape->kind, "POLY") == 0) return (4 * cell) / 5;
  return cell;
}

StatusCode dom_build(const ArgMap *args, Shape *out) {
  StatusCode status;
  i64 value;
  int present;
  memset(out, 0, sizeof(*out));
  status = lex_ensure_keys(args, DEFINE_KEYS, 8);
  if (status != ST_OK) return status;
  status = lex_id(args, out->id, sizeof(out->id));
  if (status != ST_OK) return status;
  status = lex_enum_req(args, "kind", KIND_NAMES, KIND_COUNT, out->kind, sizeof(out->kind));
  if (status != ST_OK) return status;
  status = lex_int_opt(args, "x", -10000, 10000, &value, &present);
  if (status != ST_OK) return status;
  out->x = present ? value : 0;
  status = lex_int_opt(args, "y", -10000, 10000, &value, &present);
  if (status != ST_OK) return status;
  out->y = present ? value : 0;
  status = lex_int_req(args, "w", 1, 10000, &out->w);
  if (status != ST_OK) return status;
  status = lex_int_req(args, "h", 1, 10000, &out->h);
  if (status != ST_OK) return status;
  status = lex_int_opt(args, "layer", 0, 9, &value, &present);
  if (status != ST_OK) return status;
  out->layer = present ? (int)value : 0;
  status = lex_enum_opt(args, "tint", TINT_NAMES, TINT_COUNT,
                        out->tint, sizeof(out->tint), &present);
  if (status != ST_OK) return status;
  if (!present) snprintf(out->tint, sizeof(out->tint), "%s", "GRAY");
  return check_geometry(out);
}

StatusCode dom_merge(const Shape *current, const ArgMap *args, Shape *out) {
  StatusCode status;
  i64 value;
  int present;
  char ident[13];
  status = lex_ensure_keys(args, UPDATE_KEYS, 8);
  if (status != ST_OK) return status;
  if (args->count == 0) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  status = lex_id(args, ident, sizeof(ident));
  if (status != ST_OK) return status;
  if (strcmp(ident, current->id) != 0) return lex_fail(ST_BAD_ARG, "BAD_ARG");
  *out = *current;
  status = lex_enum_opt(args, "kind", KIND_NAMES, KIND_COUNT,
                        out->kind, sizeof(out->kind), &present);
  if (status != ST_OK) return status;
  status = lex_int_opt(args, "x", -10000, 10000, &value, &present);
  if (status != ST_OK) return status;
  if (present) out->x = value;
  status = lex_int_opt(args, "y", -10000, 10000, &value, &present);
  if (status != ST_OK) return status;
  if (present) out->y = value;
  status = lex_int_opt(args, "w", 1, 10000, &value, &present);
  if (status != ST_OK) return status;
  if (present) out->w = value;
  status = lex_int_opt(args, "h", 1, 10000, &value, &present);
  if (status != ST_OK) return status;
  if (present) out->h = value;
  status = lex_int_opt(args, "layer", 0, 9, &value, &present);
  if (status != ST_OK) return status;
  if (present) out->layer = (int)value;
  status = lex_enum_opt(args, "tint", TINT_NAMES, TINT_COUNT,
                        out->tint, sizeof(out->tint), &present);
  if (status != ST_OK) return status;
  return check_geometry(out);
}
