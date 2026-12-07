#include "app.h"

static bool is_space(char ch) {
  if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
    return true;
  }
  return false;
}

static bool is_alnum(char ch) {
  if (ch >= '0' && ch <= '9') {
    return true;
  }
  if (ch >= 'A' && ch <= 'Z') {
    return true;
  }
  return ch >= 'a' && ch <= 'z';
}

int tokenize(const char *line, char tokens[][MAX_TOKEN], int limit) {
  int length = (int)strlen(line);
  int pos = 0;
  int count = 0;
  while (pos < length) {
    while (pos < length && is_space(line[pos])) {
      pos += 1;
    }
    if (pos >= length) {
      break;
    }
    int start = pos;
    while (pos < length && !is_space(line[pos])) {
      pos += 1;
    }
    int span = pos - start;
    if (span > MAX_TOKEN - 1) {
      span = MAX_TOKEN - 1;
    }
    if (count < limit) {
      memcpy(tokens[count], line + start, (size_t)span);
      tokens[count][span] = '\0';
      count += 1;
    } else {
      return limit + 1;
    }
  }
  return count;
}

bool valid_name(const char *text) {
  if (text == NULL) {
    return false;
  }
  int length = (int)strlen(text);
  if (length == 0 || length > MAX_NAME) {
    return false;
  }
  if (!is_alnum(text[0])) {
    return false;
  }
  for (int i = 1; i < length; i += 1) {
    char ch = text[i];
    if (is_alnum(ch) || ch == '_' || ch == '-') {
      continue;
    }
    return false;
  }
  return true;
}

bool parse_int(const char *text, int low, int high, int *out) {
  if (text == NULL) {
    return false;
  }
  int length = (int)strlen(text);
  if (length == 0 || length > 9) {
    return false;
  }
  long long value = 0;
  for (int i = 0; i < length; i += 1) {
    if (text[i] < '0' || text[i] > '9') {
      return false;
    }
    value = value * 10 + (text[i] - '0');
  }
  if (length > 1 && text[0] == '0') {
    return false;
  }
  if (value < (long long)low || value > (long long)high) {
    return false;
  }
  *out = (int)value;
  return true;
}

bool parse_room_args(char tokens[][MAX_TOKEN], int count, Room *room, const char **err) {
  if (count != 5) {
    *err = ERR_ARG;
    return false;
  }
  if (!valid_name(tokens[1]) || !valid_name(tokens[2])) {
    *err = ERR_ID;
    return false;
  }
  int capacity = 0;
  if (!parse_int(tokens[3], 1, 100000, &capacity)) {
    *err = ERR_RANGE;
    return false;
  }
  int area = 0;
  if (!parse_int(tokens[4], 1, 1000000, &area)) {
    *err = ERR_RANGE;
    return false;
  }
  snprintf(room->id, sizeof(room->id), "%s", tokens[1]);
  snprintf(room->zone, sizeof(room->zone), "%s", tokens[2]);
  room->capacity = capacity;
  room->area = area;
  room->occupancy = 0;
  return true;
}

bool parse_occ_args(char tokens[][MAX_TOKEN], int count, char *id, int *occupants, const char **err) {
  if (count != 3) {
    *err = ERR_ARG;
    return false;
  }
  if (!valid_name(tokens[1])) {
    *err = ERR_ID;
    return false;
  }
  int value = 0;
  if (!parse_int(tokens[2], 0, 100000, &value)) {
    *err = ERR_RANGE;
    return false;
  }
  snprintf(id, MAX_NAME + 1, "%s", tokens[1]);
  *occupants = value;
  return true;
}

bool parse_id_args(char tokens[][MAX_TOKEN], int count, int expect, char *id, const char **err) {
  if (count != expect) {
    *err = ERR_ARG;
    return false;
  }
  if (!valid_name(tokens[1])) {
    *err = ERR_ID;
    return false;
  }
  snprintf(id, MAX_NAME + 1, "%s", tokens[1]);
  return true;
}
