#include "app.hpp"

namespace ss {

static const long long ITEM_SIZE_MAX = 1000000000LL;

static int kindBonus(const std::string& kind) {
  if (kind == "SYS") {
    return 10;
  }
  if (kind == "APP") {
    return 5;
  }
  return 0;
}

int threatScore(const Item& item) {
  long long acc = 0;
  for (char ch : item.hash) {
    acc = (acc * 31 + static_cast<long long>(static_cast<unsigned char>(ch))) % 10000;
  }
  long long sizePenalty = item.size / 1024;
  if (sizePenalty > 30) {
    sizePenalty = 30;
  }
  long long entropy = acc % 21;
  long long probe = acc % 7;
  long long total = item.severity + kindBonus(item.kind);
  total += sizePenalty + entropy + probe * 2;
  if (total > 100) {
    total = 100;
  }
  if (total < 0) {
    total = 0;
  }
  return static_cast<int>(total);
}

int findingsFor(const Item& item, int score) {
  int base = score / 20;
  if (item.size / 1024 >= 8) {
    base += 1;
  }
  return base + item.tampered;
}

std::string cmdAdd(const std::vector<std::string>& tokens, Store& store) {
  if (!hasArity(tokens, 5)) {
    return "ERR SYNTAX";
  }
  long long idValue = 0;
  ParseStatus idStatus = parseBounded(tokens[0], 1, 9999, idValue);
  if (idStatus == PARSE_SYNTAX) {
    return "ERR SYNTAX";
  }
  if (idStatus == PARSE_RANGE) {
    return "ERR ARG";
  }
  std::string kind = normalizeKind(tokens[1]);
  if (kind.empty()) {
    return "ERR KIND";
  }
  long long size = 0;
  ParseStatus sizeStatus = parseBounded(tokens[2], 0, ITEM_SIZE_MAX, size);
  if (sizeStatus == PARSE_SYNTAX) {
    return "ERR SYNTAX";
  }
  if (sizeStatus == PARSE_RANGE) {
    return "ERR RANGE";
  }
  std::string digest = normalizeHash(tokens[3]);
  if (digest.empty()) {
    return "ERR ARG";
  }
  long long severity = 0;
  ParseStatus sevStatus = parseBounded(tokens[4], 0, 100, severity);
  if (sevStatus == PARSE_SYNTAX) {
    return "ERR SYNTAX";
  }
  if (sevStatus == PARSE_RANGE) {
    return "ERR RANGE";
  }
  int id = static_cast<int>(idValue);
  if (findItem(store, id) != nullptr) {
    return "ERR DUP_ID";
  }
  Item item = makeItem(id, kind, size, digest, static_cast<int>(severity));
  pushHistory(store, "ADD", nullptr, id);
  putItem(store, item);
  return "OK ADD " + std::to_string(id);
}

std::string cmdScan(const std::vector<std::string>& tokens, Store& store) {
  if (!hasArity(tokens, 1)) {
    return "ERR SYNTAX";
  }
  long long idValue = 0;
  ParseStatus status = parseBounded(tokens[0], 1, 9999, idValue);
  if (status == PARSE_SYNTAX) {
    return "ERR SYNTAX";
  }
  if (status == PARSE_RANGE) {
    return "ERR ARG";
  }
  Item* item = findItem(store, static_cast<int>(idValue));
  if (item == nullptr) {
    return "ERR NOT_FOUND";
  }
  pushHistory(store, "SCAN", item, item->id);
  int score = threatScore(*item);
  item->score = score;
  item->status = "SCANNED";
  item->findings = findingsFor(*item, score);
  std::string verdict = "CLEAR";
  if (score >= store.threshold || item->tampered != 0) {
    item->alerts += 1;
    store.alerts += 1;
    verdict = "ALERT";
  }
  return "SCAN " + std::to_string(item->id) + " SCORE " + std::to_string(score) +
         " FINDINGS " + std::to_string(item->findings) + " " + verdict;
}

std::string cmdIntegrity(const std::vector<std::string>& tokens, Store& store) {
  if (!hasArity(tokens, 2)) {
    return "ERR SYNTAX";
  }
  long long idValue = 0;
  ParseStatus status = parseBounded(tokens[0], 1, 9999, idValue);
  if (status == PARSE_SYNTAX) {
    return "ERR SYNTAX";
  }
  if (status == PARSE_RANGE) {
    return "ERR ARG";
  }
  std::string digest = normalizeHash(tokens[1]);
  if (digest.empty()) {
    return "ERR ARG";
  }
  Item* item = findItem(store, static_cast<int>(idValue));
  if (item == nullptr) {
    return "ERR NOT_FOUND";
  }
  pushHistory(store, "INTEGRITY", item, item->id);
  if (digest == item->hash) {
    item->tampered = 0;
    return "INTEGRITY " + std::to_string(item->id) + " MATCH";
  }
  item->tampered = 1;
  item->alerts += 1;
  store.alerts += 1;
  return "INTEGRITY " + std::to_string(item->id) + " MISMATCH ALERT";
}

std::string cmdDel(const std::vector<std::string>& tokens, Store& store) {
  if (!hasArity(tokens, 1)) {
    return "ERR SYNTAX";
  }
  long long idValue = 0;
  ParseStatus status = parseBounded(tokens[0], 1, 9999, idValue);
  if (status == PARSE_SYNTAX) {
    return "ERR SYNTAX";
  }
  if (status == PARSE_RANGE) {
    return "ERR ARG";
  }
  Item* item = findItem(store, static_cast<int>(idValue));
  if (item == nullptr) {
    return "ERR NOT_FOUND";
  }
  pushHistory(store, "DEL", item, item->id);
  removeItem(store, item->id);
  return "OK DEL " + std::to_string(static_cast<int>(idValue));
}

std::string cmdSet(const std::vector<std::string>& tokens, Store& store) {
  if (!hasArity(tokens, 1)) {
    return "ERR SYNTAX";
  }
  long long value = 0;
  ParseStatus status = parseBounded(tokens[0], 0, 100, value);
  if (status == PARSE_SYNTAX) {
    return "ERR SYNTAX";
  }
  if (status == PARSE_RANGE) {
    return "ERR RANGE";
  }
  pushHistory(store, "SET", nullptr, 0);
  store.threshold = static_cast<int>(value);
  return "OK SET " + std::to_string(static_cast<int>(value));
}

}  // namespace ss
