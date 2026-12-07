#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Article &article) {
  if (items_.count(article.hid) > 0) return false;
  items_[article.hid] = article;
  census_[article.cat] += 1;
  totalRegistered_ += 1;
  return true;
}

void Registry::forceAdd(const Article &article) {
  items_[article.hid] = article;
  census_[article.cat] += 1;
  totalRegistered_ += 1;
}

const Article *Registry::find(const string &hid) const {
  auto it = items_.find(hid);
  if (it == items_.end()) return nullptr;
  return &it->second;
}

Article *Registry::findMutable(const string &hid) {
  auto it = items_.find(hid);
  if (it == items_.end()) return nullptr;
  return &it->second;
}

bool Registry::contains(const string &hid) const {
  return items_.count(hid) > 0;
}

bool Registry::erase(const string &hid) {
  auto it = items_.find(hid);
  if (it == items_.end()) return false;
  auto cit = census_.find(it->second.cat);
  if (cit != census_.end()) {
    cit->second -= 1;
    if (cit->second <= 0) census_.erase(cit);
  }
  items_.erase(it);
  totalRemoved_ += 1;
  return true;
}

vector<Article> Registry::all() const {
  vector<Article> pool;
  pool.reserve(items_.size());
  for (const auto &kv : items_) pool.push_back(kv.second);
  return pool;
}

size_t Registry::size() const {
  return items_.size();
}

vector<Article> Registry::byCategory(const string &cat, bool useFilter) const {
  vector<Article> pool;
  for (const auto &kv : items_) {
    if (useFilter && kv.second.cat != cat) continue;
    pool.push_back(kv.second);
  }
  return pool;
}

i64 Registry::heatTotal(const vector<Article> &pool) const {
  i64 total = 0;
  for (const Article &article : pool) total += article.heat();
  return total;
}

i64 Registry::readTotal() const {
  i64 total = 0;
  for (const auto &kv : items_) total += kv.second.reads;
  return total;
}

const map<string, i64> &Registry::census() const {
  return census_;
}
