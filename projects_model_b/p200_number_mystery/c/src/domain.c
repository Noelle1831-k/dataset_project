#include "common.h"

const char *st_code(StatusCode status)
{
  switch (status) {
    case ST_BAD_ARG:
      return "ARG";
    case ST_NOT_FOUND:
      return "NOT_FOUND";
    case ST_EMPTY:
      return "EMPTY";
    case ST_SYNTAX:
      return "SYNTAX";
    case ST_BOUNDS:
      return "BOUNDS";
    case ST_STATE:
      return "STATE";
    case ST_FULL:
      return "FULL";
    case ST_OK:
      return "OK";
  }
  return "ARG";
}

int64_t dom_target(int64_t level)
{
  return 300 + 100 * level;
}

int dom_mode(const char *text, char out[8])
{
  size_t length = strlen(text);
  if (length >= 8) {
    return 0;
  }
  char lower[8];
  memcpy(lower, text, length + 1);
  for (size_t i = 0; i < length; i++) {
    lower[i] = (char)tolower((unsigned char)lower[i]);
  }
  if (strcmp(lower, "asc") != 0 && strcmp(lower, "desc") != 0) {
    return 0;
  }
  memcpy(out, lower, length + 1);
  return 1;
}

int64_t dom_apply_rule(int64_t value, int64_t level, const char *mode)
{
  int64_t sign = strcmp(mode, "asc") == 0 ? 1 : -1;
  return value + sign * level;
}

int64_t dom_floor_div(int64_t numerator, int64_t denominator)
{
  if (denominator <= 0) {
    return 0;
  }
  if (numerator >= 0) {
    return numerator / denominator;
  }
  return -((-numerator + denominator - 1) / denominator);
}
