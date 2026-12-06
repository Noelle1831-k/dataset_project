#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

using namespace std;
using ll = long long;

const int KIND_COUNT = 5;
const int METRIC_COUNT = 4;
const ll INT_LIMIT = 1000000000000LL;
const int MAX_CHAIN = 10000;
const int MAX_K = 100;
const int HISTORY_LIMIT = 200;

extern const char *KIND_NAMES[KIND_COUNT];
extern const char *METRIC_NAMES[METRIC_COUNT];

struct Body {
  string bid;
  string name;
  string kind;
  string parent;
  ll orbit;
  ll radius;
  ll distance;
  ll discovered;
  Body();
  Body(const string &bid, const string &name, const string &kind, const string &parent,
       ll orbit, ll radius, ll distance, ll discovered);
  string row() const;
  ll rawField(const string &field) const;
  void setField(const string &field, const string &text);
  void setField(const string &field, ll value);
};

struct Action {
  int type;
  Body snap;
  string field;
  bool numeric;
  ll oldNum;
  string oldText;
};

struct Store {
  vector<Body> bodies;
  vector<Action> actions;
  int find(const string &bid) const;
  bool has(const string &bid) const;
  Body *get(const string &bid);
  void insert(const Body &body);
  void remove(const string &bid);
  vector<Body> sortedBodies() const;
  vector<string> children(const string &bid) const;
  bool hasChildren(const string &bid) const;
  vector<string> chain(const string &bid) const;
  int depth(const string &bid) const;
};

vector<string> tokenize(const string &line);
bool isIntToken(const string &tok);
bool parseIntStrict(const string &tok, ll &out);
bool validId(const string &value);
bool validName(const string &value);
bool validKind(const string &value);
bool validMetric(const string &value);
bool validField(const string &value);
ll metricValue(const Body &body, const string &metric);

vector<string> cmdAdd(Store &store, const vector<string> &args);
vector<string> cmdUpdate(Store &store, const vector<string> &args);
vector<string> cmdDel(Store &store, const vector<string> &args);
string parentGuard(Store &store, const string &bid, const string &parent);

void recordAdd(Store &store, const Body &body);
void recordDel(Store &store, const Body &body);
void recordUpdate(Store &store, const Body &body, const string &field, const string &oldText);
void recordUpdate(Store &store, const Body &body, const string &field, ll oldNum);
vector<string> handleUndo(Store &store);

vector<string> cmdList(Store &store, const vector<string> &args);
vector<string> cmdWindow(Store &store, const vector<string> &args);

vector<string> cmdTopk(Store &store, const vector<string> &args);

ll medianOfSorted(const vector<ll> &values);
ll meanOf(const vector<ll> &values);
string aggregateLine(const vector<ll> &values);
vector<string> cmdStats(Store &store);

vector<string> dispatch(Store &store, const vector<string> &tokens);
vector<string> cmdSim(Store &store, const vector<string> &args);
vector<string> cmdPath(Store &store, const vector<string> &args);

#endif
