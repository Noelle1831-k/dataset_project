"use strict";

const fs = require("fs");
const { computeStats, computeTrend, forecast } = require("./analytics");
const { History } = require("./history");
const { applyAdd, applyCreate, applyDel } = require("./mutations");
const { parseLine } = require("./parser");
const { queryList, queryRange } = require("./query");
const { rankSeries } = require("./ranking");
const { emptyStore, getSeries, seriesCount } = require("./store");

function showError(out, code) {
  out.push(`ERR ${code}`);
}

function runList(out, store) {
  const rows = queryList(store);
  out.push(`LIST ${rows.length}`);
  for (const series of rows) {
    out.push(`S ${series.id} ${series.label} ${seriesCount(series)}`);
  }
}

function runRange(out, store, req) {
  const points = queryRange(store, req.id, req.lo, req.hi);
  if (points === null) {
    showError(out, "ID");
    return;
  }
  out.push(`RANGE ${req.id} ${points.length}`);
  for (const point of points) {
    out.push(`P ${point.x} ${point.y}`);
  }
}

function runStats(out, store, req) {
  const series = getSeries(store, req.id);
  if (series === undefined) {
    showError(out, "ID");
    return;
  }
  const stats = computeStats(series);
  if (stats === null) {
    showError(out, "EMPTY");
    return;
  }
  out.push(`STATS ${req.id} ${stats.n} ${stats.sum} ${stats.min} ${stats.max} ` +
    `${stats.mean} ${stats.median} ${stats.mad}`);
}

function runTrend(out, store, req) {
  const series = getSeries(store, req.id);
  if (series === undefined) {
    showError(out, "ID");
    return;
  }
  const trend = computeTrend(series);
  if (trend === null) {
    showError(out, "EMPTY");
    return;
  }
  out.push(`TREND ${req.id} ${trend.n} ${trend.slope} ${trend.direction}`);
}

function runForecast(out, store, req) {
  const series = getSeries(store, req.id);
  if (series === undefined) {
    showError(out, "ID");
    return;
  }
  const rows = forecast(series, req.steps);
  if (rows === null) {
    showError(out, "EMPTY");
    return;
  }
  out.push(`FORECAST ${req.id} ${rows.length}`);
  for (const row of rows) {
    out.push(`F ${row.x} ${row.y}`);
  }
}

function runRank(out, store, req) {
  const rows = rankSeries(store, req.k);
  out.push(`RANK ${rows.length}`);
  rows.forEach((row, index) => {
    out.push(`R ${index + 1} ${row.id} ${row.slope}`);
  });
}

function dispatch(out, store, history, req) {
  const cmd = req.cmd;
  if (cmd === "CREATE") {
    const code = applyCreate(store, history, req.id, req.label);
    if (code !== "OK") {
      showError(out, code);
    } else {
      out.push(`CREATED ${req.id}`);
    }
  } else if (cmd === "ADD") {
    const code = applyAdd(store, history, req.id, req.x, req.y);
    if (code !== "OK") {
      showError(out, code);
    } else {
      out.push(`PUT ${req.id} ${req.x} ${req.y}`);
    }
  } else if (cmd === "DEL") {
    const code = applyDel(store, history, req.id, req.x);
    if (code !== "OK") {
      showError(out, code);
    } else {
      out.push(`DELETED ${req.id} ${req.x}`);
    }
  } else if (cmd === "LIST") {
    runList(out, store);
  } else if (cmd === "RANGE") {
    runRange(out, store, req);
  } else if (cmd === "STATS") {
    runStats(out, store, req);
  } else if (cmd === "TREND") {
    runTrend(out, store, req);
  } else if (cmd === "FORECAST") {
    runForecast(out, store, req);
  } else if (cmd === "RANK") {
    runRank(out, store, req);
  } else if (cmd === "UNDO") {
    const operation = history.undo(store);
    if (operation === null) {
      showError(out, "EMPTY");
    } else {
      out.push(`UNDONE ${operation}`);
    }
  }
}

function main() {
  const store = emptyStore();
  const history = new History();
  const out = [];
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    if (line === "QUIT") {
      break;
    }
    const req = parseLine(line);
    if (req === null) {
      continue;
    }
    if (req.err !== undefined) {
      showError(out, req.err);
    } else {
      dispatch(out, store, history, req);
    }
  }
  if (out.length > 0) {
    process.stdout.write(`${out.join("\n")}\n`);
  }
}

main();
