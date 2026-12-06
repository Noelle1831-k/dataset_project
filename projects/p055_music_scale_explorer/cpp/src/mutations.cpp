#include "app.hpp"

static Outcome failOutcome(const char *code) {
  Outcome out;
  out.ok = false;
  out.text = code;
  out.record.kind = -1;
  out.record.hasSnapshot = false;
  return out;
}

Outcome addScale(Store &store, const std::string &sid, const std::string &name,
                 int root, const std::vector<int> &degrees) {
  if (store.get(sid) != NULL) {
    return failOutcome("ERR DUP");
  }
  if (store.isFull()) {
    return failOutcome("ERR LIMIT");
  }
  Scale scale(sid, name, root, degrees);
  store.insert(scale);
  Outcome out;
  out.ok = true;
  out.text = "OK ADD " + sid;
  out.record.kind = 0;
  out.record.id = sid;
  out.record.hasSnapshot = false;
  return out;
}

Outcome delScale(Store &store, const std::string &sid) {
  Scale gone;
  if (!store.remove(sid, gone)) {
    return failOutcome("ERR NOTFOUND");
  }
  Outcome out;
  out.ok = true;
  out.text = "OK DEL " + sid;
  out.record.kind = 1;
  out.record.id = sid;
  out.record.snapshot = gone;
  out.record.hasSnapshot = true;
  return out;
}

Outcome transposeScale(Store &store, const std::string &sid, int delta) {
  Scale *scale = store.get(sid);
  if (scale == NULL) {
    return failOutcome("ERR NOTFOUND");
  }
  int raw = scale->root + delta;
  scale->root = ((raw % 12) + 12) % 12;
  scale->rev += 1;
  Outcome out;
  out.ok = true;
  out.text = "OK TRANSPOSE " + sid + " " + std::to_string(scale->root);
  out.record.kind = 2;
  out.record.id = sid;
  out.record.delta = delta;
  out.record.hasSnapshot = false;
  return out;
}

Outcome playScale(Store &store, const std::string &sid, int n) {
  Scale *scale = store.get(sid);
  if (scale == NULL) {
    return failOutcome("ERR NOTFOUND");
  }
  std::string text = "PLAY " + sid;
  int idx = 0;
  while (idx < n) {
    text += " ";
    text += std::to_string(scale->noteAt(idx));
    idx += 1;
  }
  scale->plays += 1;
  scale->rev += 1;
  Outcome out;
  out.ok = true;
  out.text = text;
  out.record.kind = 3;
  out.record.id = sid;
  out.record.hasSnapshot = false;
  return out;
}
