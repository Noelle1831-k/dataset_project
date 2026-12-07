"use strict";

const store = require("./store");

function createDevice(state, deviceId, trust) {
  if (store.deviceCount(state) >= store.MAX_DEVICES) {
    return { ok: false, line: "ERR LIMIT" };
  }
  if (store.findDevice(state, deviceId) !== null) {
    return { ok: false, line: "ERR EXISTS" };
  }
  state.devices[deviceId] = store.makeDevice(deviceId, trust);
  return { ok: true, line: "OK DEVICE " + deviceId + " " + trust };
}

function scanDevice(state, deviceId, severity, duration) {
  const device = store.findDevice(state, deviceId);
  if (device === null) {
    return { ok: false, line: "ERR NOTFOUND" };
  }
  const gain = severity * 2 + Math.floor(duration / 50);
  device.risk = Math.min(1000, device.risk + gain);
  const loss = Math.floor(severity / 3);
  device.trust = Math.max(0, device.trust - loss);
  device.scans += 1;
  device.lastSev = severity;
  store.refreshStatus(device);
  const line = "OK SCAN " + deviceId + " " + device.trust + " " +
    device.risk + " " + device.status + " " + device.scans;
  return { ok: true, line: line };
}

function patchTrust(state, deviceId, delta) {
  const device = store.findDevice(state, deviceId);
  if (device === null) {
    return { ok: false, line: "ERR NOTFOUND" };
  }
  let adjusted = device.trust + delta;
  if (adjusted > 1000) {
    adjusted = 1000;
  } else if (adjusted < 0) {
    adjusted = 0;
  }
  device.trust = adjusted;
  store.refreshStatus(device);
  const line = "OK PATCH " + deviceId + " " + device.trust + " " +
    device.risk + " " + device.status;
  return { ok: true, line: line };
}

module.exports = { createDevice, scanDevice, patchTrust };
