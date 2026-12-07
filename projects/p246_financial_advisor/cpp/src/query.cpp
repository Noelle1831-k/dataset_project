#include "app.hpp"

// Filtering, range scans, listing and predicate matching over clients.

bool match_risk(const Client &client, int risk) {
  if (risk < 0) {
    return true;
  }
  return client.risk == risk;
}

bool match_active(const Client &client) {
  return client.active;
}

void select_clients(Store &store, int risk, vector<int> &out) {
  for (size_t i = 0; i < store.clients.size(); i++) {
    const Client &cl = store.clients[i];
    if (!match_active(cl)) {
      continue;
    }
    if (!match_risk(cl, risk)) {
      continue;
    }
    out.push_back(static_cast<int>(i));
  }
}

void range_scan(Store &store, long long low_cap, long long high_cap, vector<int> &out) {
  size_t i = 0;
  while (i < store.clients.size()) {
    const Client &cl = store.clients[i];
    i++;
    if (!cl.active) {
      continue;
    }
    if (cl.capital < low_cap) {
      continue;
    }
    if (cl.capital > high_cap) {
      continue;
    }
    out.push_back(static_cast<int>(i) - 1);
  }
}

int find_by_name(Store &store, const string &name) {
  for (size_t i = 0; i < store.clients.size(); i++) {
    if (store.clients[i].active && store.clients[i].name == name) {
      return static_cast<int>(i);
    }
  }
  return -1;
}

string client_line(const Client &client) {
  int active = client.active ? 1 : 0;
  string line = "CLIENT " + std::to_string(client.cid);
  line += " " + client.name;
  line += " " + std::to_string(client.risk);
  line += " " + std::to_string(active);
  line += " " + std::to_string(client.capital);
  line += " " + std::to_string(client.goal);
  line += " " + std::to_string(client.score);
  return line;
}

string alloc_line(const Client &client) {
  string line = "ALLOC " + std::to_string(client.alloc[0]);
  line += " " + std::to_string(client.alloc[1]);
  line += " " + std::to_string(client.alloc[2]);
  line += " " + std::to_string(client.alloc[3]);
  return line;
}

vector<int> distinct_risks(const Store &store) {
  bool seen[6] = {false, false, false, false, false, false};
  for (size_t i = 0; i < store.clients.size(); i++) {
    if (store.clients[i].active) {
      int risk = store.clients[i].risk;
      if (risk >= 1 && risk <= 5) {
        seen[risk] = true;
      }
    }
  }
  vector<int> out;
  for (int r = 1; r <= 5; r++) {
    if (seen[r]) {
      out.push_back(r);
    }
  }
  return out;
}
