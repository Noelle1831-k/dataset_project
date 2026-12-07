#include "app.hpp"

// Aggregate statistics: integer means, medians, totals and report rows.

int total_clients(const Store &store) {
  return static_cast<int>(store.clients.size());
}

long long total_capital(const Store &store) {
  long long total = 0;
  for (size_t i = 0; i < store.clients.size(); i++) {
    if (store.clients[i].active) {
      total += store.clients[i].capital;
    }
  }
  return total;
}

int mean_score(const Store &store) {
  long long total = 0;
  int count = 0;
  for (size_t i = 0; i < store.clients.size(); i++) {
    if (!store.clients[i].active) {
      continue;
    }
    total += store.clients[i].score;
    count++;
  }
  if (count == 0) {
    return 0;
  }
  return static_cast<int>(total / count);
}

int median_score(const Store &store) {
  vector<int> scores;
  for (size_t i = 0; i < store.clients.size(); i++) {
    if (store.clients[i].active) {
      scores.push_back(store.clients[i].score);
    }
  }
  if (scores.empty()) {
    return 0;
  }
  std::sort(scores.begin(), scores.end());
  int mid = static_cast<int>(scores.size()) / 2;
  if (scores.size() % 2 == 1) {
    return scores[mid];
  }
  return (scores[mid - 1] + scores[mid]) / 2;
}

int outlier_count(const Store &store) {
  if (store.clients.empty()) {
    return 0;
  }
  int avg = mean_score(store);
  int hits = 0;
  for (size_t i = 0; i < store.clients.size(); i++) {
    if (!store.clients[i].active) {
      continue;
    }
    int delta = store.clients[i].score - avg;
    if (delta < 0) {
      delta = -delta;
    }
    if (delta > 250) {
      hits++;
    }
  }
  return hits;
}

long long growth_projection(const Client &client, int ticks) {
  long long cap = client.capital;
  int n = 0;
  while (n < ticks) {
    long long growth_bp = (client.alloc[2] + client.alloc[3]) * client.risk;
    cap += cap * growth_bp / 1000000;
    n++;
  }
  return cap;
}

string stats_line(const Store &store) {
  int best = -1;
  int worst = -1;
  best_worst(const_cast<Store &>(store), best, worst);
  string best_tok = best < 0 ? "-" : std::to_string(best);
  string worst_tok = worst < 0 ? "-" : std::to_string(worst);
  string line = "STATS " + std::to_string(total_clients(store));
  line += " " + std::to_string(store_active_count(store));
  line += " " + std::to_string(mean_score(store));
  line += " " + std::to_string(total_capital(store));
  line += " " + std::to_string(store.wealth);
  line += " " + std::to_string(store.tick);
  line += " " + best_tok;
  line += " " + worst_tok;
  return line;
}

string state_line(const Store &store) {
  string line = "STATE " + std::to_string(store.tick);
  line += " " + std::to_string(store.wealth);
  line += " " + std::to_string(store.clients.size());
  line += " " + std::to_string(store_active_count(store));
  line += " " + std::to_string(store.capacity);
  line += " " + std::to_string(store.history.size());
  return line;
}
