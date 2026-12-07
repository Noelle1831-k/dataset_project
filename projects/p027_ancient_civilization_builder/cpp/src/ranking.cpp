#include "app.hpp"

using namespace std;

static bool higher_score(const Item &a, const Item &b) {
  int left = structure_score(a);
  int right = structure_score(b);
  if (left != right) {
    return left > right;
  }
  return a.id < b.id;
}

vector<string> top_k(const State &st, int k) {
  vector<Item> candidates = visible_items(st, false);
  sort(candidates.begin(), candidates.end(), higher_score);
  vector<string> lines;
  int picked = 0;
  for (size_t i = 0; i < candidates.size(); i += 1) {
    if (picked >= k) {
      break;
    }
    lines.push_back(to_string(candidates[i].id) + " " + to_string(structure_score(candidates[i])));
    picked += 1;
  }
  lines.push_back("END " + to_string(picked));
  return lines;
}

const Item *best_structure(const State &st, int &score) {
  const Item *best = NULL;
  int best_score = 0;
  for (size_t i = 0; i < st.items.size(); i += 1) {
    const Item &it = st.items[i];
    if (!it.active) {
      continue;
    }
    int current = structure_score(it);
    if (best == NULL || current > best_score) {
      best = &it;
      best_score = current;
    } else if (current == best_score && it.id < best->id) {
      best = &it;
    }
  }
  score = best_score;
  return best;
}
