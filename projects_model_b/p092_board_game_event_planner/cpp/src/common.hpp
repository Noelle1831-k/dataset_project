#pragma once

#include <cstddef>
#include <cstdint>
#include <iosfwd>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok,
    BadSyntax,
    BadArg,
    UnknownCommand,
    NotFound,
    Duplicate,
    Capacity,
    DuplicatePlayer,
    PlayerRange,
    Duration,
    GamePlanned,
    MissingAttendee,
    NoPlan
};

const char *statusCode(Status status);

class ProtocolFault {
  public:
    Status status;
    explicit ProtocolFault(Status value) : status(value) {}
};

struct Plan {
    i64 seq;
    std::string gameId;
    i64 players;
    i64 minutes;
    i64 complexity;
};

struct Game {
    std::string id;
    std::string name;
    i64 minPlayers;
    i64 maxPlayers;
    i64 minutes;
    i64 complexity;
};

struct Event {
    std::string id;
    std::string name;
    i64 day;
    i64 duration;
    i64 capacity;
    std::vector<std::string> attendees;
    std::vector<Plan> plans;
};

struct LexedCommand {
    std::string name;
    std::map<std::string, std::string> fields;
};

std::vector<std::string> lexSplit(const std::string &line);
LexedCommand lexDecode(const std::vector<std::string> &tokens);
void lexRequireFields(const std::map<std::string, std::string> &fields,
                      const std::vector<std::string> &required,
                      const std::vector<std::string> &optional = {});
i64 lexInt(const std::string &token, i64 low, i64 high);
std::string lexWord(const std::string &token);

Event domMakeEvent(const std::map<std::string, std::string> &fields);
Game domMakeGame(const std::map<std::string, std::string> &fields);
void domAddAttendee(Event &event, const std::string &player);
void domRemoveAttendee(Event &event, const std::string &player);
i64 domValidatePlan(const Event &event, const Game &game);

class Repository {
  public:
    void addEvent(const Event &event);
    void addGame(const Game &game);
    Event &event(const std::string &eventId);
    Game &game(const std::string &gameId);
    i64 nextSequence();
    const std::unordered_map<std::string, Game> &games() const;

  private:
    std::unordered_map<std::string, Event> events_;
    std::unordered_map<std::string, Game> games_;
    i64 sequence_ = 0;
};

class JournalLog {
  public:
    void recordPlan(const std::string &eventId, const Plan &plan);
    void dropPlan(const std::string &eventId, i64 seq);
    bool undoPlan(const std::string &eventId, Plan &result);
    std::size_t depth(const std::string &eventId) const;

  private:
    std::unordered_map<std::string, std::vector<Plan>> stacks_;
};

class OperationEngine {
  public:
    OperationEngine(Repository &repository, JournalLog &journal);
    std::vector<std::string> createEvent(
        const std::map<std::string, std::string> &fields);
    std::vector<std::string> createGame(
        const std::map<std::string, std::string> &fields);
    std::vector<std::string> join(
        const std::map<std::string, std::string> &fields);
    std::vector<std::string> plan(
        const std::map<std::string, std::string> &fields);
    std::vector<std::string> cancel(
        const std::map<std::string, std::string> &fields);
    std::vector<std::string> undo(
        const std::map<std::string, std::string> &fields);

  private:
    Repository &repository_;
    JournalLog &journal_;
};

class SearchEngine {
  public:
    std::vector<Game> eligibleGames(const Repository &repository,
                                    const Event &event, i64 maxComplexity,
                                    i64 maxMinutes) const;
    std::vector<Plan> topSessions(const Event &event, std::size_t limit = 3) const;
    std::vector<std::string> renderRecommendations(
        const std::string &eventId, const std::vector<Game> &games) const;
    std::vector<std::string> renderTop(const std::string &eventId,
                                       const std::vector<Plan> &plans) const;
};

struct Summary {
    i64 attendees;
    i64 capacity;
    i64 plans;
    i64 totalMinutes;
    i64 complexityBp;
    i64 medianMinutes;
};

Summary metEvaluate(const Event &event);
std::vector<std::string> metRenderSummary(const Event &event,
                                          const Summary &summary);

int runCli(std::istream &input, std::ostream &output);
}  // namespace engine
