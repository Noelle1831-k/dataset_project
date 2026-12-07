"use strict";

const query = require("./query");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function statsLine(state) {
  const devices = query.allDevices(state);
  const total = devices.length;
  const active = query.countStatus(state, 0);
  const quarantined = query.countStatus(state, 1);
  let scans = 0;
  let riskSum = 0;
  let trustSum = 0;
  let maxRisk = 0;
  const risks = [];
  for (let i = 0; i < devices.length; i += 1) {
    const device = devices[i];
    scans += device.scans;
    riskSum += device.risk;
    trustSum += device.trust;
    risks.push(device.risk);
    if (device.risk > maxRisk) {
      maxRisk = device.risk;
    }
  }
  const riskAvg = total > 0 ? Math.floor(riskSum / total) : 0;
  const trustAvg = total > 0 ? Math.floor(trustSum / total) : 0;
  const median = medianOf(risks);
  return "STATS " + total + " " + active + " " + quarantined + " " +
    scans + " " + riskSum + " " + riskAvg + " " + trustAvg + " " +
    maxRisk + " " + median;
}

module.exports = { statsLine };
