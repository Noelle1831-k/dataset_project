#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

i64 OperationEngine::alerts() const {
  return alerts_;
}

void OperationEngine::setAlerts(i64 value) {
  alerts_ = value;
}

Registry &OperationEngine::registry() {
  return registry_;
}

JournalLog &OperationEngine::journal() {
  return journal_;
}

std::vector<std::string> OperationEngine::registerEnvelope(const std::string &ident,
                                                           const std::string &limitToken) {
  if (!isIdentifier(ident)) {
    return {errBadArg("id")};
  }
  LexResult decoded = decodeInt(limitToken, MIN_LIMIT, MAX_LIMIT);
  if (decoded.code != Status::Ok) {
    return {errBadArg("limit")};
  }
  if (registry_.has(ident)) {
    return {errDupId(ident)};
  }
  journal_.record(registry_.items(), alerts_);
  Envelope env;
  env.ident = ident;
  env.limit = decoded.value;
  registry_.add(env);
  return {"OK REGISTER id=" + ident + " limit=" + std::to_string(decoded.value) + " spent=0"};
}

std::vector<std::string> OperationEngine::spend(const std::string &ident,
                                                const std::string &amountToken) {
  if (!isIdentifier(ident)) {
    return {errBadArg("id")};
  }
  LexResult decoded = decodeInt(amountToken, MIN_AMOUNT, MAX_AMOUNT);
  if (decoded.code != Status::Ok) {
    return {errBadArg("amount")};
  }
  Envelope *env = registry_.get(ident);
  if (env == nullptr) {
    return {errNoId(ident)};
  }
  bool wasOver = env->spent > env->limit;
  journal_.record(registry_.items(), alerts_);
  env->spent += decoded.value;
  std::vector<std::string> lines;
  lines.push_back("OK SPEND id=" + ident + " amount=" + std::to_string(decoded.value) +
                  " spent=" + std::to_string(env->spent) +
                  " remaining=" + std::to_string(remainingOf(*env)) +
                  " util=" + std::to_string(utilBps(*env)) +
                  " status=" + statusOf(*env));
  if (!wasOver && env->spent > env->limit) {
    alerts_ += 1;
    lines.push_back("ALERT over id=" + ident + " over_by=" +
                    std::to_string(env->spent - env->limit));
  }
  return lines;
}

std::vector<std::string> OperationEngine::adjust(const std::string &ident,
                                                 const std::string &deltaToken) {
  if (!isIdentifier(ident)) {
    return {errBadArg("id")};
  }
  LexResult decoded = decodeInt(deltaToken, -MAX_LIMIT, MAX_LIMIT);
  if (decoded.code != Status::Ok) {
    return {errBadArg("delta")};
  }
  Envelope *env = registry_.get(ident);
  if (env == nullptr) {
    return {errNoId(ident)};
  }
  i64 newLimit = env->limit + decoded.value;
  if (newLimit < MIN_LIMIT || newLimit > MAX_LIMIT) {
    return {errBadArg("limit")};
  }
  if (newLimit < env->spent) {
    return {"ERR BUDGET_BELOW_SPEND " + ident};
  }
  journal_.record(registry_.items(), alerts_);
  env->limit = newLimit;
  return {"OK ADJUST id=" + ident + " limit=" + std::to_string(newLimit) +
          " delta=" + std::to_string(decoded.value) +
          " util=" + std::to_string(utilBps(*env)) + " status=" + statusOf(*env)};
}

std::vector<std::string> OperationEngine::removeEnvelope(const std::string &ident) {
  if (!isIdentifier(ident)) {
    return {errBadArg("id")};
  }
  const Envelope *env = registry_.find(ident);
  if (env == nullptr) {
    return {errNoId(ident)};
  }
  i64 limit = env->limit;
  i64 spent = env->spent;
  journal_.record(registry_.items(), alerts_);
  registry_.drop(ident);
  return {"OK REMOVE id=" + ident + " limit=" + std::to_string(limit) +
          " spent=" + std::to_string(spent)};
}

}  // namespace engine
