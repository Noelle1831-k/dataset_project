#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

class RequestError {
 public:
  RequestError(Status status, std::string code)
      : status_(status), code_(std::move(code)) {}
  Status status() const { return status_; }
  const std::string& code() const { return code_; }

 private:
  Status status_;
  std::string code_;
};

using Args = std::map<std::string, std::string>;
using Token = std::pair<std::string, std::string>;

extern const std::set<std::string> kSpecies;
extern const std::set<std::string> kHabitats;
extern const std::set<std::string> kCareKinds;
extern const std::set<std::string> kStatuses;
extern const std::map<std::string, i64> kCapacity;
extern const std::map<std::string, std::pair<i64, i64>> kCaring;

constexpr i64 kWellbeingCap = 100;
constexpr i64 kReleaseFloor = 80;
constexpr i64 kConservationScale = 10000;
constexpr i64 kOutlierBand = 20;

struct Animal {
  std::string ident;
  std::string species;
  std::string habitat;
  i64 health = 0;
  i64 wellness = 0;
  std::string status = "active";
  i64 care_units = 0;
};

i64 score_of(const Animal& animal);
void apply_care(Animal& animal, const std::string& kind, i64 units);
Animal build_animal(const std::string& ident, const std::string& species,
                    const std::string& habitat, i64 health);
bool can_release(const Animal& animal);
bool is_outlier(i64 wellness, i64 mean);

struct Snapshot {
  std::unordered_map<std::string, Animal> table;
  std::vector<std::string> order;
  std::map<std::string, i64> occupancy;
  i64 active = 0;
  i64 released = 0;
};

struct Repository {
  std::unordered_map<std::string, Animal> table;
  std::vector<std::string> order;
  std::map<std::string, i64> occupancy;
  i64 active = 0;
  i64 released = 0;

  bool add(const Animal& animal);
  Animal* get(const std::string& ident);
  const Animal* get(const std::string& ident) const;
  bool known(const std::string& ident) const;
  std::vector<Animal> all() const;
  i64 occupancy_of(const std::string& habitat) const;
  bool mark_released(Animal& animal);
  Snapshot snapshot() const;
  void restore(const Snapshot& snap);
  i64 size() const;
};

struct Journal {
  std::deque<Snapshot> snapshots;
  std::size_t limit = 512;
  i64 replays = 0;

  void record(const Snapshot& snapshot);
  i64 depth() const;
  Status replay(Repository& registry, i64 steps);
};

struct Engine {
  Repository* registry = nullptr;
  Journal* journal = nullptr;

  std::string rescue(const Args& args);
  std::string care(const Args& args);
  std::string release(const Args& args);
};

void tokenize(const std::string& line, std::string& command,
              std::vector<Token>& pairs);
Args decode_args(const std::vector<Token>& pairs,
                 const std::set<std::string>& allowed);
i64 decode_int(const std::string& text, i64 low, i64 high);
std::string decode_id(const std::string& text);
std::string decode_choice(const std::string& text,
                          const std::set<std::string>& choices);
void require_keys(const Args& args, std::initializer_list<const char*> keys);

bool matches(const Animal& animal, const Args& args);
std::vector<Animal> filter_residents(const Repository& registry, const Args& args);
std::vector<Animal> rank_residents(const Repository& registry, i64 top);

std::string render_row(const Animal& animal);
i64 mean_wellness(const std::vector<i64>& values);
i64 median_wellness(const std::vector<i64>& values);
i64 percentile_90(const std::vector<i64>& values);
std::string summarize(const Repository& registry);

Args normalize(const std::string& command, const std::vector<Token>& pairs);
std::vector<std::string> dispatch(Engine& engine, Repository& registry,
                                  Journal& journal, const std::string& command,
                                  const Args& args);
int run(std::istream& input, std::ostream& output);

}  // namespace engine

#endif
