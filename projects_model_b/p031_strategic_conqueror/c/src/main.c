#include "common.h"

static char *trim_line(char *line) {
  size_t length = strlen(line);
  while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r' ||
                        line[length - 1] == ' ' || line[length - 1] == '\t')) {
    line[--length] = '\0';
  }
  char *start = line;
  while (*start == ' ' || *start == '\t') ++start;
  return start;
}

static void head_word(const char *line, char *head, size_t capacity) {
  size_t i = 0;
  while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && i + 1 < capacity) {
    head[i] = (char)toupper((unsigned char)line[i]);
    ++i;
  }
  head[i] = '\0';
}

static void emit(const LineBuffer *out) {
  for (int i = 0; i < out->count; ++i) {
    fputs(out->lines[i], stdout);
    fputc('\n', stdout);
  }
}

int main(void) {
  Registry registry;
  Journal journal;
  OperationEngine engine;
  registry.count = 0;
  journal.count = 0;
  engine.reg = &registry;
  engine.log = &journal;
  engine.ready = false;
  engine.empire.gold = 0;
  engine.empire.troops = 0;
  engine.empire.capacity = 10000;
  engine.empire.turn = 0;
  engine.empire.captured = 0;
  char raw[1024];
  while (fgets(raw, sizeof(raw), stdin) != NULL) {
    char *line = trim_line(raw);
    if (*line == '\0') continue;
    char head[KEY_LEN];
    head_word(line, head, sizeof(head));
    if (strcmp(head, "EXIT") == 0 || strcmp(head, "QUIT") == 0) break;
    char command[KEY_LEN];
    FieldMap fields;
    fields.count = 0;
    StatusCode status = lex_decode(line, command, &fields);
    if (status != ST_OK) {
      printf("%s\n", met_status(status));
      continue;
    }
    LineBuffer out;
    out.count = 0;
    if (strcmp(command, "INIT") == 0) {
      status = ops_init(&engine, &fields, &out);
    } else if (strcmp(command, "MARCH") == 0) {
      status = ops_march(&engine, &fields, &out);
    } else if (strcmp(command, "RECRUIT") == 0) {
      status = ops_recruit(&engine, &fields, &out);
    } else if (strcmp(command, "ROLLBACK") == 0) {
      status = ops_rollback(&engine, &fields, &out);
    } else if (strcmp(command, "FILTER") == 0) {
      Territory rows[MAX_REGIONS];
      int count = 0;
      status = srch_filter(&registry, &fields, rows, &count);
      if (status == ST_OK) srch_render(rows, count, &out);
    } else if (strcmp(command, "REPORT") == 0) {
      status = engine.ready ? ST_OK : ST_NO_INIT;
      if (status == ST_OK) met_report(&registry, &engine.empire, &out);
    } else {
      status = ST_CMD;
    }
    if (status != ST_OK) {
      printf("%s\n", met_status(status));
    } else {
      emit(&out);
    }
  }
  return 0;
}
