"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const metrics = require("./metrics");

const ENROLL_FIELDS = ["id", "type", "posture"];
const UPDATE_FIELDS = ["id", "posture"];
const THREAT_FIELDS = ["id", "sev"];
const SCAN_FIELDS = ["id", "depth"];

function failure(code) {
  return { ok: false, lines: ["ERR " + code], stop: false };
}

function createEngine(registry, journal) {
  let seq = 0;

  function bumpSeq() {
    seq += 1;
    return seq;
  }

  function decodeBound(fields, key, low, high) {
    const value = lexer.decodeInt(fields[key]);
    if (value === null) {
      return { value: null, err: "ARG" };
    }
    if (value < low || value > high) {
      return { value: null, err: "RANGE" };
    }
    return { value, err: null };
  }

  function enroll(fields) {
    const shapeErr = lexer.checkShape(fields, ENROLL_FIELDS, ENROLL_FIELDS);
    if (shapeErr !== null) {
      return failure(shapeErr);
    }
    const devId = lexer.decodeId(fields.id);
    if (devId === null) {
      return failure("ARG");
    }
    if (registry.has(devId)) {
      return failure("DUP");
    }
    const posture = decodeBound(fields, "posture", domain.POSTURE_MIN, domain.POSTURE_MAX);
    if (posture.err !== null) {
      return failure(posture.err);
    }
    if (!domain.isDeviceType(fields.type)) {
      return failure("ARG");
    }
    const device = domain.createDevice(devId, fields.type, posture.value, bumpSeq());
    journal.record(devId, null);
    registry.add(device);
    return { ok: true, lines: [`OK ENROLL id=${devId} risk=${device.risk}`], stop: false };
  }

  function update(fields) {
    const shapeErr = lexer.checkShape(fields, UPDATE_FIELDS, UPDATE_FIELDS);
    if (shapeErr !== null) {
      return failure(shapeErr);
    }
    const devId = lexer.decodeId(fields.id);
    if (devId === null) {
      return failure("ARG");
    }
    const device = registry.get(devId);
    if (device === null) {
      return failure("NOTFOUND");
    }
    const posture = decodeBound(fields, "posture", domain.POSTURE_MIN, domain.POSTURE_MAX);
    if (posture.err !== null) {
      return failure(posture.err);
    }
    journal.record(devId, domain.toState(device));
    domain.applyPosture(device, posture.value, bumpSeq());
    return { ok: true, lines: [`OK UPDATE id=${devId} risk=${device.risk}`], stop: false };
  }

  function threat(fields) {
    const shapeErr = lexer.checkShape(fields, THREAT_FIELDS, THREAT_FIELDS);
    if (shapeErr !== null) {
      return failure(shapeErr);
    }
    const devId = lexer.decodeId(fields.id);
    if (devId === null) {
      return failure("ARG");
    }
    const device = registry.get(devId);
    if (device === null) {
      return failure("NOTFOUND");
    }
    const sev = decodeBound(fields, "sev", domain.SEV_MIN, domain.SEV_MAX);
    if (sev.err !== null) {
      return failure(sev.err);
    }
    journal.record(devId, domain.toState(device));
    domain.applyThreat(device, sev.value, bumpSeq());
    return {
      ok: true,
      lines: [`OK THREAT id=${devId} risk=${device.risk} blocked=${device.blocked}`],
      stop: false,
    };
  }

  function scan(fields) {
    const shapeErr = lexer.checkShape(fields, SCAN_FIELDS, SCAN_FIELDS);
    if (shapeErr !== null) {
      return failure(shapeErr);
    }
    const devId = lexer.decodeId(fields.id);
    if (devId === null) {
      return failure("ARG");
    }
    const device = registry.get(devId);
    if (device === null) {
      return failure("NOTFOUND");
    }
    const depth = decodeBound(fields, "depth", domain.DEPTH_MIN, domain.DEPTH_MAX);
    if (depth.err !== null) {
      return failure(depth.err);
    }
    const profile = metrics.scanProfile(device, depth.value);
    return {
      ok: true,
      lines: [
        `SCAN id=${devId} exposure=${profile.exposure} verdict=${profile.verdict} coverage=${profile.coverage}`,
      ],
      stop: false,
    };
  }

  return { enroll, update, threat, scan, bumpSeq, currentSeq: () => seq };
}

module.exports = { createEngine, failure };
