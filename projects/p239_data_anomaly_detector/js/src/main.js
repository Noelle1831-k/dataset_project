"use strict";

const fs = require("fs");

const { computeStats, detect, formatAnomaly, formatStats } = require("./analytics");
const { History } = require("./history");
const { addRecord, batchApply, batchLimitOk, delRecord, setRecord } = require("./mutations");
const { parseBounded, parseId, parseInteger, parseValue, tokenize } = require("./parser");
const { boundsValid, formatListing, scan } = require("./query");
const { VALUE_MIN, VALUE_MAX } = require("./parser");
const { Dataset } = require("./store");

function handleAdd(dataset, history, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const ident = parseId(tokens[1]);
  if (ident === null) {
    return ["ERR SYNTAX"];
  }
  const value = parseValue(tokens[2]);
  if (value === null) {
    return parseInteger(tokens[2]) === null ? ["ERR TYPE"] : ["ERR RANGE"];
  }
  const code = addRecord(dataset, history, ident, value);
  return code ? ["ERR " + code] : ["OK " + String(dataset.count())];
}

function handleSet(dataset, history, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const ident = parseId(tokens[1]);
  if (ident === null) {
    return ["ERR SYNTAX"];
  }
  const value = parseValue(tokens[2]);
  if (value === null) {
    return parseInteger(tokens[2]) === null ? ["ERR TYPE"] : ["ERR RANGE"];
  }
  const code = setRecord(dataset, history, ident, value);
  return code ? ["ERR " + code] : ["OK " + String(dataset.count())];
}

function handleDel(dataset, history, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const ident = parseId(tokens[1]);
  if (ident === null) {
    return ["ERR SYNTAX"];
  }
  const code = delRecord(dataset, history, ident);
  return code ? ["ERR " + code] : ["OK " + String(dataset.count())];
}

function handleBatch(dataset, history, tokens) {
  const size = tokens.length >= 2 ? parseInteger(tokens[1]) : null;
  if (size === null) {
    return ["ERR TYPE"];
  }
  if (!batchLimitOk(size)) {
    return ["ERR RANGE"];
  }
  if (tokens.length !== 2 + size * 2) {
    return ["ERR SYNTAX"];
  }
  const entries = [];
  let index = 0;
  while (index < size) {
    const ident = parseId(tokens[2 + index * 2]);
    if (ident === null) {
      return ["ERR SYNTAX"];
    }
    const raw = tokens[3 + index * 2];
    const value = parseValue(raw);
    if (value === null) {
      return parseInteger(raw) === null ? ["ERR TYPE"] : ["ERR RANGE"];
    }
    entries.push([ident, value]);
    index += 1;
  }
  const code = batchApply(dataset, history, entries);
  return code ? ["ERR " + code] : ["OK " + String(dataset.count())];
}

function handleUndo(dataset, history, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const restored = history.undo(dataset);
  if (restored === null) {
    return ["ERR EMPTY"];
  }
  return ["OK " + String(dataset.count())];
}

function handleList(dataset, history, tokens) {
  if (tokens.length !== 1 && tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  let low = VALUE_MIN;
  let high = VALUE_MAX;
  if (tokens.length === 3) {
    const lowToken = parseInteger(tokens[1]);
    const highToken = parseInteger(tokens[2]);
    if (lowToken === null || highToken === null) {
      return ["ERR TYPE"];
    }
    low = lowToken;
    high = highToken;
    if (!boundsValid(low, high)) {
      return ["ERR RANGE"];
    }
  }
  return formatListing(scan(dataset, low, high));
}

function handleStats(dataset, history, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  return [formatStats(computeStats(dataset))];
}

function handleAnom(dataset, history, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const alpha = parseBounded(tokens[1], 1, 10000);
  if (alpha === null) {
    return parseInteger(tokens[1]) === null ? ["ERR TYPE"] : ["ERR RANGE"];
  }
  const limit = parseBounded(tokens[2], 1, 100);
  if (limit === null) {
    return parseInteger(tokens[2]) === null ? ["ERR TYPE"] : ["ERR RANGE"];
  }
  const result = detect(dataset, alpha, limit);
  return formatAnomaly(result[0], result[1]);
}

const HANDLERS = {
  ADD: handleAdd,
  SET: handleSet,
  DEL: handleDel,
  BATCH: handleBatch,
  UNDO: handleUndo,
  LIST: handleList,
  STATS: handleStats,
  ANOM: handleAnom,
};

function dispatch(dataset, history, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const command = tokens[0].toUpperCase();
  if (!HANDLERS[command]) {
    return ["ERR CMD"];
  }
  return HANDLERS[command](dataset, history, tokens);
}

function run(text) {
  const dataset = new Dataset();
  const history = new History();
  const output = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "QUIT" || command === "EOF") {
      break;
    }
    const produced = dispatch(dataset, history, lines[i]);
    for (let j = 0; j < produced.length; j += 1) {
      output.push(produced[j]);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  const rendered = [];
  for (let i = 0; i < lines.length; i += 1) {
    rendered.push(lines[i]);
  }
  process.stdout.write(rendered.length ? rendered.join("\n") + "\n" : "");
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { run, dispatch, main };
