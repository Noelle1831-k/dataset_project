#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Scale {
  std::string id;
  std::string name;
  int root;
  std::vector<int> degrees;
  long long plays;
  long long rev;

  Scale();
  Scale(const std::string &sid, const std::string &label, int rootPc,
        const std::vector<int> &steps);
  int span() const;
  int degreeCount() const;
  int noteAt(int index) const;
};

struct Record {
  int kind;
  std::string id;
  int delta;
  Scale snapshot;
  bool hasSnapshot;

  Record();
};

struct Outcome {
  bool ok;
  std::string text;
  Record record;

  Outcome();
};

struct Store {
  std::vector<Scale> slots;

  Store();
  std::size_t count() const;
  bool isFull() const;
  int findIndex(const std::string &sid) const;
  Scale *get(const std::string &sid);
  const Scale *peek(const std::string &sid) const;
  bool insert(const Scale &scale);
  bool remove(const std::string &sid, Scale &gone);
  bool restore(const Scale &scale);
};

struct History {
  std::vector<Record> records;

  History();
  std::size_t depth() const;
  bool push(const Record &record);
  bool pop(Record &out);
  int undo(Store &store, int steps);
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, long long &out);
bool isIdent(const std::string &token, int maxLen);
bool parseDegrees(const std::string &token, std::vector<int> &out);
bool checkDegrees(const std::vector<int> &values);

Outcome addScale(Store &store, const std::string &sid, const std::string &name,
                 int root, const std::vector<int> &degrees);
Outcome delScale(Store &store, const std::string &sid);
Outcome transposeScale(Store &store, const std::string &sid, int delta);
Outcome playScale(Store &store, const std::string &sid, int n);

int listScales(const Store &store, int low, int high,
               std::vector<std::string> &lines);
int topK(const Store &store, int k, std::vector<std::string> &lines);
std::string formatStats(const Store &store);

#endif
