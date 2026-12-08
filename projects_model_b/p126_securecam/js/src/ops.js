"use strict";

const {
  cleanId,
  cleanZone,
  parseInteger,
  parsePairs,
} = require("./lexer");
const {
  ALERT_LEVEL,
  buildCamera,
  cameraRisk,
  eventDelta,
  normalizeKind,
  normalizeStatus,
} = require("./domain");
const { createJournal } = require("./journal");
const { buildReport, renderCamera } = require("./metrics");
const { createRegistry } = require("./registry");
const { selectCameras } = require("./search");

function fail(code) {
  return [`ERR ${code}`];
}

function has(pairs, key) {
  return Object.prototype.hasOwnProperty.call(pairs, key);
}

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(args) {
    if (args.length !== 3) {
      return fail("ARG_COUNT");
    }
    const cid = cleanId(args[0]);
    if (cid === null) {
      return fail("BAD_ID");
    }
    const zone = cleanZone(args[1]);
    if (zone === null) {
      return fail("BAD_ZONE");
    }
    const priority = parseInteger(args[2]);
    if (priority === null) {
      return fail("BAD_NUMBER");
    }
    if (priority < 1 || priority > 5) {
      return fail("BAD_PRIORITY");
    }
    if (registry.get(cid) !== null) {
      return fail("DUPLICATE");
    }
    const camera = buildCamera(cid, zone, priority);
    journal.record("REGISTER", registry.snapshot());
    registry.add(camera);
    return [`OK REGISTER id=${cid} zone=${zone} priority=${priority}`];
  }

  function update(args) {
    if (args.length !== 3) {
      return fail("ARG_COUNT");
    }
    const cid = cleanId(args[0]);
    if (cid === null) {
      return fail("BAD_ID");
    }
    const status = normalizeStatus(args[1]);
    if (status === null) {
      return fail("BAD_STATUS");
    }
    const priority = parseInteger(args[2]);
    if (priority === null) {
      return fail("BAD_NUMBER");
    }
    if (priority < 1 || priority > 5) {
      return fail("BAD_PRIORITY");
    }
    const camera = registry.get(cid);
    if (camera === null) {
      return fail("NOT_FOUND");
    }
    journal.record("UPDATE", registry.snapshot());
    camera.status = status;
    camera.priority = priority;
    return [
      `OK UPDATE id=${cid} status=${status} priority=${priority} risk=${cameraRisk(camera)}`,
    ];
  }

  function event(args) {
    if (args.length !== 3) {
      return fail("ARG_COUNT");
    }
    const cid = cleanId(args[0]);
    if (cid === null) {
      return fail("BAD_ID");
    }
    const severity = parseInteger(args[1]);
    if (severity === null) {
      return fail("BAD_NUMBER");
    }
    if (severity < 1 || severity > 5) {
      return fail("BAD_RANGE");
    }
    const kind = normalizeKind(args[2]);
    if (kind === null) {
      return fail("BAD_KIND");
    }
    const camera = registry.get(cid);
    if (camera === null) {
      return fail("NOT_FOUND");
    }
    const before = cameraRisk(camera);
    journal.record("EVENT", registry.snapshot());
    camera.load += eventDelta(severity, kind);
    camera.events += 1;
    registry.totalEvents += 1;
    const after = cameraRisk(camera);
    if (before < ALERT_LEVEL && after >= ALERT_LEVEL) {
      camera.alerts += 1;
      registry.totalAlerts += 1;
    }
    return [
      `OK EVENT id=${cid} severity=${severity} kind=${kind} risk=${after} alerts=${camera.alerts}`,
    ];
  }

  function remove(args) {
    if (args.length !== 1) {
      return fail("ARG_COUNT");
    }
    const cid = cleanId(args[0]);
    if (cid === null) {
      return fail("BAD_ID");
    }
    if (registry.get(cid) === null) {
      return fail("NOT_FOUND");
    }
    journal.record("REMOVE", registry.snapshot());
    registry.remove(cid);
    return [`OK REMOVE id=${cid}`];
  }

  function rollback(args) {
    if (args.length !== 1) {
      return fail("ARG_COUNT");
    }
    const steps = parseInteger(args[0]);
    if (steps === null) {
      return fail("BAD_NUMBER");
    }
    if (steps < 1 || steps > 100) {
      return fail("BAD_RANGE");
    }
    if (journal.depth() === 0) {
      return fail("EMPTY");
    }
    if (!journal.canRollback(steps)) {
      return fail("RANGE");
    }
    const applied = journal.rollback(registry, steps);
    return [`OK ROLLBACK steps=${applied} remaining=${journal.depth()}`];
  }

  function filterCameras(args) {
    const parsed = parsePairs(
      args,
      ["zone", "status", "minrisk", "sort", "top"]
    );
    if (parsed.error !== null) {
      return fail(parsed.error);
    }
    const pairs = parsed.pairs;
    let zone = null;
    if (has(pairs, "zone") && pairs.zone !== "*") {
      zone = cleanZone(pairs.zone);
      if (zone === null) {
        return fail("BAD_ZONE");
      }
    }
    let status = null;
    if (has(pairs, "status") && pairs.status !== "*") {
      status = normalizeStatus(pairs.status);
      if (status === null) {
        return fail("BAD_STATUS");
      }
    }
    let minrisk = 0;
    if (has(pairs, "minrisk")) {
      minrisk = parseInteger(pairs.minrisk);
      if (minrisk === null) {
        return fail("BAD_NUMBER");
      }
      if (minrisk < 0 || minrisk > 1000) {
        return fail("BAD_RANGE");
      }
    }
    const sortMode = has(pairs, "sort") ? pairs.sort.toLowerCase() : "risk";
    if (!["risk", "id", "events"].includes(sortMode)) {
      return fail("BAD_SORT");
    }
    let top = 10;
    if (has(pairs, "top")) {
      top = parseInteger(pairs.top);
      if (top === null) {
        return fail("BAD_NUMBER");
      }
      if (top < 1 || top > 50) {
        return fail("BAD_RANGE");
      }
    }
    const chosen = selectCameras(
      registry.values(),
      zone,
      status,
      minrisk,
      sortMode,
      top
    );
    const lines = [`MATCH count=${chosen.length}`];
    for (let i = 0; i < chosen.length; i += 1) {
      lines.push(renderCamera(chosen[i]));
    }
    return lines;
  }

  function report(args) {
    if (args.length !== 0) {
      return fail("ARG_COUNT");
    }
    return [buildReport(registry)];
  }

  const handlers = {
    REGISTER: register,
    UPDATE: update,
    EVENT: event,
    REMOVE: remove,
    FILTER: filterCameras,
    REPORT: report,
    ROLLBACK: rollback,
  };

  function dispatch(command, args) {
    const handler = handlers[command];
    if (handler === undefined) {
      return { ok: false, lines: fail("UNKNOWN_COMMAND"), stop: false };
    }
    const lines = handler(args);
    const ok = lines.length === 0 || !lines[0].startsWith("ERR ");
    return { ok, lines, stop: false };
  }

  return { registry, journal, dispatch };
}

module.exports = { createEngine, fail };
