#include "app.hpp"

using namespace std;

static bool lower_id(const Item &a, const Item &b) {
  return a.id < b.id;
}

int structure_score(const Item &item) {
  int extra = 0;
  if (item.kind == KIND_TEMPLE) {
    extra = 50;
  } else if (item.kind == KIND_MARKET) {
    extra = 20;
  }
  return item.level * 100 + item.workers * 3 + extra;
}

vector<Item> visible_items(const State &st, bool include_all) {
  vector<Item> out;
  for (size_t i = 0; i < st.items.size(); i += 1) {
    if (include_all || st.items[i].active) {
      out.push_back(st.items[i]);
    }
  }
  return out;
}

vector<Item> sort_by_id(vector<Item> items) {
  sort(items.begin(), items.end(), lower_id);
  return items;
}

vector<string> list_lines(const State &st, bool include_all) {
  vector<Item> items = sort_by_id(visible_items(st, include_all));
  vector<string> lines;
  for (size_t i = 0; i < items.size(); i += 1) {
    const Item &it = items[i];
    int flag = it.active ? 1 : 0;
    string line = to_string(it.id) + " " + string(kind_name(it.kind)) + " " +
                  to_string(it.level) + " " + to_string(it.workers) + " " + to_string(flag);
    lines.push_back(line);
  }
  lines.push_back("END " + to_string(items.size()));
  return lines;
}
