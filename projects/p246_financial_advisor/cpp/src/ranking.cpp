#include "app.hpp"

// Deterministic multi-key ranking with explicit tie-breaking.

bool rank_before(const Client &a, const Client &b) {
  if (a.score != b.score) {
    return a.score > b.score;
  }
  if (a.capital != b.capital) {
    return a.capital > b.capital;
  }
  if (a.cid != b.cid) {
    return a.cid < b.cid;
  }
  return false;
}

void insert_sort_clients(vector<int> &ids, const vector<Client> &clients) {
  int i = 1;
  while (i < static_cast<int>(ids.size())) {
    int j = i;
    while (j > 0 && rank_before(clients[ids[j]], clients[ids[j - 1]])) {
      int tmp = ids[j - 1];
      ids[j - 1] = ids[j];
      ids[j] = tmp;
      j--;
    }
    i++;
  }
}

void top_k(Store &store, int k, vector<int> &out) {
  vector<int> pool;
  for (size_t i = 0; i < store.clients.size(); i++) {
    if (!store.clients[i].active) {
      continue;
    }
    if (store.clients[i].score <= 0) {
      continue;
    }
    pool.push_back(static_cast<int>(i));
  }
  insert_sort_clients(pool, store.clients);
  if (k >= static_cast<int>(pool.size())) {
    out = pool;
    return;
  }
  for (int i = 0; i < k; i++) {
    out.push_back(pool[i]);
  }
}

void best_worst(Store &store, int &best_cid, int &worst_cid) {
  vector<int> ordered;
  for (size_t i = 0; i < store.clients.size(); i++) {
    if (store.clients[i].active) {
      ordered.push_back(static_cast<int>(i));
    }
  }
  best_cid = -1;
  worst_cid = -1;
  if (ordered.empty()) {
    return;
  }
  insert_sort_clients(ordered, store.clients);
  best_cid = store.clients[ordered[0]].cid;
  worst_cid = store.clients[ordered[ordered.size() - 1]].cid;
}

vector<int> rank_positions(Store &store) {
  vector<int> ordered;
  for (size_t i = 0; i < store.clients.size(); i++) {
    if (store.clients[i].active) {
      ordered.push_back(static_cast<int>(i));
    }
  }
  insert_sort_clients(ordered, store.clients);
  vector<int> cids;
  for (size_t i = 0; i < ordered.size(); i++) {
    cids.push_back(store.clients[ordered[i]].cid);
  }
  return cids;
}
