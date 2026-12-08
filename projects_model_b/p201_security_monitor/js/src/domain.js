"use strict";

const PROTO_BASE = { icmp: 8, tcp: 20, udp: 12 };
const SENSITIVE_PORTS = [22, 23, 445, 3389];
const SEVERITY_BANDS = [[3000, "CRITICAL"], [1500, "HIGH"], [600, "MEDIUM"], [0, "LOW"]];
const SEVERITY_ORDER = ["CRITICAL", "HIGH", "MEDIUM", "LOW"];
const ALERT_SCORE = 1500;
const SCORE_CAP = 10000;
const VOLUME_CAP = 4000;

function scoreFlow(proto, bytes, port) {
  const volume = Math.min(VOLUME_CAP, Math.floor(bytes / 1024) * 3);
  let portPoints = 0;
  if (port < 1024) {
    portPoints = 30;
  } else if (port >= 49152) {
    portPoints = 10;
  }
  const servicePoints = SENSITIVE_PORTS.includes(port) ? 150 : 0;
  return Math.min(SCORE_CAP, PROTO_BASE[proto] + volume + portPoints + servicePoints);
}

function severityFor(score) {
  for (const band of SEVERITY_BANDS) {
    if (score >= band[0]) {
      return band[1];
    }
  }
  return "LOW";
}

function alertFor(score) {
  return score >= ALERT_SCORE ? 1 : 0;
}

function createFlow(id, src, dst, proto, bytes, port) {
  const score = scoreFlow(proto, bytes, port);
  return { id, src, dst, proto, bytes, port, score, severity: severityFor(score), alert: alertFor(score) };
}

function rescoreFlow(flow, bytes) {
  const score = scoreFlow(flow.proto, bytes, flow.port);
  return Object.assign({}, flow, { bytes, score, severity: severityFor(score), alert: alertFor(score) });
}

function cloneFlow(flow) {
  return Object.assign({}, flow);
}

module.exports = {
  PROTO_BASE,
  SEVERITY_ORDER,
  scoreFlow,
  severityFor,
  alertFor,
  createFlow,
  rescoreFlow,
  cloneFlow,
};
