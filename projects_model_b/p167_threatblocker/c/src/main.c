#include "common.h"

static bool is_stop_word(const char *command) {
  return strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0;
}

static void emit_reply(const Reply *reply) {
  for (int i = 0; i < reply->count; ++i) {
    fputs(reply->lines[i], stdout);
    fputc('\n', stdout);
  }
}

int main(void) {
  static OperationEngine engine;
  static Journal journal;
  static Reply reply;
  static Field fields[LEX_MAX_FIELDS];
  char line[LEX_LINE_MAX];
  char command[LEX_MAX_KEY];
  int field_count = 0;
  StatusCode status;

  ops_init(&engine, &journal);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    status = lex_split(line, command, sizeof(command), fields, &field_count);
    if (status != ST_OK) {
      printf("%s\n", lex_error(status));
      continue;
    }
    if (command[0] == '\0') {
      continue;
    }
    if (is_stop_word(command)) {
      if (field_count > 0) {
        printf("ERR BAD_ARG\n");
        continue;
      }
      break;
    }
    ops_handle(&engine, command, fields, field_count, &reply);
    emit_reply(&reply);
  }
  return 0;
}
