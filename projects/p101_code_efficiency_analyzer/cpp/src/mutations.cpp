#include "app.hpp"

namespace eff {

void cmdAdd(Store &store, History &history, const std::vector<std::string> &args) {
  if (args.size() != 5) {
    printf("ERR SYNTAX\n");
    return;
  }
  const std::string &rid = args[0];
  const std::string &name = args[1];
  if (!validId(rid) || !validName(name)) {
    printf("ERR ARG\n");
    return;
  }
  long long n = 0;
  long long ops = 0;
  long long space = 0;
  if (!parseInt(args[2], n) || !parseInt(args[3], ops) || !parseInt(args[4], space)) {
    printf("ERR ARG\n");
    return;
  }
  if (!inMetricBounds("n", n) || !inMetricBounds("ops", ops) || !inMetricBounds("space", space)) {
    printf("ERR ARG\n");
    return;
  }
  Record record(rid, name, n, ops, space);
  if (!store.insert(record)) {
    printf("ERR DUP\n");
    return;
  }
  history.push(makeAddEntry(rid));
  printf("OK ADD %s %lld %s\n", rid.c_str(), scoreOf(record), bandOf(record).c_str());
}

void cmdUpdate(Store &store, History &history, const std::vector<std::string> &args) {
  if (args.size() != 3) {
    printf("ERR SYNTAX\n");
    return;
  }
  const std::string &rid = args[0];
  if (!validId(rid)) {
    printf("ERR ARG\n");
    return;
  }
  std::string field = fieldOf(args[1]);
  if (field.empty()) {
    printf("ERR ARG\n");
    return;
  }
  long long value = 0;
  if (!parseInt(args[2], value) || !inMetricBounds(field, value)) {
    printf("ERR ARG\n");
    return;
  }
  Record *record = store.find(rid);
  if (record == NULL) {
    printf("ERR NOTFOUND\n");
    return;
  }
  long long oldValue = record->get(field);
  if (oldValue != value) {
    record->set(field, value);
    history.push(makeUpdateEntry(rid, field, oldValue));
  }
  printf("OK UPDATE %s %s %lld %lld\n", rid.c_str(), field.c_str(), value, scoreOf(*record));
}

void cmdDel(Store &store, History &history, const std::vector<std::string> &args) {
  if (args.size() != 1) {
    printf("ERR SYNTAX\n");
    return;
  }
  const std::string &rid = args[0];
  if (!validId(rid)) {
    printf("ERR ARG\n");
    return;
  }
  int index = store.findIndex(rid);
  if (index < 0) {
    printf("ERR NOTFOUND\n");
    return;
  }
  Record record = store.removeAt(index);
  history.push(makeDeleteEntry(record));
  printf("OK DEL %s %d\n", rid.c_str(), store.count());
}

void cmdUndo(Store &store, History &history, const std::vector<std::string> &args) {
  if (!args.empty()) {
    printf("ERR SYNTAX\n");
    return;
  }
  Entry entry;
  if (!history.pop(entry)) {
    printf("ERR STATE\n");
    return;
  }
  if (entry.kind == "add") {
    int index = store.findIndex(entry.rid);
    if (index >= 0) {
      store.removeAt(index);
    }
  } else if (entry.kind == "update") {
    Record *record = store.find(entry.rid);
    if (record != NULL) {
      record->set(entry.field, entry.oldValue);
    }
  } else if (entry.hasRecord) {
    store.restore(entry.record.copy());
  }
  printf("OK UNDO %s %s %d\n", entry.kind.c_str(), entry.rid.c_str(), store.count());
}

}  // namespace eff
