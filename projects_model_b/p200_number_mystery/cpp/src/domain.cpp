#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::target_for(i64 level) {
  return TARGET_BASE + TARGET_PER_LEVEL * level;
}

string engine::normalize_mode(const string& text) {
  string mode = text;
  for (char& ch : mode) {
    ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
  }
  if (mode != "asc" && mode != "desc") {
    return "";
  }
  return mode;
}

i64 engine::apply_rule(i64 value, i64 level, const string& mode) {
  const i64 sign = mode == "asc" ? 1 : -1;
  return value + sign * level;
}

i64 engine::floor_div(i64 numerator, i64 denominator) {
  if (denominator <= 0) {
    return 0;
  }
  if (numerator >= 0) {
    return numerator / denominator;
  }
  return -((-numerator + denominator - 1) / denominator);
}
