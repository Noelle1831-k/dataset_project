"use strict";

const { CommandError, decodeInteger, decodeOptions } = require("./lexer");

function evaluateMetrics(devices) {
  const scores = devices.map((device) => device.score).sort((a, b) => a - b);
  let total = 0;
  for (const value of scores) total += value;
  const count = scores.length;
  const avg = count === 0 ? 0 : Math.floor(total / count);
  let median = 0;
  if (count % 2 === 1) {
    median = scores[Math.floor(count / 2)];
  } else if (count > 0) {
    median = Math.floor((scores[count / 2 - 1] + scores[count / 2]) / 2);
  }
  const p90 = count === 0 ? 0 : scores[Math.floor(((count - 1) * 90) / 100)];
  let risk = 0;
  for (const device of devices) risk += device.risk;
  return { count, avg, median, p90, risk };
}

function rankDevices(devices, top) {
  const ranked = devices.slice().sort((left, right) => {
    if (left.risk !== right.risk) return right.risk - left.risk;
    if (left.score !== right.score) return right.score - left.score;
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return ranked.slice(0, top);
}

function handleReport(repository, tokens) {
  const options = decodeOptions(tokens);
  const mode = options.mode === undefined ? "summary" : options.mode;
  if (mode !== "summary" && mode !== "leaderboard") throw new CommandError("BAD_OPTION");
  let top = 5;
  if (options.top !== undefined) {
    if (mode !== "leaderboard") throw new CommandError("BAD_OPTION");
    top = decodeInteger(options.top, 1, 20, "BAD_OPTION");
  }
  for (const key of Object.keys(options)) {
    if (key !== "mode" && key !== "top") throw new CommandError("BAD_OPTION");
  }
  const devices = repository.allDevices();
  if (mode === "summary") {
    const stats = evaluateMetrics(devices);
    const counts = repository.statusCounts();
    return [`OK REPORT count=${stats.count} active=${counts.active} quarantined=${counts.quarantined} offline=${counts.offline} avg=${stats.avg} median=${stats.median} p90=${stats.p90} risk=${stats.risk}`];
  }
  const ranked = rankDevices(devices, top);
  const lines = [`OK REPORT count=${ranked.length} mode=leaderboard`];
  ranked.forEach((device, index) => {
    lines.push(`RANK pos=${index + 1} id=${device.id} score=${device.score} risk=${device.risk} status=${device.status}`);
  });
  return lines;
}

module.exports = { evaluateMetrics, rankDevices, handleReport };
