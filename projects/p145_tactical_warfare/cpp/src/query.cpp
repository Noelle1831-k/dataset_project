#include "app.hpp"

#include <algorithm>

bool matches(const Unit &unit, int side, int kind, const int *box) {
  if (side >= 0 && unit.side != side) {
    return false;
  }
  if (kind >= 0 && unit.kind != kind) {
    return false;
  }
  if (box != nullptr) {
    if (unit.x < box[0] || unit.x > box[2]) {
      return false;
    }
    if (unit.y < box[1] || unit.y > box[3]) {
      return false;
    }
  }
  return true;
}

std::vector<std::string> rangeScan(Battlefield &bf,
                                   const std::vector<std::string> &args) {
  std::vector<std::string> out;
  if (args.size() != 6) {
    out.push_back("ERR ARGS");
    return out;
  }
  int side = parseSide(args[0]);
  int kind = parseKind(args[1]);
  if (side == -2) {
    out.push_back("ERR SIDE");
    return out;
  }
  if (kind == -2) {
    out.push_back("ERR KIND");
    return out;
  }
  long long vals[4] = {0, 0, 0, 0};
  for (int i = 0; i < 4; i += 1) {
    if (!parseUInt(args[static_cast<std::size_t>(i + 2)], vals[i])) {
      out.push_back("ERR ARGS");
      return out;
    }
  }
  if (vals[0] >= bf.width || vals[2] >= bf.width) {
    out.push_back("ERR BOUNDS");
    return out;
  }
  if (vals[1] >= bf.height || vals[3] >= bf.height) {
    out.push_back("ERR BOUNDS");
    return out;
  }
  int x0 = static_cast<int>(vals[0]);
  int y0 = static_cast<int>(vals[1]);
  int x1 = static_cast<int>(vals[2]);
  int y1 = static_cast<int>(vals[3]);
  if (x0 > x1) {
    int swapX = x0;
    x0 = x1;
    x1 = swapX;
  }
  if (y0 > y1) {
    int swapY = y0;
    y0 = y1;
    y1 = swapY;
  }
  int box[4] = {x0, y0, x1, y1};
  std::vector<Unit> selected;
  std::vector<Unit> live = bf.live();
  for (std::size_t i = 0; i < live.size(); i += 1) {
    if (matches(live[i], side, kind, box)) {
      selected.push_back(live[i]);
    }
  }
  std::sort(selected.begin(), selected.end(),
            [](const Unit &a, const Unit &b) { return a.uid < b.uid; });
  for (std::size_t i = 0; i < selected.size(); i += 1) {
    const Unit &unit = selected[i];
    out.push_back("U " + unit.uid + " " + std::to_string(unit.side) + " " +
                  std::to_string(unit.kind) + " " + std::to_string(unit.x) +
                  " " + std::to_string(unit.y) + " " +
                  std::to_string(unit.hp) + " " + std::to_string(unit.atk));
  }
  out.push_back("END " + std::to_string(selected.size()));
  return out;
}

int countSide(const Battlefield &bf, int side) {
  int total = 0;
  std::vector<Unit> live = bf.live();
  for (std::size_t i = 0; i < live.size(); i += 1) {
    if (live[i].side == side) {
      total += 1;
    }
  }
  return total;
}
