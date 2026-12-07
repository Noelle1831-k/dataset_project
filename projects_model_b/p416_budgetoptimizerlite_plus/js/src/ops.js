// Stateful budget operations, argument policy, and report dispatch.
const { KINDS, createPlan, createTransaction } = require("./domain");
const {
  MAX_MONEY,
  ProtocolError,
  requireFields,
  decodeInt,
  decodeId,
  decodeCategory,
  decodeEnum,
} = require("./lexer");
const { reportLines } = require("./metrics");
const { rankLines } = require("./search");

function createOperationEngine(repository, journal) {
  function lookup(planId) {
    const plan = repository.get(planId);
    if (plan === undefined) throw new ProtocolError("E_NOT_FOUND", "plan");
    return plan;
  }

  function register(fields) {
    requireFields(fields, ["id", "income", "goal"]);
    const planId = decodeId(fields);
    const income = decodeInt(fields, "income", 0, MAX_MONEY);
    const goal = decodeInt(fields, "goal", 0, MAX_MONEY);
    if (repository.get(planId) !== undefined) throw new ProtocolError("E_DUP", "plan");
    journal.capture(repository.snapshot(), "REGISTER");
    repository.add(createPlan(planId, income, goal));
    return [`OK REGISTER id=${planId} income=${income} goal=${goal}`];
  }

  function record(fields) {
    requireFields(fields, ["id", "kind", "category", "amount"]);
    const planId = decodeId(fields);
    const kind = decodeEnum(fields, "kind", KINDS);
    const category = decodeCategory(fields);
    const amount = decodeInt(fields, "amount", 1, MAX_MONEY);
    const plan = lookup(planId);
    journal.capture(repository.snapshot(), "RECORD");
    plan.records.push(createTransaction(kind, category, amount));
    const seq = repository.takeSequence();
    return [`OK RECORD id=${planId} seq=${seq} kind=${kind} category=${category} amount=${amount}`];
  }

  function update(fields) {
    requireFields(fields, ["id"], ["income", "goal"]);
    if (!("income" in fields) && !("goal" in fields)) {
      throw new ProtocolError("E_ARG", "update field");
    }
    const planId = decodeId(fields);
    const plan = lookup(planId);
    const income = decodeInt(fields, "income", 0, MAX_MONEY, plan.income);
    const goal = decodeInt(fields, "goal", 0, MAX_MONEY, plan.goal);
    journal.capture(repository.snapshot(), "UPDATE");
    plan.income = income;
    plan.goal = goal;
    return [`OK UPDATE id=${planId} income=${income} goal=${goal}`];
  }

  function remove(fields) {
    requireFields(fields, ["id"]);
    const planId = decodeId(fields);
    lookup(planId);
    journal.capture(repository.snapshot(), "REMOVE");
    repository.remove(planId);
    return [`OK REMOVE id=${planId}`];
  }

  function report(fields) {
    requireFields(fields, ["id"]);
    const planId = decodeId(fields);
    return reportLines(lookup(planId));
  }

  function rank(fields) {
    return rankLines(repository, fields);
  }

  function rollback(fields) {
    requireFields(fields, [], ["steps"]);
    const steps = decodeInt(fields, "steps", 1, 20, 1);
    const outcome = journal.rollback(repository, steps);
    return [`OK ROLLBACK requested=${steps} restored=${outcome.restored} revision=${outcome.revision}`];
  }

  return { register, record, update, remove, report, rank, rollback };
}

module.exports = { createOperationEngine };
