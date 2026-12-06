#include "app.hpp"

string parentGuard(Store &store, const string &bid, const string &parent) {
  if (parent == "-") {
    return "";
  }
  if (!validId(parent)) {
    return "ERR BAD_PARENT";
  }
  if (!store.has(parent)) {
    return "ERR NOT_FOUND";
  }
  string cursor = parent;
  int steps = 0;
  while (cursor != "-" && steps < MAX_CHAIN) {
    if (cursor == bid) {
      return "ERR CYCLE";
    }
    Body *current = store.get(cursor);
    if (current == nullptr) {
      break;
    }
    cursor = current->parent;
    steps += 1;
  }
  return "";
}

vector<string> cmdAdd(Store &store, const vector<string> &args) {
  if (args.size() != 8) {
    return {"ERR SYNTAX"};
  }
  const string &bid = args[0];
  const string &name = args[1];
  const string &kind = args[2];
  const string &parent = args[3];
  if (!validId(bid)) {
    return {"ERR BAD_ID"};
  }
  if (!validName(name)) {
    return {"ERR BAD_NAME"};
  }
  if (!validKind(kind)) {
    return {"ERR BAD_KIND"};
  }
  if (parent != "-" && !validId(parent)) {
    return {"ERR BAD_PARENT"};
  }
  ll numbers[4];
  for (int i = 0; i < 4; i += 1) {
    if (!parseIntStrict(args[4 + static_cast<size_t>(i)], numbers[i])) {
      return {"ERR BAD_VALUE"};
    }
  }
  if (numbers[0] < 1 || numbers[1] < 1 || numbers[2] < 0) {
    return {"ERR BAD_VALUE"};
  }
  if (store.has(bid)) {
    return {"ERR DUP_ID"};
  }
  string err = parentGuard(store, bid, parent);
  if (!err.empty()) {
    return {err};
  }
  Body body(bid, name, kind, parent, numbers[0], numbers[1], numbers[2], numbers[3]);
  store.insert(body);
  recordAdd(store, body);
  return {"OK ADD " + bid};
}

vector<string> cmdUpdate(Store &store, const vector<string> &args) {
  if (args.size() != 3) {
    return {"ERR SYNTAX"};
  }
  const string &bid = args[0];
  const string &field = args[1];
  const string &raw = args[2];
  if (!validId(bid)) {
    return {"ERR BAD_ID"};
  }
  if (!validField(field)) {
    return {"ERR BAD_FIELD"};
  }
  Body *body = store.get(bid);
  if (body == nullptr) {
    return {"ERR NOT_FOUND"};
  }
  if (field == "name") {
    if (!validName(raw)) {
      return {"ERR BAD_NAME"};
    }
    string old = body->name;
    body->setField(field, raw);
    recordUpdate(store, *body, field, old);
    return {"OK UPDATE " + bid + " name " + raw};
  }
  if (field == "kind") {
    if (!validKind(raw)) {
      return {"ERR BAD_KIND"};
    }
    string old = body->kind;
    body->setField(field, raw);
    recordUpdate(store, *body, field, old);
    return {"OK UPDATE " + bid + " kind " + raw};
  }
  if (field == "parent") {
    string old = body->parent;
    string err = parentGuard(store, bid, raw);
    if (!err.empty()) {
      return {err};
    }
    body->setField(field, raw);
    recordUpdate(store, *body, field, old);
    return {"OK UPDATE " + bid + " parent " + raw};
  }
  ll value = 0;
  if (!parseIntStrict(raw, value)) {
    return {"ERR BAD_VALUE"};
  }
  if (field == "orbit_days" && value < 1) {
    return {"ERR BAD_VALUE"};
  }
  if (field == "radius_km" && value < 1) {
    return {"ERR BAD_VALUE"};
  }
  if (field == "distance_km" && value < 0) {
    return {"ERR BAD_VALUE"};
  }
  ll old = body->rawField(field);
  body->setField(field, value);
  recordUpdate(store, *body, field, old);
  return {"OK UPDATE " + bid + " " + field + " " + to_string(value)};
}

vector<string> cmdDel(Store &store, const vector<string> &args) {
  if (args.size() != 1) {
    return {"ERR SYNTAX"};
  }
  const string &bid = args[0];
  if (!validId(bid)) {
    return {"ERR BAD_ID"};
  }
  Body *body = store.get(bid);
  if (body == nullptr) {
    return {"ERR NOT_FOUND"};
  }
  if (store.hasChildren(bid)) {
    return {"ERR HAS_CHILDREN"};
  }
  recordDel(store, *body);
  store.remove(bid);
  return {"OK DEL " + bid};
}
