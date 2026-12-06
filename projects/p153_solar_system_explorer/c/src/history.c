#include "app.h"

static void push_action(Store *store, const Action *action) {
  if (store->action_count >= MAX_HISTORY) {
    for (int i = 0; i + 1 < MAX_HISTORY; i += 1) {
      store->actions[i] = store->actions[i + 1];
    }
    store->action_count = MAX_HISTORY - 1;
  }
  store->actions[store->action_count] = *action;
  store->action_count += 1;
}

void record_add(Store *store, const Body *body) {
  Action action;
  action.type = 0;
  action.snap = *body;
  action.field[0] = '\0';
  action.numeric = 0;
  action.old_num = 0;
  action.old_text[0] = '\0';
  push_action(store, &action);
}

void record_del(Store *store, const Body *body) {
  Action action;
  action.type = 2;
  action.snap = *body;
  action.field[0] = '\0';
  action.numeric = 0;
  action.old_num = 0;
  action.old_text[0] = '\0';
  push_action(store, &action);
}

void record_update(Store *store, const Body *body, const char *field,
                   const char *old_text, ll old_num, int numeric) {
  Action action;
  action.type = 1;
  action.snap = *body;
  strcpy(action.field, field);
  action.numeric = numeric;
  action.old_num = old_num;
  if (numeric) {
    action.old_text[0] = '\0';
  } else {
    strcpy(action.old_text, old_text);
  }
  push_action(store, &action);
}

void cmd_undo(Store *store, Reply *reply) {
  if (store->action_count == 0) {
    reply_add(reply, "ERR EMPTY_HISTORY");
    return;
  }
  Action action = store->actions[store->action_count - 1];
  store->action_count -= 1;
  const char *label = "UPDATE";
  if (action.type == 0) {
    store_remove(store, action.snap.bid);
    label = "ADD";
  } else if (action.type == 2) {
    store_insert(store, &action.snap);
    label = "DEL";
  } else {
    Body *body = store_find(store, action.snap.bid);
    if (body == NULL) {
      reply_add(reply, "ERR NOT_FOUND");
      return;
    }
    if (action.numeric) {
      body_set_num(body, action.field, action.old_num);
    } else {
      body_set_text(body, action.field, action.old_text);
    }
  }
  char line[64];
  snprintf(line, sizeof(line), "OK UNDO %s", label);
  reply_add(reply, line);
}
