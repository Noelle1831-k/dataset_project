#include "app.h"

static int compare_value(const void *left, const void *right) {
  long long a = *(const long long *)left;
  long long b = *(const long long *)right;
  if (a < b) {
    return -1;
  }
  return a > b ? 1 : 0;
}

long long median_of(long long *values, int count) {
  if (count == 0) {
    return 0;
  }
  qsort(values, (size_t)count, sizeof(long long), compare_value);
  if (count % 2 == 1) {
    return values[count / 2];
  }
  return (values[count / 2 - 1] + values[count / 2]) / 2;
}

long long busiest_day(Store *store) {
  static Task tasks[MAX_TASKS];
  long long best_day = -1;
  long long best_value = -1;
  long long day = 0;
  while (day <= MAX_DAY) {
    int count = store_day_sorted(store, day, tasks);
    if (count > 0) {
      long long open_dur = 0;
      int index = 0;
      while (index < count) {
        if (!tasks[index].done) {
          open_dur += tasks[index].dur;
        }
        index += 1;
      }
      if (open_dur > best_value) {
        best_value = open_dur;
        best_day = day;
      }
    }
    day += 1;
  }
  return best_day;
}

int print_stats(Store *store) {
  static Task tasks[MAX_TASKS];
  static long long durs[MAX_TASKS];
  long long days[MAX_DAY + 1];
  int count = store_all_sorted(store, tasks);
  long long done = 0;
  long long total_dur = 0;
  long long open_dur = 0;
  int index = 0;
  int day = 0;
  while (day <= MAX_DAY) {
    days[day] = 0;
    day += 1;
  }
  while (index < count) {
    total_dur += tasks[index].dur;
    durs[index] = tasks[index].dur;
    days[tasks[index].day] += 1;
    if (tasks[index].done) {
      done += 1;
    } else {
      open_dur += tasks[index].dur;
    }
    index += 1;
  }
  long long used_days = 0;
  day = 0;
  while (day <= MAX_DAY) {
    if (days[day] > 0) {
      used_days += 1;
    }
    day += 1;
  }
  long long mean = 0;
  if (count > 0) {
    mean = total_dur / count;
  }
  printf("S count %d\n", count);
  printf("S done %lld\n", done);
  printf("S open %d\n", count - (int)done);
  printf("S totalDur %lld\n", total_dur);
  printf("S openDur %lld\n", open_dur);
  printf("S meanDur %lld\n", mean);
  printf("S medianDur %lld\n", median_of(durs, count));
  printf("S days %lld\n", used_days);
  printf("S busiest %lld\n", busiest_day(store));
  return 1;
}
