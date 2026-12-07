#include "app.hpp"

#include <algorithm>

namespace eff {

long long workPerElement(const Record &record) {
  return (record.ops * 1000LL) / record.n;
}

long long spacePerElement(const Record &record) {
  return (record.space * 1000LL) / record.n;
}

long long timePoints(const Record &record) {
  long long work = workPerElement(record);
  if (work > FULL_POINTS) {
    return 0;
  }
  return FULL_POINTS - work;
}

long long spacePoints(const Record &record) {
  long long work = spacePerElement(record);
  if (work > FULL_POINTS) {
    return 0;
  }
  return FULL_POINTS - work;
}

long long scoreOf(const Record &record) {
  return (timePoints(record) * 6 + spacePoints(record) * 4) / 10;
}

std::string gradeOf(const Record &record) {
  long long score = scoreOf(record);
  if (score >= 8500) {
    return "A";
  }
  if (score >= 7000) {
    return "B";
  }
  if (score >= 5000) {
    return "C";
  }
  if (score >= 2500) {
    return "D";
  }
  return "E";
}

std::string bandOf(const Record &record) {
  long long n = record.n;
  long long ops = record.ops;
  if (ops <= n + 8) {
    return "CONST";
  }
  if (ops <= 4 * n + 16) {
    return "LINEAR";
  }
  if (ops <= 64 * n + 64) {
    return "NLOGN";
  }
  if (ops <= n * n) {
    return "QUADRATIC";
  }
  return "EXPONENTIAL";
}

long long metricValue(const Record &record, const std::string &field) {
  if (field == "score") {
    return scoreOf(record);
  }
  return record.get(field);
}

void cmdRank(Store &store, const std::vector<std::string> &args) {
  if (args.empty() || args.size() > 2) {
    printf("ERR SYNTAX\n");
    return;
  }
  long long k = 0;
  if (!parseInt(args[0], k) || k <= 0) {
    printf("ERR RANGE\n");
    return;
  }
  std::string field = "score";
  if (args.size() == 2) {
    field = args[1];
    if (field != "score" && fieldOf(field).empty()) {
      printf("ERR ARG\n");
      return;
    }
  }
  std::vector<Record> items = store.items;
  std::sort(items.begin(), items.end(), [&field](const Record &left, const Record &right) {
    long long leftValue = metricValue(left, field);
    long long rightValue = metricValue(right, field);
    if (leftValue != rightValue) {
      return leftValue > rightValue;
    }
    if (left.ops != right.ops) {
      return left.ops < right.ops;
    }
    return left.rid < right.rid;
  });
  long long take = k;
  if (take > static_cast<long long>(items.size())) {
    take = static_cast<long long>(items.size());
  }
  printf("RANK %lld\n", take);
  for (long long pos = 0; pos < take; ++pos) {
    const Record &record = items[static_cast<std::size_t>(pos)];
    printf("R %lld %s %lld %lld %s\n", pos + 1, record.rid.c_str(),
           metricValue(record, field), scoreOf(record), gradeOf(record).c_str());
  }
}

}  // namespace eff
