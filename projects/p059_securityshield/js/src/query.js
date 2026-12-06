"use strict";

const ranking = require("./ranking");
const store = require("./store");

function select(state, cls) {
  const out = [];
  for (let i = 0; i < state.devices.length; i += 1) {
    const dev = state.devices[i];
    if (cls === "ALL" || dev.cls === cls) {
      out.push(dev);
    }
  }
  return out;
}

function byId(a, b) {
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function renderList(state, cls) {
  const chosen = select(state, cls);
  chosen.sort(byId);
  const lines = ["LIST " + chosen.length];
  for (let i = 0; i < chosen.length; i += 1) {
    const dev = chosen[i];
    const score = ranking.scoreDevice(state, dev);
    const opens = store.openCount(state, dev.id);
    lines.push(dev.id + " " + dev.cls + " " + dev.crit + " " + score + " " + opens);
  }
  return lines;
}

function byOpenOrder(a, b) {
  if (a.sev !== b.sev) {
    return b.sev - a.sev;
  }
  if (a.cvss !== b.cvss) {
    return b.cvss - a.cvss;
  }
  if (a.vid < b.vid) {
    return -1;
  }
  if (a.vid > b.vid) {
    return 1;
  }
  return 0;
}

function renderOpen(state, devId) {
  const vulns = store.deviceVulns(state, devId);
  const opens = [];
  for (let i = 0; i < vulns.length; i += 1) {
    if (!vulns[i].patched) {
      opens.push(vulns[i]);
    }
  }
  opens.sort(byOpenOrder);
  const lines = ["OPEN " + opens.length];
  for (let i = 0; i < opens.length; i += 1) {
    const vuln = opens[i];
    lines.push(vuln.vid + " " + vuln.sev + " " + vuln.cvss);
  }
  return lines;
}

module.exports = { select, renderList, renderOpen };
