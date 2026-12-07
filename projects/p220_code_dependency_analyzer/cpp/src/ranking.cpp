#include "app.hpp"

using namespace std;

static bool rank_before(const RankEntry &left, const RankEntry &right) {
  if (left.score != right.score) {
    return left.score > right.score;
  }
  return left.id < right.id;
}

int impact_scores(const Store &store, const string *kind, vector<RankEntry> &out) {
  vector<int> ids;
  if (kind == NULL) {
    ids = store.all_ids();
  } else {
    ids = ids_of_kind(store, *kind);
  }
  out.clear();
  for (size_t index = 0; index < ids.size(); index += 1) {
    int nid = ids[index];
    vector<int> reachable = reverse_reach(store, nid);
    RankEntry entry;
    entry.id = nid;
    entry.score = static_cast<int>(reachable.size());
    out.push_back(entry);
  }
  return static_cast<int>(out.size());
}

int rank_nodes(const Store &store, int k, const string *kind, vector<RankEntry> &out) {
  vector<RankEntry> scores;
  int total = impact_scores(store, kind, scores);
  sort(scores.begin(), scores.end(), rank_before);
  out.clear();
  int selected = 0;
  while (selected < total && selected < k) {
    out.push_back(scores[selected]);
    selected += 1;
  }
  return selected;
}
