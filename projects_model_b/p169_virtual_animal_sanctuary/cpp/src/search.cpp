#include "common.hpp"

using namespace std;

namespace engine {

bool matches(const Animal& animal, const Args& args) {
  auto species = args.find("species");
  if (species != args.end() && animal.species != species->second) {
    return false;
  }
  auto habitat = args.find("habitat");
  if (habitat != args.end() && animal.habitat != habitat->second) {
    return false;
  }
  auto status = args.find("status");
  if (status != args.end() && animal.status != status->second) {
    return false;
  }
  auto floor = args.find("min_wellness");
  if (floor != args.end() && animal.wellness < stoll(floor->second)) {
    return false;
  }
  return true;
}

vector<Animal> filter_residents(const Repository& registry, const Args& args) {
  vector<Animal> selected;
  for (const Animal& animal : registry.all()) {
    if (matches(animal, args)) {
      selected.push_back(animal);
    }
  }
  sort(selected.begin(), selected.end(),
       [](const Animal& left, const Animal& right) { return left.ident < right.ident; });
  return selected;
}

vector<Animal> rank_residents(const Repository& registry, i64 top) {
  vector<Animal> ranked = registry.all();
  sort(ranked.begin(), ranked.end(), [](const Animal& left, const Animal& right) {
    const i64 delta = score_of(right) - score_of(left);
    if (delta != 0) {
      return delta < 0;
    }
    return left.ident < right.ident;
  });
  if (top >= 0 && top < static_cast<i64>(ranked.size())) {
    ranked.resize(static_cast<size_t>(top));
  }
  return ranked;
}

}  // namespace engine
