#include "app.hpp"

int scoreOf(const Unit &unit) {
  int base = unit.hp * 10 + unit.atk * 3 + unit.mov * 2;
  if (unit.active != 0) {
    base += 5;
  }
  return base;
}

bool compareUnits(const Unit &a, const Unit &b) {
  int sa = scoreOf(a);
  int sb = scoreOf(b);
  if (sa > sb) {
    return true;
  }
  if (sa < sb) {
    return false;
  }
  if (a.uid < b.uid) {
    return true;
  }
  return false;
}

std::vector<Unit> sortUnits(const std::vector<Unit> &units) {
  std::vector<Unit> arr = units;
  for (std::size_t i = 1; i < arr.size(); i += 1) {
    Unit key = arr[i];
    long j = static_cast<long>(i) - 1;
    while (j >= 0 && compareUnits(key, arr[static_cast<std::size_t>(j)])) {
      arr[static_cast<std::size_t>(j + 1)] = arr[static_cast<std::size_t>(j)];
      j -= 1;
    }
    arr[static_cast<std::size_t>(j + 1)] = key;
  }
  return arr;
}

std::vector<std::string> rankUnits(Battlefield &bf,
                              const std::vector<std::string> &args) {
  std::vector<std::string> out;
  if (args.size() != 1) {
    out.push_back("ERR ARGS");
    return out;
  }
  long long n = 0;
  if (!parseUInt(args[0], n)) {
    out.push_back("ERR ARGS");
    return out;
  }
  if (n > 1000) {
    out.push_back("ERR RANGE");
    return out;
  }
  std::vector<Unit> ranked = sortUnits(bf.live());
  long long limit = n;
  if (limit > static_cast<long long>(ranked.size())) {
    limit = static_cast<long long>(ranked.size());
  }
  long long i = 0;
  while (i < limit) {
    const Unit &unit = ranked[static_cast<std::size_t>(i)];
    out.push_back("R " + std::to_string(i + 1) + " " + unit.uid + " " +
                  std::to_string(scoreOf(unit)));
    i += 1;
  }
  out.push_back("END " + std::to_string(limit));
  return out;
}
