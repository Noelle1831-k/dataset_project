"use strict";
const fs = require("fs");
const { ORDERS, ROLE_ANY, SORT_KEYS, normaliseRole } = require("./domain");
const { createJournal } = require("./journal");
const { decodeOptionalInt, parseRequest, rejectUnknown } = require("./lexer");
const { evaluateMetrics, renderReport } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { shortlist } = require("./search");

function handleShortlist(engine, pairs) {
  const unknown = rejectUnknown(pairs, ["role", "min_skill", "sort", "order", "limit"]);
  if (unknown) return [unknown];
  const roleText = pairs.role || ROLE_ANY;
  let role = ROLE_ANY;
  if (roleText.toUpperCase() !== ROLE_ANY) {
    role = normaliseRole(roleText);
    if (role === null) return ["ERR ROLE"];
  }
  const minimum = decodeOptionalInt(pairs, "min_skill", 0, 99, 0);
  if (minimum.error) return [minimum.error];
  const key = pairs.sort || "score";
  if (!SORT_KEYS.includes(key)) return ["ERR SORT"];
  const order = pairs.order || "desc";
  if (!ORDERS.includes(order)) return ["ERR ORDER"];
  const limit = decodeOptionalInt(pairs, "limit", 0, 100, 3);
  if (limit.error) return [limit.error];
  const ranked = shortlist(engine.registry.allPlayers(), role, minimum.value,
    key, order, limit.value);
  const lines = [`OK SHORTLIST count=${ranked.length}`];
  for (const player of ranked) {
    lines.push(`PLAYER id=${player.id} name=${player.name} role=${player.role} ` +
      `age=${player.age} skill=${player.skill} potential=${player.potential} ` +
      `fee=${player.fee} score=${player.score}`);
  }
  return lines;
}

function handleReport(engine, pairs) {
  if (Object.keys(pairs).length > 0) return ["ERR UNKNOWN_ARG"];
  if (!engine.isInitialized()) return ["ERR NO_INIT"];
  const summary = evaluateMetrics(engine.registry.allPlayers());
  return [renderReport(summary, engine.getBudget(), engine.getSlots())];
}

function handleCommand(engine, command, pairs) {
  if (command === "EXIT" || command === "QUIT") {
    const hasArgs = Object.keys(pairs).length > 0;
    return { lines: hasArgs ? ["ERR UNKNOWN_ARG"] : [], stop: false, exit: !hasArgs };
  }
  if (command === "REPORT") {
    return { lines: handleReport(engine, pairs), stop: false, exit: false };
  }
  const stateful = ["SIGN", "TRAIN", "RELEASE", "ROLLBACK", "SHORTLIST"];
  if (!engine.isInitialized() && stateful.includes(command)) {
    return { lines: ["ERR NO_INIT"], stop: false, exit: false };
  }
  let output = ["ERR UNKNOWN_CMD"];
  if (command === "INIT") output = engine.init(pairs);
  else if (command === "SIGN") output = engine.sign(pairs);
  else if (command === "TRAIN") output = engine.train(pairs);
  else if (command === "RELEASE") output = engine.release(pairs);
  else if (command === "ROLLBACK") output = engine.rollback(pairs);
  else if (command === "SHORTLIST") output = handleShortlist(engine, pairs);
  return { lines: output, stop: false, exit: false };
}

function runStream(text) {
  const rawLines = text.split(/\r?\n/);
  const registry = createRegistry();
  const engine = createOperationEngine(registry, createJournal());
  for (let index = 0; index < rawLines.length; index += 1) {
    const raw = rawLines[index].replace(/\r$/, "");
    if (!raw.trim()) continue;
    const request = parseRequest(raw);
    if (request === null) continue;
    if (request.error) {
      console.log(request.error);
      continue;
    }
    const result = handleCommand(engine, request.command, request.pairs);
    for (const line of result.lines) {
      console.log(line);
    }
    if (result.exit) break;
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return runStream(input);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handleShortlist, handleReport, handleCommand, runStream, main };
