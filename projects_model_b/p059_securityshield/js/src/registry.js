"use strict";

const { restoreDevice } = require("./domain");

function createRegistry() {
  const devices = new Map();

  function size() {
    return devices.size;
  }

  function has(id) {
    return devices.has(id);
  }

  function get(id) {
    return devices.get(id);
  }

  function add(device) {
    devices.set(device.id, device);
  }

  function replace(device) {
    devices.set(device.id, device);
  }

  function remove(id) {
    const previous = devices.get(id);
    devices.delete(id);
    return previous;
  }

  function restore(snapshot) {
    const device = restoreDevice(snapshot);
    devices.set(device.id, device);
  }

  function allDevices() {
    return Array.from(devices.values());
  }

  function statusCounts() {
    const counts = { active: 0, quarantined: 0, offline: 0 };
    for (const device of devices.values()) {
      counts[device.status] += 1;
    }
    return counts;
  }

  return { size, has, get, add, replace, remove, restore, allDevices, statusCounts };
}

module.exports = { createRegistry };
