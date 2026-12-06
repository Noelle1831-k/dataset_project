const fs = require("fs");

const { buildStats, categoryReport, sourceOccurrences } = require("./analytics");
const { History } = require("./history");
const { addRecord, deleteRecord, undoLast, updateRecord } = require("./mutations");
const { parseCapacity, parseId, parseLimit, parseList, parseRecord } = require("./parser");
const { filterRecords } = require("./query");
const { planResponse, rankedRecords, riskScore } = require("./ranking");
const { Store } = require("./store");

function errorBlock(code) {
  return ["ERR " + code];
}

function listBlock(store, args) {
  const parsed = parseList(args);
  if (parsed.options === null) {
    return errorBlock(parsed.error);
  }
  const options = parsed.options;
  const records = store.allRecords();
  const occurrences = sourceOccurrences(records);
  const selected = filterRecords(store, options.category, options.low, options.high);
  const lines = ["COUNT " + String(selected.length)];
  for (const record of selected) {
    const score = riskScore(record, occurrences);
    lines.push(String(record.id) + " " + String(record.severity) + " " +
      record.category + " " + record.source + " " + String(score));
  }
  return lines;
}

function topBlock(store, args) {
  const parsed = parseLimit(args, 1000);
  if (parsed.value === null) {
    return errorBlock(parsed.error);
  }
  const records = store.allRecords();
  const occurrences = sourceOccurrences(records);
  const ranked = rankedRecords(records, occurrences, parsed.value);
  const lines = ["COUNT " + String(ranked.length)];
  for (const entry of ranked) {
    lines.push(String(entry.record.id) + " " + String(entry.score) + " " +
      String(entry.record.severity));
  }
  return lines;
}

function planBlock(store, args) {
  const parsed = parseCapacity(args);
  if (parsed.value === null) {
    return errorBlock(parsed.error);
  }
  const records = store.allRecords();
  const occurrences = sourceOccurrences(records);
  const plan = planResponse(records, occurrences, parsed.value);
  const lines = ["VALUE " + String(plan.value), "COST " + String(plan.cost),
    "COUNT " + String(plan.chosen.length)];
  if (plan.chosen.length > 0) {
    lines.push("IDS " + plan.chosen.join(" "));
  } else {
    lines.push("IDS");
  }
  return lines;
}

function statsBlock(store, history) {
  const stats = buildStats(store.allRecords(), history.depth());
  const lines = [
    "COUNT " + String(stats.count),
    "TOTAL " + String(stats.total),
    "MEAN " + String(stats.mean),
    "MEDIAN " + String(stats.median),
    "MAX " + String(stats.max),
    "MIN " + String(stats.min),
    "UNDO " + String(stats.undo),
  ];
  return lines.concat(categoryReport(stats));
}

function executeLine(line, store, history) {
  const parts = line.trim().split(/\s+/);
  const command = parts[0].toUpperCase();
  const args = parts.slice(1);
  if (command === "QUIT") {
    return null;
  }
  if (command === "ADD" || command === "UPDATE") {
    const parsed = parseRecord(args);
    if (parsed.record === null) {
      return errorBlock(parsed.error);
    }
    const code = command === "ADD"
      ? addRecord(store, history, parsed.record)
      : updateRecord(store, history, parsed.record);
    if (code !== null) {
      return errorBlock(code);
    }
    return ["OK " + command + " " + String(parsed.record.id)];
  }
  if (command === "DELETE") {
    const parsed = parseId(args);
    if (parsed.value === null) {
      return errorBlock(parsed.error);
    }
    const code = deleteRecord(store, history, parsed.value);
    if (code !== null) {
      return errorBlock(code);
    }
    return ["OK DELETE " + String(parsed.value)];
  }
  if (command === "UNDO") {
    if (args.length > 0) {
      return errorBlock("ARGS");
    }
    const kind = undoLast(store, history);
    if (kind === "EMPTY") {
      return errorBlock("EMPTY");
    }
    return ["OK UNDO " + kind];
  }
  if (command === "LIST") {
    return listBlock(store, args);
  }
  if (command === "TOP") {
    return topBlock(store, args);
  }
  if (command === "PLAN") {
    return planBlock(store, args);
  }
  if (command === "STATS") {
    if (args.length > 0) {
      return errorBlock("ARGS");
    }
    return statsBlock(store, history);
  }
  return errorBlock("CMD");
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const lines = data.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    let block;
    try {
      block = executeLine(line, store, history);
    } catch (error) {
      block = errorBlock("INTERNAL");
    }
    if (block === null) {
      break;
    }
    for (const output of block) {
      console.log(output);
    }
  }
}

main();
