"use strict";

// Branching command router and deterministic stdin-to-stdout loop.

const fs = require("fs");
const {
  YEAR_MIN,
  YEAR_MAX,
  DomainError,
  normalizeType,
} = require("./domain");
const { createJournal } = require("./journal");
const {
  protocolError,
  parseLine,
  decodeText,
  decodeInt,
  requireKeys,
  allowKeys,
  optionalInt,
} = require("./lexer");
const { evaluateMetrics, renderSummary, renderRank } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");
const {
  sortedByDue,
  historyRecords,
  selectReportVehicles,
  rankLeaderboard,
  collectCosts,
} = require("./search");

function handleDue(args, engine) {
  const repository = engine.repository;
  if (Object.prototype.hasOwnProperty.call(args, "id")) {
    const [idToken] = requireKeys(args, ["id"]);
    const id = decodeText(idToken, 1, 16);
    const vehicle = repository.get(id);
    if (vehicle === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    const state = engine.inspectDue(vehicle);
    return [
      `DUE id=${vehicle.id} remaining=${state.remaining} status=${state.status} ` +
        `due=${vehicle.due} mileage=${vehicle.mileage} interval=${vehicle.interval} ` +
        `services=${vehicle.services} cost=${vehicle.cost}`,
    ];
  }
  allowKeys(args, []);
  const lines = [];
  const counts = { OVERDUE: 0, SOON: 0, OK: 0 };
  for (const vehicle of sortedByDue(repository.values(), engine)) {
    const state = engine.inspectDue(vehicle);
    counts[state.status] += 1;
    lines.push(
      `DUE id=${vehicle.id} remaining=${state.remaining} status=${state.status} ` +
        `due=${vehicle.due} mileage=${vehicle.mileage} interval=${vehicle.interval} ` +
        `services=${vehicle.services} cost=${vehicle.cost}`
    );
  }
  const total = counts.OVERDUE + counts.SOON + counts.OK;
  lines.push(
    `DUE_SUMMARY total=${total} overdue=${counts.OVERDUE} ` +
      `soon=${counts.SOON} ok=${counts.OK}`
  );
  return lines;
}

function handleHistory(args, repository) {
  const [idToken] = requireKeys(args, ["id"]);
  const id = decodeText(idToken, 1, 16);
  const vehicle = repository.get(id);
  if (vehicle === undefined) {
    throw new DomainError("NOT_FOUND");
  }
  const lines = historyRecords(vehicle).map(
    (record) =>
      `HISTORY id=${vehicle.id} seq=${record.seq} type=${record.kind} ` +
      `km=${record.km} cost=${record.cost}`
  );
  lines.push(
    `HISTORY_END id=${vehicle.id} records=${vehicle.services} cost=${vehicle.cost}`
  );
  return lines;
}

function handleReport(args, repository) {
  allowKeys(args, ["year_min", "year_max", "type", "limit"]);
  const yearMin = optionalInt(args, "year_min", YEAR_MIN, YEAR_MAX, YEAR_MIN);
  const yearMax = optionalInt(args, "year_max", YEAR_MIN, YEAR_MAX, YEAR_MAX);
  if (yearMin > yearMax) {
    throw new DomainError("RANGE");
  }
  const kind = Object.prototype.hasOwnProperty.call(args, "type")
    ? normalizeType(args.type)
    : null;
  const limit = optionalInt(args, "limit", 1, 10, 3);
  const selected = selectReportVehicles(repository.values(), yearMin, yearMax, kind);
  const calculator = evaluateMetrics(collectCosts(selected, kind));
  const lines = [renderSummary(calculator.summary(selected.length))];
  rankLeaderboard(selected, kind, limit).forEach((row, index) => {
    lines.push(renderRank(index + 1, row));
  });
  return lines;
}

function handleRollback(args, journal, repository) {
  const [stepsToken] = requireKeys(args, ["steps"]);
  const steps = decodeInt(stepsToken, 1, 100);
  const reverted = journal.rollback(steps, repository);
  return [
    `OK ROLLBACK steps=${steps} reverted=${reverted} depth=${journal.depth()}`,
  ];
}

function dispatch(command, args, engine, journal, repository) {
  if (command === "EXIT" || command === "QUIT") {
    allowKeys(args, []);
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    return { lines: [engine.applyRegister(args)], stop: false };
  }
  if (command === "SERVICE") {
    return { lines: [engine.applyService(args)], stop: false };
  }
  if (command === "DUE") {
    return { lines: handleDue(args, engine), stop: false };
  }
  if (command === "HISTORY") {
    return { lines: handleHistory(args, repository), stop: false };
  }
  if (command === "REPORT") {
    return { lines: handleReport(args, repository), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: handleRollback(args, journal, repository), stop: false };
  }
  throw protocolError("SYNTAX");
}

function runProtocol(input) {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(repository, journal);
  for (const rawLine of input.split(/\r?\n/)) {
    try {
      const parsed = parseLine(rawLine);
      if (parsed === null) {
        continue;
      }
      const result = dispatch(parsed.command, parsed.args, engine, journal, repository);
      for (const line of result.lines) {
        console.log(line);
      }
      if (result.stop) {
        break;
      }
    } catch (error) {
      const code = error && error.code ? error.code : "VALUE";
      console.log(`ERR ${code}`);
    }
  }
}

const source = fs.readFileSync(0, "utf8");
runProtocol(source);
