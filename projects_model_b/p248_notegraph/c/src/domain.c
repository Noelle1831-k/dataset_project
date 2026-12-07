#include "common.h"

static const char *const NG_COLORS[] = {
  "blue", "green", "red", "amber", "violet", "gray"
};
static const int NG_COLOR_COUNT = 6;

bool dom_is_identifier(const char *value) {
  size_t length = value == NULL ? 0 : strlen(value);
  if (length < 1 || length > NG_ID_MAX) {
    return false;
  }
  for (size_t index = 0; index < length; index++) {
    char ch = value[index];
    if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
      return false;
    }
  }
  return true;
}

bool dom_is_label(const char *value) {
  size_t length = value == NULL ? 0 : strlen(value);
  if (length < 1 || length > NG_LABEL_MAX) {
    return false;
  }
  for (size_t index = 0; index < length; index++) {
    char ch = value[index];
    bool safe = isalnum((unsigned char)ch) || ch == '_' || ch == '.' ||
                ch == ':' || ch == '-';
    if (!safe) {
      return false;
    }
  }
  return true;
}

bool dom_is_color(const char *value) {
  if (value == NULL) {
    return false;
  }
  for (int index = 0; index < NG_COLOR_COUNT; index++) {
    if (strcmp(value, NG_COLORS[index]) == 0) {
      return true;
    }
  }
  return false;
}

StatusCode dom_make_node(const char *id, const char *label, const char *color,
                         int weight, Node *out) {
  if (!dom_is_identifier(id) || !dom_is_label(label) || !dom_is_color(color)) {
    return ST_BAD_ARG;
  }
  if (weight < 0 || weight > 100) {
    return ST_BAD_ARG;
  }
  memset(out, 0, sizeof(*out));
  strcpy(out->id, id);
  strcpy(out->label, label);
  strcpy(out->color, color);
  out->weight = weight;
  return ST_OK;
}

StatusCode dom_make_edge(const char *src, const char *dst, const char *label,
                         int weight, Edge *out) {
  if (!dom_is_identifier(src) || !dom_is_identifier(dst) || strcmp(src, dst) == 0) {
    return ST_BAD_ARG;
  }
  if (!dom_is_label(label) || weight < 0 || weight > 100) {
    return ST_BAD_ARG;
  }
  memset(out, 0, sizeof(*out));
  strcpy(out->src, src);
  strcpy(out->dst, dst);
  strcpy(out->label, label);
  out->weight = weight;
  return ST_OK;
}

StatusCode dom_apply_update(Node *node, const char *label, bool has_label,
                            const char *color, bool has_color,
                            int weight, bool has_weight) {
  if (has_label && !dom_is_label(label)) {
    return ST_BAD_ARG;
  }
  if (has_color && !dom_is_color(color)) {
    return ST_BAD_ARG;
  }
  if (has_weight && (weight < 0 || weight > 100)) {
    return ST_BAD_ARG;
  }
  if (has_label) {
    strcpy(node->label, label);
  }
  if (has_color) {
    strcpy(node->color, color);
  }
  if (has_weight) {
    node->weight = weight;
  }
  return ST_OK;
}
