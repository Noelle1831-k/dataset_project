"use strict";

const { SEVERITY_ORDER } = require("./domain");
const { protoCounts } = require("./registry");

function medianBytes(sortedValues) {
  const total = sortedValues.length;
  if (total === 0) {
    return 0;
  }
  const middle = Math.floor(total / 2);
  if (total % 2 === 1) {
    return sortedValues[middle];
  }
  return Math.floor((sortedValues[middle - 1] + sortedValues[middle]) / 2);
}

function percentile(sortedValues, rankPercent) {
  const total = sortedValues.length;
  if (total === 0) {
    return 0;
  }
  const rank = Math.floor((rankPercent * total + 99) / 100);
  const index = Math.min(total - 1, Math.max(0, rank - 1));
  return sortedValues[index];
}

function computeStats(flows) {
  const values = flows.map((flow) => flow.bytes).sort((left, right) => left - right);
  const totalBytes = values.reduce((sum, value) => sum + value, 0);
  const severity = {};
  for (const label of SEVERITY_ORDER) {
    severity[label] = 0;
  }
  for (const flow of flows) {
    severity[flow.severity] += 1;
  }
  return {
    flows: flows.length,
    alerts: flows.reduce((sum, flow) => sum + flow.alert, 0),
    bytesTotal: totalBytes,
    bytesMean: flows.length === 0 ? 0 : Math.floor(totalBytes / flows.length),
    bytesMedian: medianBytes(values),
    bytesP95: percentile(values, 95),
    severity,
    protos: protoCounts(flows),
  };
}

function renderFlow(flow) {
  return ("FLOW id=" + flow.id + " src=" + flow.src + " dst=" + flow.dst + " proto=" + flow.proto +
    " bytes=" + flow.bytes + " port=" + flow.port + " score=" + flow.score +
    " severity=" + flow.severity);
}

function renderRank(position, flow) {
  return "RANK pos=" + position + " id=" + flow.id + " score=" + flow.score +
    " severity=" + flow.severity;
}

function renderReport(stats) {
  const severity = stats.severity;
  const protos = stats.protos;
  return ("REPORT flows=" + stats.flows + " alerts=" + stats.alerts +
    " bytes_total=" + stats.bytesTotal + " bytes_mean=" + stats.bytesMean +
    " bytes_median=" + stats.bytesMedian + " bytes_p95=" + stats.bytesP95 +
    " severity=CRITICAL:" + severity.CRITICAL + ",HIGH:" + severity.HIGH +
    ",MEDIUM:" + severity.MEDIUM + ",LOW:" + severity.LOW +
    " protos=icmp:" + protos.icmp + ",tcp:" + protos.tcp + ",udp:" + protos.udp);
}

module.exports = { medianBytes, percentile, computeStats, renderFlow, renderRank, renderReport };
