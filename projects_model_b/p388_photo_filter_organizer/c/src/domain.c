#include "common.h"

/* Domain entities, style constants and invariant checks. */

const char *const STYLE_NAMES[STYLE_COUNT] = {"WARM", "COOL", "MONO", "VINTAGE",
                                              "NEON"};

int dom_style_index(const char *style) {
  /* Fixed enum position of a style, or STYLE_COUNT when unknown. */
  int i;
  for (i = 0; i < STYLE_COUNT; i++) {
    if (strcmp(style, STYLE_NAMES[i]) == 0) {
      return i;
    }
  }
  return STYLE_COUNT;
}

StatusCode dom_rating(const char *raw, int64_t *out, Err *err) {
  /* Rating decode with a domain specific error code. */
  int64_t value = 0;
  if (lex_int(raw, 0, 100, &value, err) != ST_OK) {
    *err = "BAD_RATING";
    return ST_BAD_ARG;
  }
  *out = value;
  return ST_OK;
}

StatusCode dom_uses(const char *raw, int64_t *out, Err *err) {
  /* Use counter decode with a domain specific error code. */
  int64_t value = 0;
  if (lex_int(raw, 0, 1000000, &value, err) != ST_OK) {
    *err = "BAD_USES";
    return ST_BAD_ARG;
  }
  *out = value;
  return ST_OK;
}

void dom_clone(const Filter *src, Filter *dst) {
  /* Deep copy so journal snapshots never alias live state. */
  int t;
  memcpy(dst, src, sizeof(Filter));
  for (t = 0; t < dst->tag_count; t++) {
    dst->tags[t][TAG_LEN - 1] = '\0';
  }
}

static bool dom_valid_id(const char *raw) {
  /* Identifier charset: alphanumerics plus underscore and hyphen. */
  size_t k;
  size_t length = strlen(raw);
  if (length == 0 || length >= ID_LEN) {
    return false;
  }
  for (k = 0; k < length; k++) {
    unsigned char ch = (unsigned char)raw[k];
    if (!isalnum(ch) && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

StatusCode dom_build(const Fields *fields, Filter *out, Err *err) {
  /* Decode and validate a REGISTER field map into a record. */
  const char *ident = fld_get(fields, "id", "");
  memset(out, 0, sizeof(Filter));
  if (!dom_valid_id(ident)) {
    *err = "BAD_SYNTAX";
    return ST_BAD_ARG;
  }
  snprintf(out->id, ID_LEN, "%s", ident);
  if (lex_text(fld_get(fields, "name", "-"), true, out->name, TEXT_LEN, err) != ST_OK) {
    return ST_BAD_ARG;
  }
  if (lex_text(fld_get(fields, "category", "-"), true, out->category, TEXT_LEN,
               err) != ST_OK) {
    return ST_BAD_ARG;
  }
  if (lex_style(fld_get(fields, "style", ""), out->style, STYLE_LEN, err) != ST_OK) {
    return ST_BAD_ARG;
  }
  if (dom_rating(fld_get(fields, "rating", ""), &out->rating, err) != ST_OK) {
    return ST_BAD_ARG;
  }
  if (lex_tags(fld_get(fields, "tags", "-"), out->tags, &out->tag_count, err) !=
      ST_OK) {
    return ST_BAD_ARG;
  }
  out->uses = 0;
  if (fld_has(fields, "uses")) {
    if (dom_uses(fld_get(fields, "uses", "0"), &out->uses, err) != ST_OK) {
      return ST_BAD_ARG;
    }
  }
  return ST_OK;
}
