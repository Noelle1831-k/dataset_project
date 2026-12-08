#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> kRegisterKeys = {"id", "channel", "severity", "confidence", "bytes"};
const vector<string> kUpdateKeys = {"id", "severity", "confidence", "bytes"};
const vector<string> kContainKeys = {"id", "mode"};
const vector<string> kFilterKeys = {"channel", "status", "min_score", "max_score", "sort", "limit"};
const vector<string> kInspectKeys = {"id"};
const vector<string> kRollbackKeys = {"steps"};
const vector<string> kReportKeys = {"channel"};

const string* field_value(const vector<Field>& fields, const string& key) {
  for (const Field& field : fields) {
    if (field.key == key) {
      return &field.value;
    }
  }
  return nullptr;
}

Status guard_fields(const vector<string>& allowed, const vector<Field>& fields) {
  for (const Field& field : fields) {
    if (find(allowed.begin(), allowed.end(), field.key) == allowed.end()) {
      return Status::UnknownField;
    }
  }
  return Status::Ok;
}

Reply fail(Status status) {
  Reply reply;
  reply.ok = false;
  reply.lines.push_back(lex_error(status));
  return reply;
}

Reply single(const string& line) {
  Reply reply;
  reply.lines.push_back(line);
  return reply;
}

Status read_id(const vector<Field>& fields, string& out) {
  const string* raw = field_value(fields, "id");
  if (raw == nullptr) {
    return Status::MissingField;
  }
  return lex_id(*raw, out);
}

Status read_int_field(const vector<Field>& fields, const string& key, i64 low, i64 high,
                      i64& out) {
  const string* raw = field_value(fields, key);
  if (raw == nullptr) {
    return Status::MissingField;
  }
  return lex_int(*raw, low, high, out);
}

Status read_enum_field(const vector<Field>& fields, const string& key,
                       const vector<string>& allowed, string& out) {
  const string* raw = field_value(fields, key);
  if (raw == nullptr) {
    return Status::MissingField;
  }
  return lex_enum(*raw, allowed, out);
}

}  // namespace

OperationEngine::OperationEngine() = default;

Reply OperationEngine::handle(const string& command, const vector<Field>& fields) {
  if (command == "REGISTER") {
    return create(fields);
  }
  if (command == "UPDATE") {
    return update(fields);
  }
  if (command == "CONTAIN") {
    return contain(fields);
  }
  if (command == "FILTER") {
    return filter_rows(fields);
  }
  if (command == "INSPECT") {
    return inspect(fields);
  }
  if (command == "ROLLBACK") {
    return rollback(fields);
  }
  if (command == "REPORT") {
    return report(fields);
  }
  return fail(Status::UnknownCommand);
}

Reply OperationEngine::create(const vector<Field>& fields) {
  Status guard = guard_fields(kRegisterKeys, fields);
  if (guard != Status::Ok) {
    return fail(guard);
  }
  string ident;
  Status status = read_id(fields, ident);
  if (status != Status::Ok) {
    return fail(status);
  }
  if (registry_.has(ident)) {
    return fail(Status::Duplicate);
  }
  string channel;
  status = read_enum_field(fields, "channel", kChannels, channel);
  if (status != Status::Ok) {
    return fail(status);
  }
  i64 severity = 0;
  status = read_int_field(fields, "severity", 0, kSeverityMax, severity);
  if (status != Status::Ok) {
    return fail(status);
  }
  i64 confidence = 0;
  status = read_int_field(fields, "confidence", 0, kConfidenceMax, confidence);
  if (status != Status::Ok) {
    return fail(status);
  }
  i64 nbytes = 0;
  const string* raw_bytes = field_value(fields, "bytes");
  if (raw_bytes != nullptr && lex_int(*raw_bytes, 0, kBytesMax, nbytes) != Status::Ok) {
    return fail(Status::BadArg);
  }
  Entity entity;
  status = dom_make(ident, channel, severity, confidence, nbytes, entity);
  if (status != Status::Ok) {
    return fail(status);
  }
  i64 score = entity.score();
  int auto_flag = 0;
  dom_auto(score, entity.status, auto_flag);
  journal_.record(registry_.snapshot());
  registry_.add(entity);
  if (auto_flag == 1) {
    registry_.note_auto_block();
  }
  return single("OK REGISTER id=" + entity.ident + " score=" + to_string(score) +
                " status=" + entity.status + " auto=" + to_string(auto_flag));
}

