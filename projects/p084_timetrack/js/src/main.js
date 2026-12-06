"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const { History, undoLast } = require("./history");
const { addEntry, deleteEntry, updateEntry } = require("./mutations");
const { MAX_MINUTES, parseBounded, tokenize, validCategory, validId } = require("./parser");
const { listEntries, parseFilter } = require("./query");
const { selectTop } = require("./ranking");
const { Store } = require("./store");

const MAX_TOP = 100;
const MAX_OFFSET = 1000000;
const MAX_LIMIT = 10000;

function handleAdd(store, history, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARG"];
  }
  if (!validId(tokens[1]) || !validCategory(tokens[2])) {
    return ["ERR ARG"];
  }
  const minutes = parseBounded(tokens[3], 0, MAX_MINUTES);
  if (minutes === null) {
    return ["ERR DUR"];
  }
  return [addEntry(store, history, tokens[1], tokens[2], minutes)];
}

function handleUpdate(store, history, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARG"];
  }
  if (!validId(tokens[1]) || !validCategory(tokens[2])) {
    return ["ERR ARG"];
  }
  const minutes = parseBounded(tokens[3], 0, MAX_MINUTES);
  if (minutes === null) {
    return ["ERR DUR"];
  }
  return [updateEntry(store, history, tokens[1], tokens[2], minutes)];
}

function handleDelete(store, history, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  if (!validId(tokens[1])) {
    return ["ERR ARG"];
  }
  return [deleteEntry(store, history, tokens[1])];
}

function handleList(store, tokens) {
  if (tokens.length !== 1 && tokens.length !== 2 && tokens.length !== 4) {
    return ["ERR ARG"];
  }
  let category = null;
  let offset = 0;
  let limit = MAX_LIMIT;
  if (tokens.length >= 2) {
    const filter = parseFilter(tokens[1]);
    if (!filter.ok) {
      return ["ERR ARG"];
    }
    category = filter.category;
  }
  if (tokens.length === 4) {
    const parsedOffset = parseBounded(tokens[2], 0, MAX_OFFSET);
    const parsedLimit = parseBounded(tokens[3], 0, MAX_LIMIT);
    if (parsedOffset === null || parsedLimit === null) {
      return ["ERR ARG"];
    }
    offset = parsedOffset;
    limit = parsedLimit;
  }
  const rows = listEntries(store, category, offset, limit);
  const out = [];
  for (const entry of rows) {
    out.push("ROW " + entry.entryId + " " + entry.category + " " + entry.minutes);
  }
  out.push("END " + rows.length);
  return out;
}

function handleTop(store, tokens) {
  if (tokens.length !== 2 && tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const limit = parseBounded(tokens[1], 1, MAX_TOP);
  if (limit === null) {
    return ["ERR ARG"];
  }
  let category = null;
  if (tokens.length === 3) {
    const filter = parseFilter(tokens[2]);
    if (!filter.ok) {
      return ["ERR ARG"];
    }
    category = filter.category;
  }
  const rows = selectTop(store, limit, category);
  const out = [];
  let position = 0;
  for (const entry of rows) {
    position += 1;
    out.push(
      "TOP " + position + " " + entry.entryId + " " + entry.category + " " + entry.minutes
    );
  }
  out.push("END " + rows.length);
  return out;
}

function handleCategory(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  if (!validCategory(tokens[1])) {
    return ["ERR ARG"];
  }
  const summary = analytics.categorySummary(store, tokens[1]);
  if (summary === null) {
    return ["ERR NOCAT"];
  }
  return [analytics.formatCategory(summary)];
}

function dispatch(store, history, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const command = tokens[0];
  if (command === "ADD") {
    return { lines: handleAdd(store, history, tokens), stop: false };
  }
  if (command === "UPDATE") {
    return { lines: handleUpdate(store, history, tokens), stop: false };
  }
  if (command === "DEL") {
    return { lines: handleDelete(store, history, tokens), stop: false };
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const result = undoLast(store, history);
    if (result.status !== "OK") {
      return { lines: [result.status], stop: false };
    }
    return { lines: ["OK UNDO " + result.entryId], stop: false };
  }
  if (command === "LIST") {
    return { lines: handleList(store, tokens), stop: false };
  }
  if (command === "TOP") {
    return { lines: handleTop(store, tokens), stop: false };
  }
  if (command === "CAT") {
    return { lines: handleCategory(store, tokens), stop: false };
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return { lines: ["ERR ARG"], stop: false };
    }
    return {
      lines: [analytics.formatStats(analytics.computeStats(store))],
      stop: false,
    };
  }
  if (command === "QUIT") {
    if (tokens.length !== 1) {
      return { lines: ["ERR ARG"], stop: false };
    }
    return { lines: [], stop: true };
  }
  return { lines: ["ERR CMD"], stop: false };
}

function main() {
  const store = new Store();
  const history = new History();
  const input = fs.readFileSync(0, "utf8");
  const rows = input.split("\n");
  for (let index = 0; index < rows.length; index += 1) {
    const result = dispatch(store, history, rows[index]);
    for (const out of result.lines) {
      console.log(out);
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

main();
