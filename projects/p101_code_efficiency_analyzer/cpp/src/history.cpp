#include "app.hpp"

namespace eff {

Entry makeAddEntry(const std::string &rid) {
  Entry entry;
  entry.kind = "add";
  entry.rid = rid;
  return entry;
}

Entry makeUpdateEntry(const std::string &rid, const std::string &field, long long oldValue) {
  Entry entry;
  entry.kind = "update";
  entry.rid = rid;
  entry.field = field;
  entry.oldValue = oldValue;
  return entry;
}

Entry makeDeleteEntry(const Record &record) {
  Entry entry;
  entry.kind = "del";
  entry.rid = record.rid;
  entry.record = record.copy();
  entry.hasRecord = true;
  return entry;
}

}  // namespace eff