Reply OperationEngine::update(const vector<Field>& fields) {
  Status guard = guard_fields(kUpdateKeys, fields);
  if (guard != Status::Ok) {
    return fail(guard);
  }
  string ident;
  Status status = read_id(fields, ident);
  if (status != Status::Ok) {
    return fail(status);
  }
  Entity* entity = registry_.get(ident);
  if (entity == nullptr) {
    return fail(Status::NotFound);
  }
  const bool has_severity = field_value(fields, "severity") != nullptr;
  const bool has_confidence = field_value(fields, "confidence") != nullptr;
  const bool has_bytes = field_value(fields, "bytes") != nullptr;
  if (!has_severity && !has_confidence && !has_bytes) {
    return fail(Status::MissingField);
  }
  i64 severity = entity->severity;
  i64 confidence = entity->confidence;
  i64 nbytes = entity->nbytes;
  if (has_severity && lex_int(*field_value(fields, "severity"), 0, kSeverityMax, severity) != Status::Ok) {
    return fail(Status::BadArg);
  }
  if (has_confidence &&
      lex_int(*field_value(fields, "confidence"), 0, kConfidenceMax, confidence) != Status::Ok) {
    return fail(Status::BadArg);
  }
  if (has_bytes && lex_int(*field_value(fields, "bytes"), 0, kBytesMax, nbytes) != Status::Ok) {
    return fail(Status::BadArg);
  }
  journal_.record(registry_.snapshot());
  entity->severity = severity;
  entity->confidence = confidence;
  entity->nbytes = nbytes;
  i64 score = entity->score();
  int auto_flag = 0;
  dom_auto(score, entity->status, auto_flag);
  registry_.note_update();
  if (auto_flag == 1) {
    registry_.note_auto_block();
  }
  return single("OK UPDATE id=" + entity->ident + " score=" + to_string(score) +
                " status=" + entity->status + " auto=" + to_string(auto_flag));
}

Reply OperationEngine::contain(const vector<Field>& fields) {
  Status guard = guard_fields(kContainKeys, fields);
  if (guard != Status::Ok) {
    return fail(guard);
  }
  string ident;
  Status status = read_id(fields, ident);
  if (status != Status::Ok) {
    return fail(status);
  }
  Entity* entity = registry_.get(ident);
  if (entity == nullptr) {
    return fail(Status::NotFound);
  }
  string mode;
  status = read_enum_field(fields, "mode", kModes, mode);
  if (status != Status::Ok) {
    return fail(status);
  }
  string wanted = dom_target(mode);
  i64 score = entity->score();
  if (score < dom_floor(wanted)) {
    return fail(Status::Policy);
  }
  if (entity->status == wanted) {
    return fail(Status::Conflict);
  }
  journal_.record(registry_.snapshot());
  entity->status = wanted;
  return single("OK CONTAIN id=" + entity->ident + " status=" + wanted +
                " score=" + to_string(score));
}

Reply OperationEngine::inspect(const vector<Field>& fields) {
  Status guard = guard_fields(kInspectKeys, fields);
  if (guard != Status::Ok) {
    return fail(guard);
  }
  string ident;
  Status status = read_id(fields, ident);
  if (status != Status::Ok) {
    return fail(status);
  }
  Entity* entity = registry_.get(ident);
  if (entity == nullptr) {
    return fail(Status::NotFound);
  }
  return single("OK INSPECT id=" + entity->ident + " channel=" + entity->channel +
                " severity=" + to_string(entity->severity) +
                " confidence=" + to_string(entity->confidence) +
                " score=" + to_string(entity->score()) +
                " status=" + entity->status + " bytes=" + to_string(entity->nbytes));
}

