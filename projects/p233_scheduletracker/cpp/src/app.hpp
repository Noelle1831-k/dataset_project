#ifndef APP_HPP
#define APP_HPP

#include <exception>
#include <istream>
#include <map>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

const long long MAX_DAY = 6;
const long long MAX_END = 1440;
const long long MAX_DUR = 1440;
const long long MAX_PRIO = 100;
const long long MAX_TITLE = 20;
const long long MAX_ID = 16;

class CommandError : public std::exception {
 public:
  std::string code;
  explicit CommandError(const std::string &value);
  const char *what() const noexcept override;
};

struct Task {
  std::string id;
  std::string title;
  long long day;
  long long start;
  long long dur;
  long long prio;
  bool done;
};

Task cloneTask(const Task &task);
long long taskEnd(const Task &task);

struct Store {
  std::map<std::string, Task> tasks;
  std::vector<std::vector<std::string>> byDay;
  Store();
  bool has(const std::string &taskId) const;
  Task *find(const std::string &taskId);
  long long size() const;
  std::vector<std::string> ids() const;
  void add(const Task &task);
  bool remove(const std::string &taskId);
  void reindex(const std::string &taskId, long long oldDay);
  std::vector<Task> dayTasks(long long day) const;
  std::vector<Task> allTasks() const;
};

struct HistoryEntry {
  std::string kind;
  Task task;
};

class History {
 public:
  std::vector<HistoryEntry> entries;
  History();
  long long depth() const;
  void record(const std::string &kind, const Task &task);
  long long undo(Store &store, long long count);
};

std::vector<std::string> tokenize(const std::string &line);
bool isIntToken(const std::string &text);
long long parseInteger(const std::string &text);
bool validId(const std::string &text);
bool validTitle(const std::string &text);
std::string requireId(const std::string &text);
long long checkDay(long long value);
long long checkSpan(long long start, long long dur);
long long checkPrio(long long value);
bool parseStatus(const std::string &text);
long long undoCount(const std::vector<std::string> &args);
std::string toUpper(const std::string &text);

std::string addTask(Store &store, History &history, const std::vector<std::string> &args);
std::string updateTask(Store &store, History &history, const std::vector<std::string> &args);
std::string deleteTask(Store &store, History &history, const std::vector<std::string> &args);

std::string formatTask(const Task &task);
std::vector<std::string> queryDay(Store &store, const std::vector<std::string> &args);
long long scoreOf(const Task &task);
std::vector<std::string> rankTop(Store &store, const std::vector<std::string> &args);
std::vector<std::string> planDay(Store &store, const std::vector<std::string> &args);

long long medianOf(std::vector<long long> values);
long long busiestDay(Store &store);
std::vector<std::string> stats(Store &store);

int run(std::istream &input, std::ostream &output);

#endif
