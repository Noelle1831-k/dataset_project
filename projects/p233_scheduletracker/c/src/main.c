#include "app.h"

static Store g_store;
static History g_history;

static void print_error(void) {
  printf("ERR %s\n", g_error);
}

static void dispatch(char *command, char **args, int argc) {
  char message[128];
  if (strcmp(command, "ADD") == 0) {
    if (add_task(&g_store, &g_history, args, argc, message, sizeof(message))) {
      printf("%s\n", message);
    } else {
      print_error();
    }
  } else if (strcmp(command, "UPDATE") == 0) {
    if (update_task(&g_store, &g_history, args, argc, message, sizeof(message))) {
      printf("%s\n", message);
    } else {
      print_error();
    }
  } else if (strcmp(command, "DEL") == 0) {
    if (delete_task(&g_store, &g_history, args, argc, message, sizeof(message))) {
      printf("%s\n", message);
    } else {
      print_error();
    }
  } else if (strcmp(command, "QUERY") == 0) {
    if (!query_day(&g_store, args, argc)) {
      print_error();
    }
  } else if (strcmp(command, "RANK") == 0) {
    if (!rank_top(&g_store, args, argc)) {
      print_error();
    }
  } else if (strcmp(command, "PLAN") == 0) {
    if (!plan_day(&g_store, args, argc)) {
      print_error();
    }
  } else if (strcmp(command, "STATS") == 0) {
    if (argc != 0) {
      set_error("E_ARG");
      print_error();
    } else {
      print_stats(&g_store);
    }
  } else if (strcmp(command, "UNDO") == 0) {
    long long count = 0;
    if (!undo_count(args, argc, &count)) {
      print_error();
    } else if (history_depth(&g_history) == 0) {
      set_error("E_UNDO");
      print_error();
    } else {
      int applied = history_undo(&g_history, &g_store, count);
      printf("U %d %d\n", applied, history_depth(&g_history));
    }
  } else {
    set_error("E_CMD");
    print_error();
  }
}

int run(FILE *input) {
  char line[MAX_LINE];
  char *tokens[MAX_TOKENS];
  store_init(&g_store);
  history_init(&g_history);
  while (fgets(line, sizeof(line), input) != NULL) {
    int count = tokenize_line(line, tokens, MAX_TOKENS);
    if (count == 0) {
      continue;
    }
    char command[MAX_TITLE + 1];
    upper_copy(tokens[0], command);
    if (strcmp(command, "QUIT") == 0 || strcmp(command, "EOF") == 0) {
      break;
    }
    dispatch(command, tokens + 1, count - 1);
  }
  return 0;
}

int main(void) {
  return run(stdin);
}
