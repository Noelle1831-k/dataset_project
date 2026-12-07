#include "app.h"

static int cmp_power(const void *a, const void *b) {
  const Unit *left = (const Unit *)a;
  const Unit *right = (const Unit *)b;
  if (left->power != right->power) {
    if (left->power > right->power) {
      return -1;
    }
    return 1;
  }
  if (left->id != right->id) {
    if (left->id < right->id) {
      return -1;
    }
    return 1;
  }
  return 0;
}

static int cmp_id(const void *a, const void *b) {
  const Unit *left = (const Unit *)a;
  const Unit *right = (const Unit *)b;
  return left->id - right->id;
}

static void print_q_rows(const Unit *rows, int count) {
  int i = 0;
  while (i < count) {
    printf("Q %d %s %d\n", rows[i].id, rows[i].name, rows[i].power);
    i += 1;
  }
}

void cmd_query(const World *world, char *tokens[], int count) {
  if (count < 2 || count > 3) {
    printf("ERR ARGS\n");
    return;
  }
  char mode[32];
  copy_text(mode, sizeof(mode), tokens[1]);
  lower_text(mode);
  Unit rows[MAX_UNITS];
  int n = 0;
  if (strcmp(mode, "sector") == 0) {
    if (count != 3) {
      printf("ERR ARGS\n");
      return;
    }
    int sector = 0;
    if (!parse_positive(tokens[2], &sector) || sector > world->sectors) {
      printf("ERR SECTOR\n");
      return;
    }
    int i = 0;
    while (i < world->unit_count) {
      if (world->units[i].status == ACTIVE && world->units[i].sector == sector) {
        rows[n] = world->units[i];
        n += 1;
      }
      i += 1;
    }
    qsort(rows, (size_t)n, sizeof(Unit), cmp_power);
    printf("QUERY sector %d %d\n", sector, n);
    print_q_rows(rows, n);
    return;
  }
  if (strcmp(mode, "name") == 0) {
    if (count != 3) {
      printf("ERR ARGS\n");
      return;
    }
    const char *prefix = tokens[2];
    size_t prefix_len = strlen(prefix);
    int i = 0;
    while (i < world->unit_count) {
      if (prefix_len == 0 || strncmp(world->units[i].name, prefix, prefix_len) == 0) {
        rows[n] = world->units[i];
        n += 1;
      }
      i += 1;
    }
    qsort(rows, (size_t)n, sizeof(Unit), cmp_id);
    printf("QUERY name %s %d\n", prefix, n);
    print_q_rows(rows, n);
    return;
  }
  if (strcmp(mode, "status") == 0) {
    if (count != 3) {
      printf("ERR ARGS\n");
      return;
    }
    char label[32];
    copy_text(label, sizeof(label), tokens[2]);
    upper_text(label);
    int status = -1;
    if (strcmp(label, "ACTIVE") == 0) {
      status = ACTIVE;
    } else if (strcmp(label, "DEFEATED") == 0) {
      status = DEFEATED;
    } else {
      printf("ERR ARGS\n");
      return;
    }
    int i = 0;
    while (i < world->unit_count) {
      if (world->units[i].status == status) {
        rows[n] = world->units[i];
        n += 1;
      }
      i += 1;
    }
    qsort(rows, (size_t)n, sizeof(Unit), cmp_id);
    printf("QUERY status %s %d\n", label, n);
    print_q_rows(rows, n);
    return;
  }
  printf("ERR QUERY\n");
}
