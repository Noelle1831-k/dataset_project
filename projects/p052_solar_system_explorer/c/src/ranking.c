#include "app.h"

int ranked_ships(Store *st, Ship **ships) {
  int n = st->count;
  for (int i = 0; i < n; i += 1) {
    ships[i] = &st->ships[i];
  }
  for (int i = 1; i < n; i += 1) {
    Ship *key = ships[i];
    int key_score = ship_score(key);
    int j = i - 1;
    while (j >= 0) {
      int prior_score = ship_score(ships[j]);
      bool move_back = prior_score < key_score ||
          (prior_score == key_score && strcmp(ships[j]->id, key->id) > 0);
      if (!move_back) {
        break;
      }
      ships[j + 1] = ships[j];
      j -= 1;
    }
    ships[j + 1] = key;
  }
  return n;
}

int op_rank(Store *st, char (*args)[TOKEN_MAX], int argc, char *out, size_t cap) {
  if (argc != 1) {
    return snprintf(out, cap, "ERR SYNTAX");
  }
  int limit = 0;
  if (!parse_range(args[0], 1, 20, &limit)) {
    return snprintf(out, cap, "ERR ARG");
  }
  Ship *ships[MAX_SHIPS];
  int total = ranked_ships(st, ships);
  int shown = limit;
  if (shown > total) {
    shown = total;
  }
  size_t used = 0;
  for (int i = 0; i < shown; i += 1) {
    int written = snprintf(out + used, cap - used, "RANK %d %s %d\n",
        i + 1, ships[i]->id, ship_score(ships[i]));
    if (written > 0) {
      used += (size_t)written;
    }
  }
  used += (size_t)snprintf(out + used, cap - used, "RANKED %d total=%d",
      shown, total);
  return (int)used;
}
