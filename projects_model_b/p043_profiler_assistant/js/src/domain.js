"use strict";

const METRIC_NAMES = ["cpu", "mem", "io", "calls"];
const ALERT_THRESHOLD = 500000;

class Profile {
  constructor(id, cpu, mem, io, calls) {
    this.id = id;
    this.cpu = cpu;
    this.mem = mem;
    this.io = io;
    this.calls = calls;
  }

  total() {
    return this.cpu + this.mem + this.io;
  }

  hotspot() {
    return 4 * this.cpu + 2 * this.mem + this.io + 3 * this.calls;
  }

  metric(name) {
    return name === "total" ? this.total() : this[name];
  }

  withMetric(name, value) {
    const values = {
      cpu: this.cpu, mem: this.mem, io: this.io, calls: this.calls,
    };
    values[name] = value;
    return buildProfile(this.id, values.cpu, values.mem, values.io, values.calls);
  }
}

function buildProfile(id, cpu, mem, io, calls) {
  if (!id || id.length > 16 || Math.min(cpu, mem, io) < 0 || calls < 1) {
    throw new Error("bad profile");
  }
  return new Profile(id, cpu, mem, io, calls);
}

function alertLine(profile) {
  if (profile.hotspot() < ALERT_THRESHOLD) return null;
  return `ALERT id=${profile.id} hotspot=${profile.hotspot()}`;
}

module.exports = { METRIC_NAMES, ALERT_THRESHOLD, Profile, buildProfile, alertLine };
