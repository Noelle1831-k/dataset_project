#include "app.hpp"

using namespace std;

bool compare_paths(const vector<int> &left, const vector<int> &right) {
  size_t bound = left.size() < right.size() ? left.size() : right.size();
  for (size_t index = 0; index < bound; index += 1) {
    if (left[index] != right[index]) {
      return left[index] < right[index];
    }
  }
  return left.size() < right.size();
}

vector<int> reverse_reach(const Store &store, int origin) {
  vector<int> queue;
  vector<bool> seen;
  vector<int> result;
  for (size_t index = 0; index < store.nodes.size(); index += 1) {
    seen.push_back(false);
  }
  int origin_index = store.find(origin);
  if (origin_index >= 0) {
    seen[static_cast<size_t>(origin_index)] = true;
  }
  queue.push_back(origin);
  size_t head = 0;
  while (head < queue.size()) {
    int current = queue[head];
    head += 1;
    vector<int> preds = store.incoming(current);
    for (size_t index = 0; index < preds.size(); index += 1) {
      int slot = store.find(preds[index]);
      if (slot >= 0 && !seen[static_cast<size_t>(slot)]) {
        seen[static_cast<size_t>(slot)] = true;
        queue.push_back(preds[index]);
      }
    }
  }
  for (size_t index = 0; index < queue.size(); index += 1) {
    if (queue[index] != origin) {
      result.push_back(queue[index]);
    }
  }
  sort(result.begin(), result.end());
  return result;
}

bool reaches(const Store &store, int start, int target) {
  vector<int> stack;
  vector<bool> seen;
  for (size_t index = 0; index < store.nodes.size(); index += 1) {
    seen.push_back(false);
  }
  stack.push_back(start);
  while (!stack.empty()) {
    int current = stack.back();
    stack.pop_back();
    if (current == target) {
      return true;
    }
    int slot = store.find(current);
    if (slot < 0 || seen[static_cast<size_t>(slot)]) {
      continue;
    }
    seen[static_cast<size_t>(slot)] = true;
    vector<int> next = store.outgoing(current);
    for (size_t index = 0; index < next.size(); index += 1) {
      int child_slot = store.find(next[index]);
      if (child_slot >= 0 && !seen[static_cast<size_t>(child_slot)]) {
        stack.push_back(next[index]);
      }
    }
  }
  return false;
}

vector<int> cycle_through(const Store &store, int start) {
  vector<pair<int, vector<int> > > frontier;
  vector<bool> visited;
  vector<int> empty;
  for (size_t index = 0; index < store.nodes.size(); index += 1) {
    visited.push_back(false);
  }
  int start_slot = store.find(start);
  if (start_slot >= 0) {
    visited[static_cast<size_t>(start_slot)] = true;
  }
  vector<int> seed;
  seed.push_back(start);
  frontier.push_back(make_pair(start, seed));
  int depth = 0;
  while (!frontier.empty() && depth < MAX_NODES) {
    bool has_return = false;
    vector<int> returning;
    vector<pair<int, vector<int> > > next;
    for (size_t index = 0; index < frontier.size(); index += 1) {
      int current = frontier[index].first;
      vector<int> path = frontier[index].second;
      vector<int> children = store.outgoing(current);
      for (size_t slot = 0; slot < children.size(); slot += 1) {
        int dst = children[slot];
        if (dst == start) {
          if (depth + 1 >= 2) {
            vector<int> candidate = path;
            candidate.push_back(start);
            if (!has_return || compare_paths(candidate, returning)) {
              returning = candidate;
              has_return = true;
            }
          }
          continue;
        }
        int dst_slot = store.find(dst);
        if (dst <= start || dst_slot < 0 || visited[static_cast<size_t>(dst_slot)]) {
          continue;
        }
        vector<int> extended = path;
        extended.push_back(dst);
        size_t found = next.size();
        for (size_t pos = 0; pos < next.size(); pos += 1) {
          if (next[pos].first == dst) {
            found = pos;
            break;
          }
        }
        if (found == next.size()) {
          next.push_back(make_pair(dst, extended));
        } else if (compare_paths(extended, next[found].second)) {
          next[found].second = extended;
        }
      }
    }
    if (has_return) {
      returning.pop_back();
      return returning;
    }
    for (size_t index = 0; index < next.size(); index += 1) {
      int dst_slot = store.find(next[index].first);
      if (dst_slot >= 0) {
        visited[static_cast<size_t>(dst_slot)] = true;
      }
    }
    frontier = next;
    depth += 1;
  }
  return empty;
}

bool find_cycle(const Store &store, vector<int> &out) {
  vector<int> ids = store.all_ids();
  bool found = false;
  vector<int> best;
  for (size_t index = 0; index < ids.size(); index += 1) {
    vector<int> cycle = cycle_through(store, ids[index]);
    if (cycle.empty()) {
      continue;
    }
    if (!found || cycle.size() < best.size() ||
        (cycle.size() == best.size() && compare_paths(cycle, best))) {
      best = cycle;
      found = true;
    }
  }
  if (found) {
    out = best;
  }
  return found;
}

int nodes_on_cycle(const Store &store) {
  vector<int> ids = store.all_ids();
  int count = 0;
  for (size_t index = 0; index < ids.size(); index += 1) {
    vector<int> successors = store.outgoing(ids[index]);
    for (size_t slot = 0; slot < successors.size(); slot += 1) {
      if (reaches(store, successors[slot], ids[index])) {
        count += 1;
        break;
      }
    }
  }
  return count;
}

vector<int> ids_of_kind(const Store &store, const string &kind) {
  vector<int> result;
  for (size_t index = 0; index < store.nodes.size(); index += 1) {
    if (store.nodes[index].kind == kind) {
      result.push_back(store.nodes[index].id);
    }
  }
  sort(result.begin(), result.end());
  return result;
}
