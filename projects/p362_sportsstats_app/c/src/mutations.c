#include "app.h"

void cmd_add(Store *state, History *hist, char fields[][FIELD_MAX], int nfields) {
  if (nfields != 5) {
    printf("ERR ARG\n");
    return;
  }
  int pid = 0;
  if (!parse_int(fields[1], 1, 999999, &pid)) {
    printf("ERR ARG\n");
    return;
  }
  if (!valid_ident(fields[2])) {
    printf("ERR ARG\n");
    return;
  }
  if (!valid_ident(fields[3])) {
    printf("ERR ARG\n");
    return;
  }
  if (!valid_ident(fields[4])) {
    printf("ERR ARG\n");
    return;
  }
  const char *err = add_error(state, pid);
  if (err != NULL) {
    printf("%s\n", err);
    return;
  }
  push_snapshot(hist, state, "ADD");
  add_player(state, pid, fields[2], fields[3], fields[4]);
  printf("OK ADD %d\n", pid);
}

void cmd_record(Store *state, History *hist, char fields[][FIELD_MAX], int nfields) {
  if (nfields != 6) {
    printf("ERR ARG\n");
    return;
  }
  int pid = 0;
  int mid = 0;
  int points = 0;
  int minutes = 0;
  int assists = 0;
  if (!parse_int(fields[1], 1, 999999, &pid)) {
    printf("ERR ARG\n");
    return;
  }
  if (!parse_int(fields[2], 1, 999999, &mid)) {
    printf("ERR ARG\n");
    return;
  }
  if (!parse_int(fields[3], 0, 100000, &points)) {
    printf("ERR ARG\n");
    return;
  }
  if (!parse_int(fields[4], 0, 100000, &minutes)) {
    printf("ERR ARG\n");
    return;
  }
  if (!parse_int(fields[5], 0, 100000, &assists)) {
    printf("ERR ARG\n");
    return;
  }
  const char *err = record_error(state, pid, mid);
  if (err != NULL) {
    printf("%s\n", err);
    return;
  }
  push_snapshot(hist, state, "RECORD");
  put_record(state, pid, mid, points, minutes, assists);
  printf("OK RECORD %d %d %d\n", pid, mid, points);
}

void cmd_del(Store *state, History *hist, char fields[][FIELD_MAX], int nfields) {
  if (nfields != 2) {
    printf("ERR ARG\n");
    return;
  }
  int pid = 0;
  if (!parse_int(fields[1], 1, 999999, &pid)) {
    printf("ERR ARG\n");
    return;
  }
  if (find_player(state, pid) == NULL) {
    printf("ERR NO_ID\n");
    return;
  }
  push_snapshot(hist, state, "DEL");
  remove_player(state, pid);
  printf("OK DEL %d\n", pid);
}
