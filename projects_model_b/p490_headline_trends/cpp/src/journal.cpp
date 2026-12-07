#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::push(const JournalEntry &entry) {
  entries_.push_back(entry);
  if (entries_.size() > CAP) entries_.pop_front();
}

void Journal::recordRegister(const Article &article) {
  JournalEntry entry;
  entry.kind = "reg";
  entry.hid = article.hid;
  push(entry);
}

void Journal::recordUpdate(const Article &article, const Article &before) {
  JournalEntry entry;
  entry.kind = "upd";
  entry.hid = article.hid;
  entry.before = before;
  push(entry);
}

void Journal::recordRemove(const Article &article) {
  JournalEntry entry;
  entry.kind = "rem";
  entry.hid = article.hid;
  entry.before = article;
  push(entry);
}

size_t Journal::depth() const {
  return entries_.size();
}

bool Journal::empty() const {
  return entries_.empty();
}

bool Journal::pop(JournalEntry &out) {
  if (entries_.empty()) return false;
  out = entries_.back();
  entries_.pop_back();
  return true;
}

void Journal::clear() {
  entries_.clear();
}

Status Journal::replayHint(i64 n) const {
  if (n < 1 || n > static_cast<i64>(CAP)) return Status::BadArg;
  if (n > static_cast<i64>(entries_.size())) return Status::Empty;
  return Status::Ok;
}
