#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::op_init(const vector<string> &tokens) {
  track_profile(tokens[1]);
  const i64 grip = parse_unsigned(tokens[2], 0, 1000);
  journal_.record("INIT", registry_.snapshot());
  Session next;
  next.track = tokens[1];
  next.surface_grip = grip;
  next.active = true;
  registry_.set_session(next);
  return {"OK INIT track=" + tokens[1] + " grip=" + to_string(grip)};
}

vector<string> OperationEngine::op_register(const vector<string> &tokens) {
  const string id = require_id(tokens[1]);
  if (!is_class(tokens[2])) {
    throw LexError(Status::BadArg);
  }
  const i64 grip = parse_unsigned(tokens[3], 0, 1000);
  const i64 power = parse_unsigned(tokens[4], 0, 1000);
  const DriftDriver driver = create_driver(id, tokens[2], grip, power);
  journal_.record("REGISTER", registry_.snapshot());
  registry_.add(driver);
  return {"OK REGISTER id=" + id + " class=" + tokens[2] + " grip=" + to_string(grip) +
          " power=" + to_string(power)};
}

vector<string> OperationEngine::op_run(const vector<string> &tokens) {
  const string id = require_id(tokens[1]);
  const i64 sector = parse_unsigned(tokens[2], 1, 5);
  const i64 speed = parse_unsigned(tokens[3], 0, 400);
  const i64 angle = parse_unsigned(tokens[4], 0, 89);
  const i64 taps = parse_unsigned(tokens[5], 0, 9);
  if (!registry_.has_session()) {
    throw LexError(Status::NoSession);
  }
  const Session session = registry_.session();
  DriftDriver &driver = registry_.get(id);
  const RunResult result = score_run(driver, session, sector, speed, angle, taps);
  if (driver.total > kInt64Max - result.score) {
    throw LexError(Status::Overflow);
  }
  journal_.record("RUN", registry_.snapshot());
  driver.runs += 1;
  driver.total += result.score;
  if (result.score > driver.best) {
    driver.best = result.score;
  }
  driver.spins += result.spin ? 1 : 0;
  driver.grade = result.grade;
  return {"OK RUN id=" + id + " track=" + session.track + " sector=" + to_string(sector) +
          " score=" + to_string(result.score) + " grade=" + result.grade +
          " total=" + to_string(driver.total) + " spins=" + to_string(driver.spins)};
}

vector<string> OperationEngine::op_tune(const vector<string> &tokens) {
  const string id = require_id(tokens[1]);
  const i64 grip_delta = parse_integer(tokens[2], -400, 400);
  const i64 power_delta = parse_integer(tokens[3], -400, 400);
  DriftDriver &driver = registry_.get(id);
  const i64 grip = clamp_value(driver.grip + grip_delta, 0, 1000);
  const i64 power = clamp_value(driver.power + power_delta, 0, 1000);
  journal_.record("TUNE", registry_.snapshot());
  driver.grip = grip;
  driver.power = power;
  return {"OK TUNE id=" + id + " grip=" + to_string(grip) + " power=" + to_string(power)};
}

vector<string> OperationEngine::op_inspect(const vector<string> &tokens) {
  const DriftDriver &driver = registry_.get(require_id(tokens[1]));
  return {"DRIVER id=" + driver.id + " class=" + driver.car_class +
          " grip=" + to_string(driver.grip) + " power=" + to_string(driver.power) +
          " runs=" + to_string(driver.runs) + " total=" + to_string(driver.total) +
          " best=" + to_string(driver.best) + " tier=" + tier_for(driver.total) +
          " grade=" + driver.grade + " spins=" + to_string(driver.spins)};
}

vector<string> OperationEngine::op_rollback(const vector<string> &tokens) {
  const i64 steps = parse_unsigned(tokens[1], 1, 256);
  const pair<size_t, Snapshot> outcome = journal_.rollback(steps);
  registry_.restore(outcome.second);
  return {"OK ROLLBACK steps=" + to_string(outcome.first) +
          " runs=" + to_string(registry_.total_runs()) +
          " drivers=" + to_string(registry_.count())};
}

Registry &OperationEngine::registry() {
  return registry_;
}
