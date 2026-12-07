"use strict";

const { ProtocolError, parseId, parsePairs, parseSource, parseUint, requireFields } = require("./lexer");
const { alertLine, cloneThreat, makeThreat, parseStatus, riskOf, shouldAlert, transitionAllowed } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

const UPDATE_KEYS = ["status", "severity", "confidence", "source"];

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function decodeStatus(token) {
    try {
      return parseStatus(token);
    } catch (err) {
      throw new ProtocolError("ARG");
    }
  }

  return {
    registry: registry,
    journal: journal,

    handleRegister(args) {
      const pairs = parsePairs(args, ["id", "severity", "confidence", "source"]);
      requireFields(pairs, ["id", "severity", "confidence", "source"]);
      const tid = parseId(pairs.id);
      if (registry.has(tid)) {
        throw new ProtocolError("EXISTS");
      }
      const severity = parseUint(pairs.severity, 1, 5);
      const confidence = parseUint(pairs.confidence, 0, 10000);
      const source = parseSource(pairs.source);
      const threat = makeThreat(tid, severity, confidence, source);
      registry.add(threat);
      const lines = [
        "OK REGISTERED id=" + tid + " risk=" + riskOf(threat) + " status=" + threat.status
      ];
      if (shouldAlert(threat)) {
        lines.push(alertLine(threat));
      }
      return lines;
    },

    handleUpdate(args) {
      if (args.length === 0) {
        throw new ProtocolError("ARG");
      }
      const tid = parseId(args[0]);
      const pairs = parsePairs(args.slice(1), UPDATE_KEYS);
      if (Object.keys(pairs).length === 0) {
        throw new ProtocolError("ARG");
      }
      const old = registry.get(tid);
      if (old === undefined) {
        throw new ProtocolError("NOTFOUND");
      }
      const fresh = cloneThreat(old);
      if (pairs.status !== undefined) {
        const wanted = decodeStatus(pairs.status);
        if (!transitionAllowed(old.status, wanted)) {
          throw new ProtocolError("TRANSITION");
        }
        fresh.status = wanted;
      }
      if (pairs.severity !== undefined) {
        fresh.severity = parseUint(pairs.severity, 1, 5);
      }
      if (pairs.confidence !== undefined) {
        fresh.confidence = parseUint(pairs.confidence, 0, 10000);
      }
      if (pairs.source !== undefined) {
        fresh.source = parseSource(pairs.source);
      }
      const unchanged = fresh.status === old.status && fresh.severity === old.severity &&
        fresh.confidence === old.confidence && fresh.source === old.source;
      if (unchanged) {
        return ["OK UNCHANGED id=" + tid + " risk=" + riskOf(fresh) +
          " status=" + fresh.status + " revision=" + old.revision];
      }
      journal.recordRestore(old);
      fresh.revision = old.revision + 1;
      registry.put(fresh);
      const lines = [
        "OK UPDATED id=" + tid + " risk=" + riskOf(fresh) + " status=" + fresh.status +
        " revision=" + fresh.revision
      ];
      if (shouldAlert(fresh)) {
        lines.push(alertLine(fresh));
      }
      return lines;
    },

    handleRemove(args) {
      if (args.length === 0) {
        throw new ProtocolError("ARG");
      }
      if (args.length > 1) {
        throw new ProtocolError("SYNTAX");
      }
      const tid = parseId(args[0]);
      const old = registry.get(tid);
      if (old === undefined) {
        throw new ProtocolError("NOTFOUND");
      }
      journal.recordDelete(old);
      registry.remove(tid);
      return ["OK REMOVED id=" + tid];
    },

    handleRollback(args) {
      if (args.length > 1) {
        throw new ProtocolError("SYNTAX");
      }
      const steps = args.length === 0 ? 1 : parseUint(args[0], 1, 50);
      if (journal.depth() === 0) {
        throw new ProtocolError("EMPTY");
      }
      const result = journal.rollback(registry, steps);
      return ["OK ROLLBACK applied=" + result.applied + " remaining=" + result.remaining];
    }
  };
}

module.exports = { createEngine };
