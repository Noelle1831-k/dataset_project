"use strict";

const fs = require("fs");
const { roleFromText } = require("./domain");
const { createJournal } = require("./journal");
const {
  decodeArgs, parseInteger, tokenize,
} = require("./lexer");
const {
  memberReport, rankLine, summaryLine,
} = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const {
  filterMembers, leaderboard, nextAppointment,
} = require("./search");

function performReport(engine, tokens) {
  const args = decodeArgs(tokens);
  if (args === null) {
    return "ERR SYNTAX";
  }
  const repository = engine.repository;
  const keys = Object.keys(args);
  if (keys.includes("id") && keys.length === 1) {
    const member = repository.getMember(args.id);
    if (member === undefined) {
      return "ERR NOT_FOUND";
    }
    const appointments = repository.appointmentsFor(member.id).length;
    return memberReport(member, appointments,
      nextAppointment(repository, member.id));
  }
  const allowed = new Set(["metric", "top", "role", "min_age", "max_age"]);
  if (keys.some((key) => !allowed.has(key))) {
    return "ERR SYNTAX";
  }
  if (!keys.includes("metric") || !keys.includes("top")) {
    return "ERR SYNTAX";
  }
  const metric = args.metric;
  const top = parseInteger(args.top, 1, 20);
  if (!["score", "bmi", "steps", "weight", "logs"].includes(metric) || top === undefined) {
    return "ERR BAD_ARG";
  }
  let role = null;
  if (keys.includes("role")) {
    role = roleFromText(args.role);
    if (role === undefined) {
      return "ERR BAD_ARG";
    }
  }
  const lowText = args.min_age === undefined ? "0" : args.min_age;
  const highText = args.max_age === undefined ? "120" : args.max_age;
  const low = parseInteger(lowText, 0, 120);
  const high = parseInteger(highText, 0, 120);
  if (low === undefined || high === undefined || low > high) {
    return "ERR BAD_ARG";
  }
  const selected = filterMembers(repository.orderedMembers(), role, low, high);
  const rows = leaderboard(selected, metric, top);
  const lines = rows.map((member, index) => rankLine(index + 1, member, metric));
  lines.push(summaryLine(selected));
  return lines.join("\n");
}

function dispatch(engine, command, tokens) {
  const args = decodeArgs(tokens);
  const mutations = {
    REGISTER: engine.register,
    UPDATE: engine.update,
    REMOVE: engine.remove,
    LOG: engine.log,
    SCHEDULE: engine.schedule,
    ROLLBACK: engine.rollback,
  };
  if (Object.prototype.hasOwnProperty.call(mutations, command)) {
    return mutations[command](args);
  }
  if (command === "REPORT") {
    return performReport(engine, tokens);
  }
  if (command === "EXIT" || command === "QUIT") {
    return tokens.length === 0 ? "STOP" : "ERR SYNTAX";
  }
  return "ERR UNKNOWN_COMMAND";
}

function run() {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(repository, journal);
  engine.repository = repository;
  const lines = [];
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split("\n")) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const output = dispatch(engine, tokens[0].toUpperCase(), tokens.slice(1));
    if (output === "STOP") {
      break;
    }
    if (output.length > 0) {
      lines.push(output);
    }
  }
  if (lines.length > 0) {
    process.stdout.write(`${lines.join("\n")}\n`);
  }
  return 0;
}

process.exitCode = run();
