#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

ScanResult srch_top(Registry &registry, const FilterSpec &spec) {
  ScanResult result;
  vector<Alien *> matches;
  for (Alien &alien : registry.items) {
    if (spec.has_sector && alien.sector != spec.sector) continue;
    if (spec.has_type && alien.kind != spec.type) continue;
    if (spec.has_status && alien.status != spec.status) continue;
    if (alien.power < spec.min_power || alien.power > spec.max_power) continue;
    matches.push_back(&alien);
  }
  sort(matches.begin(), matches.end(), [](const Alien *left, const Alien *right) {
    if (left->power != right->power) return left->power > right->power;
    return left->ident < right->ident;
  });
  result.matched = static_cast<int>(matches.size());
  size_t shown = min<size_t>(matches.size(), static_cast<size_t>(spec.top));
  result.chosen.assign(matches.begin(), matches.begin() + static_cast<ptrdiff_t>(shown));
  return result;
}

}
