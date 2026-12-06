"use strict";

const fs = require("fs");
const parser = require("./parser");
const storeModule = require("./store");
const historyModule = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function emitError(code) {
  console.log("ERR " + code);
}

function handleAdd(store, history, parts) {
  if (parts.length !== 8) {
    emitError("ARGS");
    return;
  }
  const id = parts[1];
  const title = parts[2];
  const region = parts[3];
  const kind = parts[4];
  if (!parser.validId(id)) {
    emitError("BAD_ID");
    return;
  }
  if (!parser.validTitle(title)) {
    emitError("BAD_TITLE");
    return;
  }
  if (!parser.validRegion(region)) {
    emitError("BAD_REGION");
    return;
  }
  if (!parser.isKind(kind)) {
    emitError("BAD_KIND");
    return;
  }
  const quality = parser.parseQuality(parts[5]);
  if (!quality.ok) {
    emitError(quality.code);
    return;
  }
  const popularity = parser.parseQuality(parts[6]);
  if (!popularity.ok) {
    emitError(popularity.code);
    return;
  }
  const visits = parser.parseVisits(parts[7]);
  if (!visits.ok) {
    emitError(visits.code);
    return;
  }
  const result = mutations.addEntry(
    store, history, id, title, region, kind,
    quality.value, popularity.value, visits.value
  );
  if (result !== null) {
    emitError(result);
    return;
  }
  console.log("OK ADD " + id);
}

function handleUpdate(store, history, parts) {
  if (parts.length !== 4) {
    emitError("ARGS");
    return;
  }
  const id = parts[1];
  if (!parser.validId(id)) {
    emitError("BAD_ID");
    return;
  }
  if (parser.FIELDS.indexOf(parts[2]) < 0) {
    emitError("BAD_FIELD");
    return;
  }
  const result = mutations.updateEntry(
    store, history, id, parts[2], parts[3]
  );
  if (result !== null) {
    emitError(result);
    return;
  }
  console.log("OK UPDATE " + id);
}

function handleDelete(store, history, parts) {
  if (parts.length !== 2) {
    emitError("ARGS");
    return;
  }
  const id = parts[1];
  if (!parser.validId(id)) {
    emitError("BAD_ID");
    return;
  }
  const result = mutations.deleteEntry(store, history, id);
  if (result !== null) {
    emitError(result);
    return;
  }
  console.log("OK DELETE " + id);
}

function handleUndo(store, history, parts) {
  if (parts.length !== 1) {
    emitError("ARGS");
    return;
  }
  const result = mutations.undoEntry(store, history);
  if (result === null) {
    emitError("EMPTY_HISTORY");
    return;
  }
  console.log("OK UNDO " + result.action + " " + result.id);
}

function handleList(store, parts) {
  if (parts.length !== 5) {
    emitError("ARGS");
    return;
  }
  const region = parser.parseFilterRegion(parts[1]);
  if (!region.ok) {
    emitError(region.code);
    return;
  }
  const kind = parser.parseKindFilter(parts[2]);
  if (!kind.ok) {
    emitError(kind.code);
    return;
  }
  const minimum = parser.parseQuality(parts[3]);
  if (!minimum.ok) {
    emitError(minimum.code);
    return;
  }
  const limit = parser.parseCount(parts[4], 1000);
  if (!limit.ok) {
    emitError(limit.code);
    return;
  }
  const selected = query.selectEntries(
    store, region.value, kind.value, minimum.value, limit.value
  );
  console.log("LIST " + selected.length);
  for (const entry of selected) {
    console.log(query.listingRow(entry));
  }
}

function handleRank(store, parts) {
  if (parts.length !== 4) {
    emitError("ARGS");
    return;
  }
  const limit = parser.parseCount(parts[1], 1000);
  if (!limit.ok) {
    emitError(limit.code);
    return;
  }
  const region = parser.parseFilterRegion(parts[2]);
  if (!region.ok) {
    emitError(region.code);
    return;
  }
  const kind = parser.parseKindFilter(parts[3]);
  if (!kind.ok) {
    emitError(kind.code);
    return;
  }
  const rows = ranking.orderedRank(
    store, limit.value, region.value, kind.value
  );
  console.log("RANK " + rows.length);
  for (const row of rows) {
    console.log(row);
  }
}

function handleStats(store, parts) {
  if (parts.length !== 3) {
    emitError("ARGS");
    return;
  }
  const region = parser.parseFilterRegion(parts[1]);
  if (!region.ok) {
    emitError(region.code);
    return;
  }
  const kind = parser.parseKindFilter(parts[2]);
  if (!kind.ok) {
    emitError(kind.code);
    return;
  }
  console.log(analytics.statsLine(
    analytics.computeStats(store, region.value, kind.value)
  ));
}

function dispatch(store, history, line) {
  const parts = parser.tokenize(line);
  if (parts.length === 0) {
    return true;
  }
  const command = parts[0].toUpperCase();
  if (command === "QUIT") {
    if (parts.length !== 1) {
      emitError("ARGS");
      return true;
    }
    return false;
  }
  if (command === "ADD") {
    handleAdd(store, history, parts);
  } else if (command === "UPDATE") {
    handleUpdate(store, history, parts);
  } else if (command === "DELETE") {
    handleDelete(store, history, parts);
  } else if (command === "UNDO") {
    handleUndo(store, history, parts);
  } else if (command === "LIST") {
    handleList(store, parts);
  } else if (command === "RANK") {
    handleRank(store, parts);
  } else if (command === "STATS") {
    handleStats(store, parts);
  } else {
    emitError("UNKNOWN_COMMAND");
  }
  return true;
}

function main() {
  const store = storeModule.newStore();
  const history = historyModule.newHistory();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const line of lines) {
    if (!dispatch(store, history, line)) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { emitError, dispatch, main };
