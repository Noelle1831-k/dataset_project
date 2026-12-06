"use strict";

const MAX_DEVICES = 256;
const MAX_VULNS = 512;
const MAX_ATTEMPTS = 1024;
const MAX_UNDO = 1024;
const BUDGET_START = 500;

function newState() {
  return {
    devices: [],
    vulns: [],
    attempts: [],
    undo: [],
    budget: BUDGET_START,
  };
}

function findDevice(state, devId) {
  const devices = state.devices;
  let i = 0;
  while (i < devices.length) {
    if (devices[i].id === devId) {
      return devices[i];
    }
    i += 1;
  }
  return null;
}

function findVuln(state, vulnId) {
  const vulns = state.vulns;
  let i = 0;
  while (i < vulns.length) {
    if (vulns[i].vid === vulnId) {
      return vulns[i];
    }
    i += 1;
  }
  return null;
}

function deviceVulns(state, devId) {
  const out = [];
  for (let i = 0; i < state.vulns.length; i += 1) {
    if (state.vulns[i].dev === devId) {
      out.push(state.vulns[i]);
    }
  }
  return out;
}

function openCount(state, devId) {
  let total = 0;
  for (let i = 0; i < state.vulns.length; i += 1) {
    const vuln = state.vulns[i];
    if (vuln.dev === devId && !vuln.patched) {
      total += 1;
    }
  }
  return total;
}

function patchedCount(state, devId) {
  let total = 0;
  for (let i = 0; i < state.vulns.length; i += 1) {
    const vuln = state.vulns[i];
    if (vuln.dev === devId && vuln.patched) {
      total += 1;
    }
  }
  return total;
}

function verdictCount(state, devId, verdict) {
  let total = 0;
  for (let i = 0; i < state.attempts.length; i += 1) {
    const att = state.attempts[i];
    if (att.dev === devId && att.verdict === verdict) {
      total += 1;
    }
  }
  return total;
}

function addDevice(state, devId, name, cls, crit) {
  if (state.devices.length >= MAX_DEVICES) {
    return false;
  }
  state.devices.push({ id: devId, name: name, cls: cls, crit: crit });
  return true;
}

function addVuln(state, devId, vulnId, sev, cvss) {
  if (state.vulns.length >= MAX_VULNS) {
    return false;
  }
  state.vulns.push({
    vid: vulnId,
    dev: devId,
    sev: sev,
    cvss: cvss,
    patched: false,
  });
  return true;
}

function dropVuln(state, vulnId) {
  let i = 0;
  while (i < state.vulns.length) {
    if (state.vulns[i].vid === vulnId) {
      state.vulns.splice(i, 1);
      return true;
    }
    i += 1;
  }
  return false;
}

function dropDevice(state, devId) {
  let i = 0;
  while (i < state.devices.length) {
    if (state.devices[i].id === devId) {
      state.devices.splice(i, 1);
      break;
    }
    i += 1;
  }
  state.vulns = state.vulns.filter((v) => v.dev !== devId);
  state.attempts = state.attempts.filter((a) => a.dev !== devId);
  return true;
}

function addAttempt(state, devId, verdict) {
  if (state.attempts.length >= MAX_ATTEMPTS) {
    return false;
  }
  state.attempts.push({ dev: devId, verdict: verdict });
  return true;
}

function dropLastAttempt(state, devId) {
  let i = state.attempts.length - 1;
  while (i >= 0) {
    if (state.attempts[i].dev === devId) {
      state.attempts.splice(i, 1);
      return true;
    }
    i -= 1;
  }
  return false;
}

module.exports = {
  MAX_DEVICES,
  MAX_VULNS,
  MAX_ATTEMPTS,
  MAX_UNDO,
  BUDGET_START,
  newState,
  findDevice,
  findVuln,
  deviceVulns,
  openCount,
  patchedCount,
  verdictCount,
  addDevice,
  addVuln,
  dropVuln,
  dropDevice,
  addAttempt,
  dropLastAttempt,
};
