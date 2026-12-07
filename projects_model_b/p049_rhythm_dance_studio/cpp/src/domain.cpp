#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 DanceClass::score() const {
  return ((enrolled * 100 + rating) * level) / 100;
}

string DanceClass::status() const {
  if (enrolled >= 20 && rating >= 8000) {
    return "HOT";
  }
  if (rating >= 6000) {
    return "STEADY";
  }
  return "COLD";
}

DanceClass makeClass(const string& cid, const string& style, i64 level, i64 fee) {
  DanceClass item;
  item.cid = cid;
  item.style = style;
  item.level = level;
  item.fee = fee;
  return item;
}

bool styleOk(const string& style) {
  static const vector<string> styles = {"JAZZ", "HIPHOP", "BALLET", "SALSA", "TAP"};
  return find(styles.begin(), styles.end(), style) != styles.end();
}

bool fieldOk(const string& field) {
  return field == "LEVEL" || field == "FEE" || field == "ENROLLED" || field == "RATING";
}

Bounds boundsFor(const string& field) {
  if (field == "LEVEL") {
    return Bounds{1, 5};
  }
  if (field == "FEE") {
    return Bounds{0, 1000000};
  }
  if (field == "ENROLLED") {
    return Bounds{0, 10000};
  }
  return Bounds{0, 10000};
}
}  // namespace engine
