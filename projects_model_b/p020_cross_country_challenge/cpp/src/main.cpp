#include "common.hpp"

namespace engine {

namespace {
const i64 kBoardMax = 20;
const i64 kFilterMaxTime = 1000000;
}  // namespace

class Session {
 public:
  Session() : engine_(repo_, journal_) {}

  Lines dispatch(const Line& line, bool& stop) {
    stop = false;
    const std::string& verb = line.verb;
    if (verb == "EXIT" || verb == "QUIT") {
      stop = true;
      return {};
    }
    if (verb == "REGISTER") {
      return engine_.apply_register(line);
    }
    if (verb == "TUNE") {
      return engine_.apply_tune(line);
    }
    if (verb == "RUN") {
      return engine_.apply_run(line);
    }
    if (verb == "ROLLBACK") {
      return engine_.apply_rollback(line);
    }
    if (verb == "STATE") {
      return state(line);
    }
    if (verb == "BOARD") {
      return board(line);
    }
    if (verb == "FILTER") {
      return filter(line);
    }
    if (verb == "REPORT") {
      return report(line);
    }
    return {status_text(Status::Syntax)};
  }

 private:
  Lines state(const Line& line) {
    Status arity = check_arity(line, 1);
    if (arity != Status::Ok) {
      return {status_text(arity)};
    }
    const Vehicle* vehicle = repo_.find(line.args[0]);
    if (vehicle == nullptr) {
      return {status_text(Status::NotFound)};
    }
    Lines out = {render_vehicle(*vehicle)};
    for (const std::string& stage : repo_.rig_stages(line.args[0])) {
      i64 best = 0;
      repo_.best_time(line.args[0], stage, best);
      std::ostringstream row;
      row << "BEST stage=" << stage << " time=" << best;
      out.push_back(row.str());
    }
    std::vector<const RunRecord*> runs = scan_rig(repo_.results, line.args[0]);
    i64 best = runs.empty() ? 0 : runs.front()->time;
    std::ostringstream total;
    total << "TOTAL races=" << runs.size() << " best_time=" << best;
    out.push_back(total.str());
    return out;
  }

  Lines board(const Line& line) {
    Status arity = check_arity(line, 2);
    if (arity != Status::Ok) {
      return {status_text(arity)};
    }
    std::string stage = lower(line.args[0]);
    if (!known_stage(stage)) {
      return {status_text(Status::BadArg)};
    }
    i64 limit = 0;
    if (!parse_int(line.args[1], 1, kBoardMax, limit)) {
      return {status_text(Status::BadArg)};
    }
    std::vector<const RunRecord*> ranks = leaderboard(repo_.results, stage, limit);
    Lines out;
    std::ostringstream head;
    head << "BOARD stage=" << stage << " k=" << limit;
    out.push_back(head.str());
    for (std::size_t i = 0; i < ranks.size(); ++i) {
      std::ostringstream row;
      row << "RANK " << (i + 1) << " vid=" << ranks[i]->vid
          << " time=" << ranks[i]->time;
      out.push_back(row.str());
    }
    std::ostringstream tail;
    tail << "BOARD END n=" << ranks.size();
    out.push_back(tail.str());
    return out;
  }

  Lines filter(const Line& line) {
    Status arity = check_arity(line, 2);
    if (arity != Status::Ok) {
      return {status_text(arity)};
    }
    std::string cls = lower(line.args[0]);
    if (cls != "all" && !known_class(cls)) {
      return {status_text(Status::BadArg)};
    }
    i64 ceiling = 0;
    if (!parse_int(line.args[1], 0, kFilterMaxTime, ceiling)) {
      return {status_text(Status::BadArg)};
    }
    std::vector<const RunRecord*> hits =
        filter_results(repo_.results, repo_.vehicles, cls, ceiling);
    Lines out;
    std::ostringstream head;
    head << "FILTER class=" << cls << " max_time=" << ceiling;
    out.push_back(head.str());
    for (const RunRecord* record : hits) {
      std::ostringstream row;
      row << "HIT vid=" << record->vid << " stage=" << record->stage
          << " time=" << record->time;
      out.push_back(row.str());
    }
    std::ostringstream tail;
    tail << "FILTER END n=" << hits.size();
    out.push_back(tail.str());
    return out;
  }

  Lines report(const Line& line) {
    Status arity = check_arity(line, 0);
    if (arity != Status::Ok) {
      return {status_text(arity)};
    }
    Stats stats;
    if (!summarize(repo_.results, stats)) {
      return {status_text(Status::Empty)};
    }
    Lines out = {render_stats(stats, repo_.size())};
    for (const RunRecord* record : best_by_stage(repo_.results)) {
      std::ostringstream row;
      row << "BEST stage=" << record->stage << " vid=" << record->vid
          << " time=" << record->time;
      out.push_back(row.str());
    }
    return out;
  }

  Registry repo_;
  Journal journal_;
  OperationEngine engine_;
};

}  // namespace engine

int main() {
  using namespace engine;
  Session session;
  std::string raw;
  while (std::getline(std::cin, raw)) {
    Line line;
    if (!parse_line(raw, line)) {
      continue;
    }
    bool stop = false;
    Lines lines = session.dispatch(line, stop);
    for (const std::string& text : lines) {
      std::cout << text << '\n';
    }
    if (stop) {
      break;
    }
  }
  std::cout.flush();
  return 0;
}
