#include "common.h"

const char *const CAT_LIST[6] = {"politics", "business", "tech", "sports", "science", "culture"};
const int CAT_COUNT = 6;
const char *const SENT_OP_LIST[6] = {"lt", "le", "eq", "ne", "ge", "gt"};
const char *const ORDER_LIST[4] = {"heat", "reads", "sent", "id"};

const char *dom_status_code(StatusCode code) {
  switch (code) {
    case ST_OK:
      return "OK";
    case ST_BAD_ARG:
      return "BAD_ARG";
    case ST_NOT_FOUND:
      return "NOT_FOUND";
    case ST_EMPTY:
      return "EMPTY_JOURNAL";
    case ST_DUP_ID:
      return "DUP_ID";
    case ST_SYNTAX:
      return "SYNTAX";
    default:
      return "UNKNOWN_CMD";
  }
}

int64_t dom_heat(const Article *a) {
  int64_t engagement = a->reads + 3 * a->shares;
  int64_t bias = 10000 + 50 * a->sent;
  return engagement * bias / 10000;
}

void dom_row(const Article *a, char *buf, size_t cap) {
  snprintf(buf, cap, "%s %s %" PRId64 " %" PRId64 " %" PRId64 " %" PRId64, a->hid, a->cat,
           a->sent, a->reads, a->shares, dom_heat(a));
}

bool dom_valid_id(const char *hid) {
  size_t len = strlen(hid);
  if (len < 2 || len > 24) return false;
  for (size_t i = 0; i < len; i += 1) {
    unsigned char ch = (unsigned char)hid[i];
    bool alnum = (ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
    if (i == 0 && !alnum) return false;
    if (!alnum && ch != '-' && ch != '_') return false;
  }
  return true;
}

bool dom_valid_bounds(int64_t sent, int64_t reads, int64_t shares) {
  if (sent < -100 || sent > 100) return false;
  if (reads < 0 || reads > 1000000) return false;
  if (shares < 0 || shares > 1000000) return false;
  return true;
}

bool dom_is_category(const char *cat) {
  for (int i = 0; i < CAT_COUNT; i += 1) {
    if (strcmp(CAT_LIST[i], cat) == 0) return true;
  }
  return false;
}

bool dom_order_known(const char *order) {
  for (int i = 0; i < 4; i += 1) {
    if (strcmp(ORDER_LIST[i], order) == 0) return true;
  }
  return false;
}

StatusCode dom_build(const char *hid, const char *cat, int64_t sent, int64_t reads,
                     int64_t shares, Article *out) {
  if (!dom_valid_id(hid)) return ST_BAD_ARG;
  if (!dom_is_category(cat)) return ST_BAD_ARG;
  if (!dom_valid_bounds(sent, reads, shares)) return ST_BAD_ARG;
  snprintf(out->hid, MAX_ID, "%s", hid);
  snprintf(out->cat, MAX_CAT, "%s", cat);
  out->sent = sent;
  out->reads = reads;
  out->shares = shares;
  return ST_OK;
}
