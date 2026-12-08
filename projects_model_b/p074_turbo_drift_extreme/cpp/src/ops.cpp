#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
Response makeFailure(Status status, const string& code) {
  Response response(status);
  response.lines.push_back("ERR " + code);
  return response;
}

Response makeSuccess(vector<string> lines) {
  Response response(Status::Ok);
  response.lines = std::move(lines);
  return response;
}

string resolveIdent(const FieldMap& fields) {
  const string* raw = fields.find("id");
  if (raw == nullptr || !lexer::isIdent(*raw)) throw LexError("bad identifier");
  string ident = *raw;
  for (char& ch : ident) {
    if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
  }
  return ident;
}

void decodeAttrs(const FieldMap& fields, i64& grip, i64& power, i64& style) {
  grip = lexer::parseInteger(fields, "grip", 0, 100);
  power = lexer::parseInteger(fields, "power", 0, 100);
  style = lexer::parseInteger(fields, "style", 0, 100);
}
}  // namespace

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

Response OperationEngine::registerDriver(const FieldMap& fields) {
  lexer::requireKeys(fields, {"id", "car", "grip", "power", "style"});
  string ident = resolveIdent(fields);
  string car;
  const string* rawCar = fields.find("car");
  if (rawCar == nullptr || !domain::normalizeCar(*rawCar, car)) {
    throw LexError("bad car");
  }
  i64 grip = 0;
  i64 power = 0;
  i64 style = 0;
  decodeAttrs(fields, grip, power, style);
  if (registry_.has(ident)) return makeFailure(Status::BadArg, "EXISTS");
  journal_.record("REGISTER", ident, nullptr);
  registry_.add(domain::buildDriver(ident, car, grip, power, style));
  return makeSuccess({"OK REGISTER " + ident});
}

Response OperationEngine::tune(const FieldMap& fields) {
  lexer::requireKeys(fields, {"id", "grip", "power", "style"});
  string ident = resolveIdent(fields);
  Driver* driver = registry_.find(ident);
  if (driver == nullptr) return makeFailure(Status::NotFound, "NOT_FOUND");
  i64 grip = 0;
  i64 power = 0;
  i64 style = 0;
  decodeAttrs(fields, grip, power, style);
  journal_.record("TUNE", ident, driver);
  driver->grip = grip;
  driver->power = power;
  driver->style = style;
  return makeSuccess({"OK TUNE " + ident + " grip=" + to_string(grip) +
                      " power=" + to_string(power) + " style=" + to_string(style)});
}

Response OperationEngine::run(const FieldMap& fields) {
  lexer::requireKeys(fields,
                     {"id", "track", "entry", "angle", "combo", "clean"});
  string ident = resolveIdent(fields);
  Driver* driver = registry_.find(ident);
  if (driver == nullptr) return makeFailure(Status::NotFound, "NOT_FOUND");
  const string* rawTrack = fields.find("track");
  string track;
  if (rawTrack == nullptr || !domain::normalizeTrack(*rawTrack, track)) {
    throw LexError("bad track");
  }
  i64 entry = lexer::parseInteger(fields, "entry", 10, 200);
  i64 angle = lexer::parseInteger(fields, "angle", 5, 90);
  i64 combo = lexer::parseInteger(fields, "combo", 0, 10);
  i64 clean = lexer::parseInteger(fields, "clean", 0, 1);
  i64 points = domain::scoreRun(*driver, track, entry, angle, combo, clean);
  journal_.record("RUN", ident, driver);
  domain::applyRun(*driver, points);
  return makeSuccess({"OK RUN " + ident + " score=" + to_string(points) +
                      " best=" + to_string(driver->best) +
                      " runs=" + to_string(driver->runs)});
}

Response OperationEngine::undo() {
  JournalEntry entry;
  if (!journal_.pop(entry)) return makeFailure(Status::Empty, "EMPTY");
  if (entry.existed) {
    registry_.restore(entry.before);
  } else {
    registry_.remove(entry.id);
  }
  return makeSuccess({"OK UNDO " + entry.kind + " " + entry.id});
}
