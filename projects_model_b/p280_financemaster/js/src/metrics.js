"use strict";

const { STATUS_LABELS } = require("./domain");

function rankIndex(count, numerator, denominator) {
  if (count <= 0) {
    return 0;
  }
  const index = Math.floor((numerator * count + denominator - 1) / denominator) - 1;
  return index < 0 ? 0 : index;
}

function createMetrics(registry) {
  function snapshot() {
    const values = registry.activeItems().map((item) => item.amount)
      .sort((left, right) => left - right);
    const count = values.length;
    if (count === 0) {
      return { count: 0, sum: 0, mean: 0, median: 0, p90: 0, max: 0,
        min: 0, outliers: 0 };
    }
    const total = values.reduce((acc, value) => acc + value, 0);
    const middle = Math.floor(count / 2);
    const median = count % 2 === 1
      ? values[middle]
      : Math.floor((values[middle - 1] + values[middle]) / 2);
    const p90 = values[rankIndex(count, 9, 10)];
    let outliers = 0;
    for (const value of values) {
      if (value > 2 * median) {
        outliers += 1;
      }
    }
    return { count, sum: total, mean: Math.floor(total / count), median, p90,
      max: values[count - 1], min: values[0], outliers };
  }
  return { snapshot };
}

function fmtErr(code) {
  return `ERR ${code}`;
}

function fmtInit(payload) {
  return `OK cash=${payload.cash} revenue=${payload.revenue} opex=${payload.opex} turn=${payload.turn}`;
}

function fmtAct(payload) {
  return `OK action=${payload.id} turn=${payload.turn} cash=${payload.cash} score=${payload.score}`;
}

function fmtStep(payload) {
  return `OK turn=${payload.turn} cash=${payload.cash} revenue=${payload.revenue} opex=${payload.opex} profit=${payload.profit}`;
}

function fmtUndo(payload) {
  return `OK reverted=${payload.reverted} turn=${payload.turn} cash=${payload.cash} actions=${payload.actions}`;
}

function fmtReport(payload) {
  const state = payload.state;
  const alerts = payload.alerts;
  const flags = alerts.length > 0 ? alerts.join(",") : "NONE";
  return [
    `REPORT score=${payload.score} profit=${payload.profit} margin_bp=${payload.marginBp} verdict=${payload.verdict}`,
    `STATE cash=${state.cash} revenue=${state.revenue} opex=${state.opex} price_bp=${state.priceBp} staff=${state.staff} market_bp=${state.marketBp} turn=${state.turn} actions=${state.actions} status=${state.status}`,
    `ALERT count=${alerts.length} flags=${flags}`,
  ];
}

function fmtStats(packet) {
  return `STATS count=${packet.count} sum=${packet.sum} mean=${packet.mean} median=${packet.median} p90=${packet.p90} max=${packet.max} min=${packet.min} outliers=${packet.outliers}`;
}

function fmtQuery(rows, count) {
  const lines = rows.map((item) => `ROW id=${item.id} kind=${item.kind} amount=${item.amount} turn=${item.turn} status=${STATUS_LABELS[item.status]}`);
  lines.push(`END count=${count}`);
  return lines;
}

module.exports = { rankIndex, createMetrics, fmtErr, fmtInit, fmtAct, fmtStep,
  fmtUndo, fmtReport, fmtStats, fmtQuery };
