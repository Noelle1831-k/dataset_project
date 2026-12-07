"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

function execute(tokens, store, history) {
  const command = tokens[0];
  if (command === "ADD") {
    if (tokens.length !== 6) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const athleteId = parser.parseInteger(tokens[1]);
    if (athleteId === null) {
      return { lines: ["ERR ARG"], stop: false };
    }
    if (athleteId < 1 || athleteId > 1000000) {
      return { lines: ["ERR RANGE"], stop: false };
    }
    if (!parser.validName(tokens[2])) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const values = [];
    for (const token of tokens.slice(3)) {
      const value = parser.parseInteger(token);
      if (value === null) {
        return { lines: ["ERR ARG"], stop: false };
      }
      if (value < 0 || value > 100) {
        return { lines: ["ERR RANGE"], stop: false };
      }
      values.push(value);
    }
    const code = mutations.addAthlete(
      store, history, athleteId, tokens[2], values[0], values[1], values[2]
    );
    if (code !== null) {
      return { lines: [`ERR ${code}`], stop: false };
    }
    return { lines: [`OK ADD ${athleteId}`], stop: false };
  }

  if (command === "SET") {
    if (tokens.length !== 4) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const athleteId = parser.parseInteger(tokens[1]);
    if (athleteId === null) {
      return { lines: ["ERR ARG"], stop: false };
    }
    if (athleteId < 1 || athleteId > 1000000) {
      return { lines: ["ERR RANGE"], stop: false };
    }
    const metric = parser.parseMetric(tokens[2], false);
    if (metric === null) {
      return { lines: ["ERR METRIC"], stop: false };
    }
    const value = parser.parseInteger(tokens[3]);
    if (value === null) {
      return { lines: ["ERR ARG"], stop: false };
    }
    if (value < 0 || value > parser.metricLimit(metric)) {
      return { lines: ["ERR RANGE"], stop: false };
    }
    const code = mutations.setMetric(store, history, athleteId, metric, value);
    if (code !== null) {
      return { lines: [`ERR ${code}`], stop: false };
    }
    return {
      lines: [`OK SET ${athleteId} ${parser.metricName(metric)} ${value}`],
      stop: false,
    };
  }

  if (command === "DEL") {
    if (tokens.length !== 2) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const athleteId = parser.parseInteger(tokens[1]);
    if (athleteId === null) {
      return { lines: ["ERR ARG"], stop: false };
    }
    if (athleteId < 1 || athleteId > 1000000) {
      return { lines: ["ERR RANGE"], stop: false };
    }
    const code = mutations.deleteAthlete(store, history, athleteId);
    if (code !== null) {
      return { lines: [`ERR ${code}`], stop: false };
    }
    return { lines: [`OK DEL ${athleteId}`], stop: false };
  }

  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const replay = mutations.undoLast(store, history);
    if (replay === null) {
      return { lines: ["ERR EMPTY"], stop: false };
    }
    return { lines: [`OK UNDO ${replay.kind} ${replay.athleteId}`], stop: false };
  }

  if (command === "LIST") {
    if (tokens.length !== 1 && tokens.length !== 3) {
      return { lines: ["ERR ARG"], stop: false };
    }
    let metric = parser.TOTAL;
    let minimum = null;
    if (tokens.length === 3) {
      metric = parser.parseMetric(tokens[1], true);
      if (metric === null) {
        return { lines: ["ERR METRIC"], stop: false };
      }
      minimum = parser.parseInteger(tokens[2]);
      if (minimum === null) {
        return { lines: ["ERR ARG"], stop: false };
      }
      if (minimum < 0 || minimum > parser.metricLimit(metric)) {
        return { lines: ["ERR RANGE"], stop: false };
      }
    }
    const rows = query.filterRecords(store, metric, minimum);
    if (rows.length === 0) {
      return { lines: ["NONE"], stop: false };
    }
    const lines = [];
    for (const athlete of rows) {
      lines.push(
        `ATH ${athlete.id} ${athlete.name} ${athlete.speed} ` +
        `${athlete.agility} ${athlete.accuracy} ${athlete.total()}`
      );
    }
    return { lines, stop: false };
  }

  if (command === "TOP") {
    if (tokens.length !== 2 && tokens.length !== 3) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const limit = parser.parseInteger(tokens[1]);
    if (limit === null) {
      return { lines: ["ERR ARG"], stop: false };
    }
    if (limit < 1 || limit > 500) {
      return { lines: ["ERR RANGE"], stop: false };
    }
    let metric = parser.TOTAL;
    if (tokens.length === 3) {
      metric = parser.parseMetric(tokens[2], true);
      if (metric === null) {
        return { lines: ["ERR METRIC"], stop: false };
      }
    }
    const ranked = ranking.topRecords(store, limit, metric);
    if (ranked.length === 0) {
      return { lines: ["NONE"], stop: false };
    }
    const lines = [];
    let position = 0;
    for (const row of ranked) {
      position += 1;
      lines.push(`RANK ${position} ${row.athlete.id} ${row.athlete.name} ${row.value}`);
    }
    return { lines, stop: false };
  }

  if (command === "STATS") {
    if (tokens.length !== 1 && tokens.length !== 2) {
      return { lines: ["ERR ARG"], stop: false };
    }
    let metric = parser.TOTAL;
    if (tokens.length === 2) {
      metric = parser.parseMetric(tokens[1], true);
      if (metric === null) {
        return { lines: ["ERR METRIC"], stop: false };
      }
    }
    return { lines: [analytics.formatStats(analytics.summarize(store, metric))], stop: false };
  }

  if (command === "QUIT") {
    if (tokens.length !== 1) {
      return { lines: ["ERR ARG"], stop: false };
    }
    return { lines: [], stop: true };
  }

  return { lines: ["ERR SYNTAX"], stop: false };
}

function main() {
  const store = new storeModule.Store();
  const history = new historyModule.History();
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const rawLine of input.split(/\r?\n/)) {
    const tokens = parser.splitLine(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    const result = execute(tokens, store, history);
    output.push(...result.lines);
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
}

main();
