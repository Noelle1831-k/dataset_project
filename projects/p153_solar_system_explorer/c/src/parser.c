#include "app.h"

const char *KIND_NAMES[KIND_COUNT] = {"PLANET", "MOON", "DWARF", "COMET", "ASTEROID"};
const char *METRIC_NAMES[METRIC_COUNT] = {"radius", "distance", "orbit", "year"};

void reply_init(Reply *reply) {
  reply->lines = NULL;
  reply->count = 0;
  reply->cap = 0;
}

void reply_add(Reply *reply, const char *line) {
  if (reply->count == reply->cap) {
    int next = reply->cap == 0 ? 8 : reply->cap * 2;
    char **grown = (char **)realloc(reply->lines, sizeof(char *) * (size_t)next);
    if (grown == NULL) {
      return;
    }
    reply->lines = grown;
    reply->cap = next;
  }
  size_t len = strlen(line);
  char *copy = (char *)malloc(len + 1);
  if (copy == NULL) {
    return;
  }
  memcpy(copy, line, len + 1);
  reply->lines[reply->count] = copy;
  reply->count += 1;
}

void reply_free(Reply *reply) {
  for (int i = 0; i < reply->count; i += 1) {
    free(reply->lines[i]);
  }
  free(reply->lines);
  reply->lines = NULL;
  reply->count = 0;
  reply->cap = 0;
}

int tokenize(char *line, char tokens[][64], int max_tokens) {
  int count = 0;
  char *cursor = line;
  while (*cursor != '\0') {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
      cursor += 1;
    }
    if (*cursor == '\0') {
      break;
    }
    char *start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
      cursor += 1;
    }
    if (count < max_tokens) {
      size_t len = (size_t)(cursor - start);
      if (len > 63) {
        len = 63;
      }
      memcpy(tokens[count], start, len);
      tokens[count][len] = '\0';
    }
    count += 1;
  }
  return count;
}

int is_int_token(const char *tok) {
  if (tok == NULL || tok[0] == '\0') {
    return 0;
  }
  size_t index = (tok[0] == '+' || tok[0] == '-') ? 1 : 0;
  if (tok[index] == '\0') {
    return 0;
  }
  while (tok[index] != '\0') {
    if (tok[index] < '0' || tok[index] > '9') {
      return 0;
    }
    index += 1;
  }
  return 1;
}

int parse_int_strict(const char *tok, ll *out) {
  if (!is_int_token(tok)) {
    return 0;
  }
  int negative = tok[0] == '-';
  size_t index = (tok[0] == '+' || tok[0] == '-') ? 1 : 0;
  ll value = 0;
  while (tok[index] != '\0') {
    int digit = tok[index] - '0';
    if (value > (INT_LIMIT - digit) / 10) {
      return 0;
    }
    value = value * 10 + digit;
    index += 1;
  }
  *out = negative ? -value : value;
  return 1;
}

int valid_id(const char *value) {
  size_t len = strlen(value);
  if (len == 0 || len > 24) {
    return 0;
  }
  for (size_t i = 0; i < len; i += 1) {
    char ch = value[i];
    int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    int digit = ch >= '0' && ch <= '9';
    if (!letter && !digit && ch != '_' && ch != '-') {
      return 0;
    }
  }
  return 1;
}

int valid_name(const char *value) {
  size_t len = strlen(value);
  if (len == 0 || len > 32) {
    return 0;
  }
  for (size_t i = 0; i < len; i += 1) {
    unsigned char code = (unsigned char)value[i];
    if (code < 33 || code > 126) {
      return 0;
    }
  }
  return 1;
}

int valid_kind(const char *value) {
  for (int i = 0; i < KIND_COUNT; i += 1) {
    if (strcmp(value, KIND_NAMES[i]) == 0) {
      return 1;
    }
  }
  return 0;
}

int valid_metric(const char *value) {
  for (int i = 0; i < METRIC_COUNT; i += 1) {
    if (strcmp(value, METRIC_NAMES[i]) == 0) {
      return 1;
    }
  }
  return 0;
}

int valid_field(const char *value) {
  return strcmp(value, "name") == 0 || strcmp(value, "kind") == 0 ||
         strcmp(value, "parent") == 0 || strcmp(value, "orbit_days") == 0 ||
         strcmp(value, "radius_km") == 0 || strcmp(value, "distance_km") == 0 ||
         strcmp(value, "discovered") == 0;
}

ll metric_value(const Body *body, const char *metric) {
  if (strcmp(metric, "radius") == 0) {
    return body->radius;
  }
  if (strcmp(metric, "distance") == 0) {
    return body->distance;
  }
  if (strcmp(metric, "orbit") == 0) {
    return body->orbit;
  }
  return body->discovered;
}
