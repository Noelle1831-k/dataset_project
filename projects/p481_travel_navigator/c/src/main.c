#include "app.h"

#define HANDLE_EMPTY 0
#define HANDLE_LINE 1
#define HANDLE_QUIT 2

static int line_error(char *out, const char *code) {
  strcpy(out, code);
  return HANDLE_LINE;
}

static int handle_line(Store *store, const char *line, char *out) {
  char tokens[MAX_TOKENS][TOKEN_MAX];
  int count = split_line(line, tokens, MAX_TOKENS);
  if (count == 0) {
    return HANDLE_EMPTY;
  }
  const char *cmd = tokens[0];
  if (strcmp(cmd, "ADDPLACE") == 0) {
    if (count != 4) {
      return line_error(out, "ERR SYNTAX");
    }
    int pid = 0;
    char name[NAME_MAX];
    char category[CAT_MAX];
    if (!parse_id(tokens[1], &pid) || !parse_word(tokens[2], name)) {
      return line_error(out, "ERR ARG");
    }
    if (!parse_category(tokens[3], category)) {
      return line_error(out, "ERR CATEGORY");
    }
    add_place_cmd(store, pid, name, category, out);
    return HANDLE_LINE;
  }
  if (strcmp(cmd, "ADDROUTE") == 0) {
    if (count != 5) {
      return line_error(out, "ERR SYNTAX");
    }
    int src = 0;
    int dst = 0;
    long long minutes = 0;
    if (!parse_id(tokens[1], &src) || !parse_id(tokens[2], &dst) ||
        !parse_int(tokens[3], 1, MAX_MINUTES, &minutes)) {
      return line_error(out, "ERR ARG");
    }
    char mode[MODE_MAX];
    if (!parse_mode(tokens[4], mode)) {
      return line_error(out, "ERR MODE");
    }
    if (src == dst) {
      return line_error(out, "ERR SELF_ROUTE");
    }
    add_route_cmd(store, src, dst, (int)minutes, mode, out);
    return HANDLE_LINE;
  }
  if (strcmp(cmd, "DELPLACE") == 0) {
    if (count != 2) {
      return line_error(out, "ERR SYNTAX");
    }
    int pid = 0;
    if (!parse_id(tokens[1], &pid)) {
      return line_error(out, "ERR ARG");
    }
    del_place_cmd(store, pid, out);
    return HANDLE_LINE;
  }
  if (strcmp(cmd, "MARK") == 0) {
    if (count != 3) {
      return line_error(out, "ERR SYNTAX");
    }
    int pid = 0;
    int flag = 0;
    if (!parse_id(tokens[1], &pid) || !parse_flag(tokens[2], &flag)) {
      return line_error(out, "ERR ARG");
    }
    mark_cmd(store, pid, flag, out);
    return HANDLE_LINE;
  }
  if (strcmp(cmd, "CONTACT") == 0) {
    if (count != 3) {
      return line_error(out, "ERR SYNTAX");
    }
    int pid = 0;
    int phone = 0;
    if (!parse_id(tokens[1], &pid) || !parse_phone(tokens[2], &phone)) {
      return line_error(out, "ERR ARG");
    }
    contact_cmd(store, pid, phone, out);
    return HANDLE_LINE;
  }
  if (strcmp(cmd, "ROUTE") == 0) {
    if (count != 3) {
      return line_error(out, "ERR SYNTAX");
    }
    int src = 0;
    int dst = 0;
    if (!parse_id(tokens[1], &src) || !parse_id(tokens[2], &dst)) {
      return line_error(out, "ERR ARG");
    }
    if (store_find_place(store, src) < 0 || store_find_place(store, dst) < 0) {
      return line_error(out, "ERR NO_PLACE");
    }
    format_route(store, src, dst, out);
    return HANDLE_LINE;
  }
  if (strcmp(cmd, "NEARBY") == 0) {
    if (count != 3) {
      return line_error(out, "ERR SYNTAX");
    }
    int pid = 0;
    long long k = 0;
    if (!parse_id(tokens[1], &pid) || !parse_int(tokens[2], 1, 1000, &k)) {
      return line_error(out, "ERR ARG");
    }
    if (store_find_place(store, pid) < 0) {
      return line_error(out, "ERR NO_PLACE");
    }
    format_nearby(store, pid, (int)k, out);
    return HANDLE_LINE;
  }
  if (strcmp(cmd, "RANK") == 0) {
    if (count != 2) {
      return line_error(out, "ERR SYNTAX");
    }
    long long k = 0;
    if (!parse_int(tokens[1], 1, 1000, &k)) {
      return line_error(out, "ERR ARG");
    }
    format_rank(store, (int)k, out);
    return HANDLE_LINE;
  }
  if (strcmp(cmd, "STATS") == 0) {
    if (count != 1) {
      return line_error(out, "ERR SYNTAX");
    }
    format_stats(store, out);
    return HANDLE_LINE;
  }
  if (strcmp(cmd, "UNDO") == 0) {
    if (count != 1) {
      return line_error(out, "ERR SYNTAX");
    }
    history_undo(store, out);
    return HANDLE_LINE;
  }
  if (strcmp(cmd, "QUIT") == 0) {
    return HANDLE_QUIT;
  }
  return line_error(out, "ERR SYNTAX");
}

int main(void) {
  static Store store;
  static char out[OUT_MAX];
  char line[1024];
  store_init(&store);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    int status = handle_line(&store, line, out);
    if (status == HANDLE_EMPTY) {
      continue;
    }
    if (status == HANDLE_QUIT) {
      break;
    }
    printf("%s\n", out);
  }
  return 0;
}
