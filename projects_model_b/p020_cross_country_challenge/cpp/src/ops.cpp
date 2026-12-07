#include "common.hpp"

namespace engine {

namespace {
const i64 kMaxDelta = 50;
}  // namespace

OperationEngine::OperationEngine(Registry& repo, Journal& journal)
    : repo_(repo), journal_(journal) {}

Lines OperationEngine::apply_register(const Line& line) {
  Status arity = check_arity(line, 5);
  if (arity != Status::Ok) {
    return {status_text(arity)};
  }
  const std::string& vid = line.args[0];
  std::string cls = lower(line.args[1]);
  if (!valid_id(vid)) {
    return {status_text(Status::BadArg)};
  }
  if (repo_.at_limit()) {
    return {status_text(Status::Limit)};
  }
  if (repo_.find(vid) != nullptr) {
    return {status_text(Status::Dup)};
  }
  i64 power = 0;
  i64 grip = 0;
  i64 durability = 0;
  if (!parse_int(line.args[2], 0, 100, power)) {
    return {status_text(Status::BadArg)};
  }
  if (!parse_int(line.args[3], 0, 100, grip)) {
    return {status_text(Status::BadArg)};
  }
  if (!parse_int(line.args[4], 0, 100, durability)) {
    return {status_text(Status::BadArg)};
  }
  Vehicle vehicle;
  if (!build_vehicle(vid, cls, static_cast<int>(power), static_cast<int>(grip),
                     static_cast<int>(durability), vehicle)) {
    return {status_text(Status::BadArg)};
  }
  journal_.record("REGISTER", repo_.snapshot());
  repo_.add(vehicle);
  std::ostringstream out;
  out << "OK REGISTER vid=" << vid << " class=" << cls << " power=" << power
      << " grip=" << grip << " durability=" << durability;
  return {out.str()};
}

Lines OperationEngine::apply_tune(const Line& line) {
  Status arity = check_arity(line, 3);
  if (arity != Status::Ok) {
    return {status_text(arity)};
  }
  const std::string& vid = line.args[0];
  const Vehicle* vehicle = repo_.find(vid);
  if (vehicle == nullptr) {
    return {status_text(Status::NotFound)};
  }
  i64 dp = 0;
  i64 dg = 0;
  if (!parse_int(line.args[1], -kMaxDelta, kMaxDelta, dp)) {
    return {status_text(Status::BadArg)};
  }
  if (!parse_int(line.args[2], -kMaxDelta, kMaxDelta, dg)) {
    return {status_text(Status::BadArg)};
  }
  int power = clamp_attr(vehicle->power + static_cast<int>(dp));
  int grip = clamp_attr(vehicle->grip + static_cast<int>(dg));
  journal_.record("TUNE", repo_.snapshot());
  repo_.retune(vid, power, grip);
  std::ostringstream out;
  out << "OK TUNE vid=" << vid << " power=" << power << " grip=" << grip;
  return {out.str()};
}

Lines OperationEngine::apply_run(const Line& line) {
  Status arity = check_arity(line, 2);
  if (arity != Status::Ok) {
    return {status_text(arity)};
  }
  const std::string& vid = line.args[0];
  std::string stage = lower(line.args[1]);
  const Vehicle* vehicle = repo_.find(vid);
  if (vehicle == nullptr) {
    return {status_text(Status::NotFound)};
  }
  if (repo_.result_limit()) {
    return {status_text(Status::Limit)};
  }
  i64 time = race_time(*vehicle, stage);
  if (time < 0) {
    return {status_text(Status::BadArg)};
  }
  i64 previous = 0;
  bool has_previous = repo_.best_time(vid, stage, previous);
  bool improved = !has_previous || time < previous;
  journal_.record("RUN", repo_.snapshot());
  repo_.add_result(vid, stage, time);
  std::ostringstream out;
  out << "OK RUN vid=" << vid << " stage=" << stage << " time=" << time
      << " best=" << (improved ? 1 : 0);
  return {out.str()};
}

Lines OperationEngine::apply_rollback(const Line& line) {
  Status arity = check_arity(line, 1);
  if (arity != Status::Ok) {
    return {status_text(arity)};
  }
  i64 count = 0;
  if (!parse_int(line.args[0], 1, 1000, count)) {
    return {status_text(Status::BadArg)};
  }
  bool empty = false;
  int reverted = journal_.revert(repo_, count, empty);
  if (empty) {
    return {status_text(Status::Empty)};
  }
  std::ostringstream out;
  out << "OK ROLLBACK reverted=" << reverted << " journal=" << journal_.size();
  return {out.str()};
}

}  // namespace engine
