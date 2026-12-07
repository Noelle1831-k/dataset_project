#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

constexpr i64 TEMPO_MIN = 200;
constexpr i64 TEMPO_MAX = 3000;
constexpr i64 BP_MIN = 0;
constexpr i64 BP_MAX = 10000;
constexpr std::size_t CAPACITY = 256;
constexpr std::size_t JOURNAL_CAP = 512;

enum class Status { Ok, BadArg, NotFound, Empty, Dup, Limit, Syntax };
enum class Descriptor { Energetic, Calm, Happy, Sad, Balanced };
enum class JournalKind { Register, Update, Remove };

struct Track {
    std::string ident;
    i64 tempo = 0;
    std::string key;
    i64 instr = 0;
    i64 harm = 0;
    i64 loud = 0;
};

struct Profile {
    i64 energy = 0;
    i64 warmth = 0;
    i64 valence = 0;
    i64 calmness = 0;
    i64 happiness = 0;
    i64 score = 0;
    Descriptor descriptor = Descriptor::Balanced;
};

struct ParsedLine {
    std::string verb;
    std::vector<std::string> tokens;
};

struct IntField {
    bool ok = false;
    i64 value = 0;
    bool present = false;
};

struct TokenField {
    bool ok = false;
    std::string value;
    bool present = false;
};

struct JournalEntry {
    JournalKind kind = JournalKind::Update;
    std::string ident;
    Track snapshot;
};

const std::vector<std::string> &key_names();
const std::vector<std::string> &descriptor_names();
std::string descriptor_name(Descriptor value);
std::string error_code(Status value);

bool decode_int_text(const std::string &text, i64 &out);
bool to_pairs(const std::vector<std::string> &tokens, Args &out);
bool reject_unknown(const Args &args, const std::vector<std::string> &allowed);
bool has_key(const Args &args, const std::string &name);
IntField read_int(const Args &args, const std::string &name, i64 lo, i64 hi, bool required);
TokenField read_token(const Args &args, const std::string &name,
                      const std::vector<std::string> &allowed, bool required);
bool validate_id(const std::string &value);
ParsedLine parse_command(const std::string &line);
bool is_blank(const std::string &line);

Status build_track(const std::string &ident, i64 tempo, const std::string &key,
                   i64 instr, i64 harm, i64 loud, Track &out);
Profile compute_profile(const Track &track);
Descriptor classify(i64 energy, i64 calmness, i64 happiness, i64 valence, i64 instr);

class Registry {
  public:
    Status add(const Track &track);
    bool has(const std::string &ident) const;
    const Track *get(const std::string &ident) const;
    void put(const Track &track);
    bool remove(const std::string &ident);
    std::size_t live_count() const;
    std::vector<Track> sorted_tracks() const;
    i64 registered_total() const;
    i64 removed_total() const;
    i64 rollback_total() const;
    void note_rollback();

  private:
    std::map<std::string, Track> tracks_;
    i64 registered_total_ = 0;
    i64 removed_total_ = 0;
    i64 rollback_total_ = 0;
};

class JournalLog {
  public:
    explicit JournalLog(std::size_t capacity = JOURNAL_CAP);
    void push(JournalKind kind, const std::string &ident, const Track &snapshot);
    bool pop(JournalEntry &out);
    bool empty() const;
    std::size_t size() const;
    std::size_t dropped() const;

  private:
    std::deque<JournalEntry> entries_;
    std::size_t capacity_ = JOURNAL_CAP;
    std::size_t dropped_ = 0;
};

class OperationEngine {
  public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::vector<std::string> run(const std::string &verb,
                                 const std::vector<std::string> &tokens);

  private:
    std::vector<std::string> do_register(const std::vector<std::string> &tokens);
    std::vector<std::string> do_update(const std::vector<std::string> &tokens);
    std::vector<std::string> do_remove(const std::vector<std::string> &tokens);
    std::vector<std::string> do_rollback(const std::vector<std::string> &tokens);

    Registry &registry_;
    JournalLog &journal_;
};

std::vector<std::string> filter_tracks(const Registry &registry,
                                       const std::vector<std::string> &tokens);
std::vector<std::string> leaderboard(const Registry &registry,
                                     const std::vector<std::string> &tokens);

i64 mean_of(const std::vector<i64> &values);
i64 median_of(const std::vector<i64> &values);
i64 spread_of(const std::vector<i64> &values);
std::vector<std::string> bucket_report(const Registry &registry,
                                       const std::vector<std::string> &tokens);
std::string render_profile(const Profile &profile);

std::vector<std::string> inspect_track(const Registry &registry,
                                       const std::vector<std::string> &tokens);
std::vector<std::string> dispatch(OperationEngine &engine, const Registry &registry,
                                  const std::string &verb,
                                  const std::vector<std::string> &tokens);
int run(std::istream &input, std::ostream &output);

}  // namespace engine

#endif
