"use strict";

function compareIds(left, right) {
  if (left.cid < right.cid) {
    return -1;
  }
  if (left.cid > right.cid) {
    return 1;
  }
  return 0;
}

function cloneCameras(cameras) {
  const cloned = Object.create(null);
  const keys = Object.keys(cameras);
  for (let i = 0; i < keys.length; i += 1) {
    const key = keys[i];
    const camera = cameras[key];
    cloned[key] = {
      cid: camera.cid,
      zone: camera.zone,
      priority: camera.priority,
      status: camera.status,
      load: camera.load,
      events: camera.events,
      alerts: camera.alerts,
    };
  }
  return cloned;
}

function createRegistry() {
  const registry = {
    cameras: Object.create(null),
    totalEvents: 0,
    totalAlerts: 0,
  };

  registry.add = (camera) => {
    registry.cameras[camera.cid] = camera;
    return camera;
  };

  registry.get = (cid) => registry.cameras[cid] || null;
  registry.remove = (cid) => {
    if (!Object.prototype.hasOwnProperty.call(registry.cameras, cid)) {
      return null;
    }
    const camera = registry.cameras[cid];
    delete registry.cameras[cid];
    return camera;
  };
  registry.size = () => Object.keys(registry.cameras).length;
  registry.values = () => {
    const values = [];
    const keys = Object.keys(registry.cameras).sort();
    for (let i = 0; i < keys.length; i += 1) {
      values.push(registry.cameras[keys[i]]);
    }
    return values;
  };

  registry.stateCounts = () => {
    let online = 0;
    let offline = 0;
    let tampered = 0;
    const cameras = registry.values();
    for (let i = 0; i < cameras.length; i += 1) {
      if (cameras[i].status === "ONLINE") {
        online += 1;
      } else if (cameras[i].status === "OFFLINE") {
        offline += 1;
      } else {
        tampered += 1;
      }
    }
    return { online, offline, tampered };
  };

  registry.snapshot = () => ({
    cameras: cloneCameras(registry.cameras),
    totalEvents: registry.totalEvents,
    totalAlerts: registry.totalAlerts,
  });

  registry.restore = (state) => {
    registry.cameras = cloneCameras(state.cameras);
    registry.totalEvents = state.totalEvents;
    registry.totalAlerts = state.totalAlerts;
  };

  registry.compareIds = compareIds;
  return registry;
}

module.exports = { createRegistry, compareIds };
