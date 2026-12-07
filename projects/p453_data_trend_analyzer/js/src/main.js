"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

function handleCreate(tokens, data, undo) {
  if (tokens.length !== 4) {
    return "ERR ARG_COUNT";
  }
  const ident = parser.parseInteger(tokens[1], 1, 1000000);
  const name = parser.parseName(tokens[2]);
  const values = parser.parseValues(tokens[3]);
  const error = mutations.createSeries(data, ident, name, values);
  if (error !== null) {
    return "ERR " + error;
  }
  undo.pushCreate(ident);
  return `OK CREATE ${ident} ${values.length}`;
}

function handleSet(tokens, data, undo) {
  if (tokens.length !== 4) {
    return "ERR ARG_COUNT";
  }
  const ident = parser.parseInteger(tokens[1], 1, 1000000);
  const pos = parser.parseInteger(tokens[2], 0, storeModule.MAX_POINTS);
  const value = parser.parseInteger(tokens[3], -1000000, 1000000);
  const result = mutations.setValue(data, ident, pos, value);
  if (result.error !== null) {
    return "ERR " + result.error;
  }
  undo.pushSet(ident, result.info);
  const series = data.find(ident);
  return `OK SET ${ident} ${series.length()}`;
}

function handleDelete(tokens, data, undo) {
  if (tokens.length !== 2) {
    return "ERR ARG_COUNT";
  }
  const ident = parser.parseInteger(tokens[1], 1, 1000000);
  const result = mutations.deleteSeries(data, ident);
  if (result.error !== null) {
    return "ERR " + result.error;
  }
  undo.pushDelete(result.series);
  return `OK DELETE ${ident}`;
}

function handleTrend(tokens, data) {
  if (tokens.length !== 2 && tokens.length !== 3) {
    return "ERR ARG_COUNT";
  }
  const ident = parser.parseInteger(tokens[1], 1, 1000000);
  const series = data.find(ident);
  if (series === undefined) {
    return "ERR NOT_FOUND";
  }
  let window = series.length();
  if (tokens.length === 3) {
    window = parser.parseInteger(tokens[2], 2, storeModule.MAX_POINTS);
  }
  if (window < 2 || window > series.length()) {
    return "ERR RANGE";
  }
  const metric = analytics.trendMetrics(series, window);
  return `OK TREND ${ident} ${series.name} window=${metric.window} first=${metric.first} ` +
    `last=${metric.last} delta=${metric.delta} dir=${metric.dir} score=${metric.score} vol=${metric.vol}`;
}

function handleRank(tokens, data) {
  if (tokens.length !== 3) {
    return "ERR ARG_COUNT";
  }
  const limit = parser.parseInteger(tokens[1], 1, 512);
  const direction = query.normalize(tokens[2]);
  if (direction === null) {
    return "ERR BAD_DIR";
  }
  const entries = ranking.rank(data, direction, limit);
  const lines = [`OK RANK ${direction} ${entries.length}`];
  for (const row of ranking.rows(entries)) {
    lines.push(row);
  }
  return lines.join("\n");
}

function handleStats(tokens, data) {
  if (tokens.length !== 1) {
    return "ERR ARG_COUNT";
  }
  const stat = analytics.statistics(data);
  return `OK STATS series=${stat.series} points=${stat.points} mean_len=${stat.meanLen} ` +
    `median_last=${stat.median} up=${stat.up} down=${stat.down} flat=${stat.flat} ` +
    `best=${stat.best} best_score=${stat.bestScore}`;
}

function dispatch(tokens, data, undo) {
  const command = tokens[0];
  switch (command) {
    case "CREATE":
      return handleCreate(tokens, data, undo);
    case "SET":
      return handleSet(tokens, data, undo);
    case "DELETE":
      return handleDelete(tokens, data, undo);
    case "UNDO": {
      if (tokens.length !== 1) {
        return "ERR ARG_COUNT";
      }
      const result = undo.undo(data);
      return result.error === null ? `OK UNDO ${result.count}` : "ERR " + result.error;
    }
    case "TREND":
      return handleTrend(tokens, data);
    case "RANK":
      return handleRank(tokens, data);
    case "STATS":
      return handleStats(tokens, data);
    default:
      return "ERR UNKNOWN_COMMAND";
  }
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const data = new storeModule.Store();
  const undo = new history.History();
  for (const line of text.split("\n")) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    let output;
    try {
      output = dispatch(tokens, data, undo);
    } catch (error) {
      if (error instanceof parser.ParseError) {
        output = "ERR " + error.code;
      } else {
        output = "ERR INTERNAL";
      }
    }
    console.log(output);
  }
}

main();
