#ifndef SAFESCAN_APP_HPP
#define SAFESCAN_APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

namespace ss {

enum ParseStatus { PARSE_OK, PARSE_SYNTAX, PARSE_RANGE };

struct Item {
  int id;
  std::string kind;
  long long size;
  std::string hash;
  int severity;
  int score;
  std::string status;
  int tampered;
  int findings;
  int alerts;
};

struct Entry {
  std::string action;
  bool has_item;
  Item item;
  long long alerts;
  int threshold;
  int item_id;
};

struct Store {
  std::vector<Item> items;
  int threshold;
  long long alerts;
  std::vector<Entry> history;
};

std::vector<std::string> splitTokens(const std::string& line);
ParseStatus parseBounded(const std::string& token, long long low, long long high, long long& out);
std::string normalizeKind(const std::string& token);
std::string normalizeHash(const std::string& token);
bool hasArity(const std::vector<std::string>& tokens, size_t expected);

Item makeItem(int id, const std::string& kind, long long size, const std::string& hash, int severity);
Item* findItem(Store& store, int id);
void putItem(Store& store, const Item& item);
bool removeItem(Store& store, int id);
std::vector<Item*> sortedItems(Store& store);
void pushHistory(Store& store, const std::string& action, const Item* snapshot, int item_id);

int threatScore(const Item& item);
int findingsFor(const Item& item, int score);
std::string cmdAdd(const std::vector<std::string>& tokens, Store& store);
std::string cmdScan(const std::vector<std::string>& tokens, Store& store);
std::string cmdIntegrity(const std::vector<std::string>& tokens, Store& store);
std::string cmdDel(const std::vector<std::string>& tokens, Store& store);
std::string cmdSet(const std::vector<std::string>& tokens, Store& store);

std::string cmdUndo(const std::vector<std::string>& tokens, Store& store);
int historyDepth(const Store& store);

std::string cmdShow(const std::vector<std::string>& tokens, Store& store);
std::string cmdList(const std::vector<std::string>& tokens, Store& store);

std::string cmdRank(const std::vector<std::string>& tokens, Store& store);

std::string cmdStats(const std::vector<std::string>& tokens, Store& store);

std::string handleLine(const std::vector<std::string>& tokens, Store& store);
int runLoop(std::istream& input, std::ostream& output);

}  // namespace ss

#endif
