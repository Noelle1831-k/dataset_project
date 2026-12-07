#include "app.h"

int history_depth(const Store *store) {
  return store->hist_count;
}

void cmd_undo(char tokens[][MAX_TOKEN], int count, Store *store) {
  (void)tokens;
  if (count != 0) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (store->hist_count == 0) {
    printf("ERR EMPTY\n");
    return;
  }
  Entry entry = store->history[store->hist_count - 1];
  store->hist_count -= 1;
  store->alerts = entry.alerts;
  store->threshold = entry.threshold;
  if (strcmp(entry.action, "ADD") == 0) {
    remove_item(store, entry.item_id);
  } else if (strcmp(entry.action, "SET") == 0) {
    /* Threshold restored above; nothing else to replay. */
  } else if (entry.has_item != 0) {
    put_item(store, &entry.item);
  }
  printf("OK UNDO %s\n", entry.action);
}
