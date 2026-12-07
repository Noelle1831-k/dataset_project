"use strict";

const {
  ParseError,
  parseCaseId,
  parseCost,
  parseCsv,
  parseSeverity,
  parseWord,
} = require("./parser");
const { Case, Condition } = require("./store");
const { rankConditions } = require("./ranking");

function conditionFromArgs(args) {
  if (args.length !== 5) {
    throw new ParseError("SYNTAX");
  }
  const condId = parseWord(args[0]);
  const name = parseWord(args[1]);
  const severity = parseSeverity(args[2]);
  const cost = parseCost(args[3]);
  const symptoms = parseCsv(args[4]);
  return new Condition(condId, name, severity, cost, symptoms);
}

function addCondition(store, history, args) {
  const condition = conditionFromArgs(args);
  if (store.hasCondition(condition.condId)) {
    throw new ParseError("DUP_ID");
  }
  store.putCondition(condition);
  history.record("ADD", condition.condId, null);
  return ["OK ADD " + condition.condId];
}

function updateCondition(store, history, args) {
  const condition = conditionFromArgs(args);
  const before = store.getCondition(condition.condId);
  if (before === undefined) {
    throw new ParseError("NOT_FOUND");
  }
  store.putCondition(condition);
  history.record("UPDATE", condition.condId, before.clone());
  return ["OK UPDATE " + condition.condId];
}

function deleteCondition(store, history, args) {
  if (args.length !== 1) {
    throw new ParseError("SYNTAX");
  }
  const condId = parseWord(args[0]);
  const before = store.getCondition(condId);
  if (before === undefined) {
    throw new ParseError("NOT_FOUND");
  }
  store.deleteCondition(condId);
  history.record("DEL", condId, before.clone());
  return ["OK DEL " + condId];
}

function analyze(store, history, args) {
  if (args.length !== 2) {
    throw new ParseError("SYNTAX");
  }
  const patient = parseCaseId(args[0]);
  const symptoms = parseCsv(args[1]);
  const ranked = rankConditions(store, symptoms);
  const caseId = store.nextCaseId();
  const matches = [];
  for (const entry of ranked) {
    matches.push([entry.condition.condId, entry.match]);
  }
  store.addCase(new Case(caseId, patient, symptoms, matches));
  history.record("ANALYZE", caseId, null);
  const lines = ["CASE " + caseId + " " + patient + " " + symptoms.length];
  if (ranked.length === 0) {
    lines.push("NONE");
  }
  for (const entry of ranked) {
    const condition = entry.condition;
    lines.push(
      "MATCH " + condition.condId + " " + condition.name + " " +
      entry.match + " " + condition.severity + " " + condition.cost
    );
  }
  return lines;
}

module.exports = {
  conditionFromArgs,
  addCondition,
  updateCondition,
  deleteCondition,
  analyze,
};
