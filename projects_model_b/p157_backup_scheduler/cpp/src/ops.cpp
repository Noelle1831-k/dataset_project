#include "common.hpp"

using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry *reg, JournalLog *log)
    : registry(reg), journal(log) {}

Job *OperationEngine::require(const string &id) {
  Job *job = registry->find(id);
  if (job == nullptr) {
    throw ProtocolError("NOT_FOUND");
  }
  return job;
}

vector<string> OperationEngine::register_job(const Pairs &pairs) {
  const string &id = pairs.at("id");
  if (registry->has(id)) {
    throw ProtocolError("DUP_ID");
  }
  Job job = make_job(parse_id(id), pairs.at("src"), pairs.at("dest"), pairs.at("freq"),
                     parse_int(pairs.at("size"), 0, 1000000, "BAD_SIZE"),
                     parse_int(pairs.at("priority"), 0, 100, "BAD_PRIORITY"));
  journal->record("REGISTER", registry->snapshot());
  registry->add(job);
  return {"OK REGISTERED id=" + job.id + " total=" + to_string(registry->size())};
}

vector<string> OperationEngine::update_job(const Pairs &pairs) {
  Job *job = require(pairs.at("id"));
  const string &field = pairs.at("field");
  const string &raw = pairs.at("value");
  bool numeric = false;
  i64 number = 0;
  string text;
  if (field == "priority") {
    number = parse_int(raw, 0, 100, "BAD_PRIORITY");
    numeric = true;
  } else if (field == "size") {
    number = parse_int(raw, 0, 1000000, "BAD_SIZE");
    numeric = true;
  } else if (field == "freq") {
    check_freq(raw);
    text = raw;
  } else if (field == "dest") {
    text = raw;
  } else {
    throw ProtocolError("BAD_FIELD");
  }
  journal->record("UPDATE", registry->snapshot());
  if (field == "priority") {
    job->priority = number;
  } else if (field == "size") {
    job->size = number;
  } else if (field == "freq") {
    job->freq = text;
  } else {
    job->dest = text;
  }
  string shown = numeric ? to_string(number) : text;
  return {"OK UPDATED id=" + job->id + " field=" + field + " value=" + shown};
}

vector<string> OperationEngine::remove_job(const Pairs &pairs) {
  Job *job = require(pairs.at("id"));
  string id = job->id;
  journal->record("REMOVE", registry->snapshot());
  registry->remove(id);
  return {"OK REMOVED id=" + id + " total=" + to_string(registry->size())};
}

vector<string> OperationEngine::run_job(const Pairs &pairs) {
  Job *job = require(pairs.at("id"));
  const string &result = pairs.at("result");
  if (result != "ok" && result != "fail") {
    throw ProtocolError("BAD_RESULT");
  }
  i64 amount = parse_int(pairs.at("bytes"), 0, 1000000000, "BAD_BYTES");
  journal->record("RUN", registry->snapshot());
  job->runs += 1;
  job->last = result;
  if (result == "ok") {
    job->bytes += amount;
    settle_success(*job);
  } else {
    bump_failure(*job);
  }
  return {"OK RAN id=" + job->id + " result=" + result + " status=" + job->status +
          " runs=" + to_string(job->runs) + " failures=" + to_string(job->failures) +
          " bytes=" + to_string(job->bytes)};
}

vector<string> OperationEngine::rollback_job(const Pairs &pairs) {
  i64 steps = parse_int(pairs.at("steps"), 1, 100, "BAD_STEPS");
  if (journal->depth() == 0) {
    throw ProtocolError("NO_HISTORY");
  }
  if (steps > journal->depth()) {
    throw ProtocolError("BAD_STEPS");
  }
  vector<Job> rows = journal->replay(steps);
  registry->restore(rows);
  return {"OK ROLLBACK steps=" + to_string(steps) + " restored=" + to_string(registry->size())};
}

}  // namespace engine