Reply OperationEngine::rollback(const vector<Field>& fields) {
  Status guard = guard_fields(kRollbackKeys, fields);
  if (guard != Status::Ok) {
    return fail(guard);
  }
  i64 steps = 0;
  Status status = read_int_field(fields, "steps", 1, 64, steps);
  if (status != Status::Ok) {
    return fail(status);
  }
  vector<EntityRow> target;
  if (!journal_.rollback(steps, target)) {
    return fail(Status::NoHistory);
  }
  registry_.restore(target);
  return single("OK ROLLBACK steps=" + to_string(steps) +
                " entities=" + to_string(static_cast<i64>(registry_.size())));
}

Reply OperationEngine::filter_rows(const vector<Field>& fields) {
  Status guard = guard_fields(kFilterKeys, fields);
  if (guard != Status::Ok) {
    return fail(guard);
  }
  Criteria crit;
  string token;
  const string* raw = field_value(fields, "channel");
  if (raw != nullptr) {
    if (lex_enum(*raw, kChannels, token) != Status::Ok) {
      return fail(Status::BadArg);
    }
    crit.has_channel = true;
    crit.channel = token;
  }
  raw = field_value(fields, "status");
  if (raw != nullptr) {
    if (lex_enum(*raw, kStatuses, token) != Status::Ok) {
      return fail(Status::BadArg);
    }
    crit.has_status = true;
    crit.status = token;
  }
  if (field_value(fields, "min_score") != nullptr &&
      lex_int(*field_value(fields, "min_score"), 0, 100, crit.min_score) != Status::Ok) {
    return fail(Status::BadArg);
  }
  if (field_value(fields, "max_score") != nullptr &&
      lex_int(*field_value(fields, "max_score"), 0, 100, crit.max_score) != Status::Ok) {
    return fail(Status::BadArg);
  }
  if (crit.min_score > crit.max_score) {
    return fail(Status::BadArg);
  }
  string mode = "score";
  raw = field_value(fields, "sort");
  if (raw != nullptr) {
    if (lex_enum(*raw, kSorts, token) != Status::Ok) {
      return fail(Status::BadArg);
    }
    mode = lex_lower(token);
  }
  i64 limit = 0;
  if (field_value(fields, "limit") != nullptr &&
      lex_int(*field_value(fields, "limit"), 0, 1000, limit) != Status::Ok) {
    return fail(Status::BadArg);
  }
  vector<Entity*> rows = srch_select(registry_.entities(), crit, mode, limit);
  Reply reply;
  reply.lines.push_back("OK FILTER count=" + to_string(static_cast<i64>(rows.size())));
  for (const Entity* entity : rows) {
    reply.lines.push_back("ROW id=" + entity->ident + " channel=" + entity->channel +
                          " score=" + to_string(entity->score()) +
                          " status=" + entity->status + " bytes=" + to_string(entity->nbytes));
  }
  return reply;
}

Reply OperationEngine::report(const vector<Field>& fields) {
  Status guard = guard_fields(kReportKeys, fields);
  if (guard != Status::Ok) {
    return fail(guard);
  }
  string scope = "ALL";
  const string* raw = field_value(fields, "channel");
  if (raw != nullptr) {
    if (lex_enum(*raw, kChannels, scope) != Status::Ok) {
      return fail(Status::BadArg);
    }
  }
  vector<Entity*> rows;
  for (Entity* entity : registry_.entities()) {
    if (scope == "ALL" || entity->channel == scope) {
      rows.push_back(entity);
    }
  }
  return single(met_report(rows, scope));
}

}  // namespace engine
