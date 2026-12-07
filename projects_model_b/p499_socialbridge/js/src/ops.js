"use strict";

const {
  ROLE_PRO, ROLE_STUDENT, MAX_YOE, MAX_CAPACITY, buildProfile, buildRequest,
} = require("./domain");
const { ProtocolError, decodeInt, decodeEnum, decodeWord, requireKeys } = require("./lexer");

function createOperations(registry, journal) {
  function commit(label) {
    journal.record(registry.snapshot(), label);
  }

  function register(args) {
    requireKeys(args, ["id", "name", "role", "field", "city"], ["yoe", "capacity"]);
    const uid = decodeWord(args.id, 16);
    const name = decodeWord(args.name, 24);
    const role = decodeEnum(args.role, [ROLE_STUDENT, ROLE_PRO]);
    const field = decodeWord(args.field, 16);
    const city = decodeWord(args.city, 16);
    let yoe = 0;
    let capacity = 0;
    if (role === ROLE_PRO) {
      yoe = decodeInt(args.yoe === undefined ? "0" : args.yoe, 0, MAX_YOE);
      capacity = decodeInt(args.capacity === undefined ? "1" : args.capacity, 0, MAX_CAPACITY);
    } else {
      yoe = args.yoe === undefined ? 0 : decodeInt(args.yoe, 0, 0);
      capacity = args.capacity === undefined ? 0 : decodeInt(args.capacity, 0, 0);
    }
    if (registry.getUser(uid) !== undefined) return "ERR EXISTS";
    const profile = buildProfile(uid, name, role, field, city, yoe, capacity);
    commit("REGISTER");
    registry.addUser(profile);
    return `OK REGISTER id=${uid} role=${role} yoe=${yoe} capacity=${capacity}`;
  }

  function update(args) {
    requireKeys(args, ["id"], ["field", "city", "yoe", "capacity"]);
    const uid = decodeWord(args.id, 16);
    const current = registry.getUser(uid);
    if (current === undefined) return "ERR NOTFOUND";
    if (!["field", "city", "yoe", "capacity"].some((key) => key in args)) {
      throw new ProtocolError("BAD_ARG");
    }
    const candidate = { ...current };
    if (args.field !== undefined) candidate.field = decodeWord(args.field, 16);
    if (args.city !== undefined) candidate.city = decodeWord(args.city, 16);
    if (args.yoe !== undefined) candidate.yoe = decodeInt(args.yoe, 0, MAX_YOE);
    if (args.capacity !== undefined) candidate.capacity = decodeInt(args.capacity, 0, MAX_CAPACITY);
    if (candidate.role === ROLE_STUDENT && (candidate.yoe !== 0 || candidate.capacity !== 0)) {
      throw new ProtocolError("BAD_ARG");
    }
    commit("UPDATE");
    registry.replaceUser(candidate);
    return `OK UPDATE id=${uid} field=${candidate.field} city=${candidate.city} ` +
      `yoe=${candidate.yoe} capacity=${candidate.capacity}`;
  }

  function remove(args) {
    requireKeys(args, ["id"]);
    const uid = decodeWord(args.id, 16);
    if (registry.getUser(uid) === undefined) return "ERR NOTFOUND";
    commit("REMOVE");
    const dropped = registry.removeUser(uid);
    return `OK REMOVE id=${uid} requests=${dropped}`;
  }

  function requestMentor(args) {
    const mentorId = decodeWord(args.mentor, 16);
    const menteeId = decodeWord(args.mentee, 16);
    const mentor = registry.getUser(mentorId);
    const mentee = registry.getUser(menteeId);
    if (mentor === undefined || mentee === undefined) return "ERR NOTFOUND";
    if (mentor.role !== ROLE_PRO || mentee.role !== ROLE_STUDENT) return "ERR BAD_ARG";
    if (!mentor.active || !mentee.active) return "ERR STATE";
    if (registry.pairRequest(mentorId, menteeId) !== undefined) return "ERR EXISTS";
    if (registry.acceptedFor(mentorId) >= mentor.capacity) return "ERR CAPACITY";
    const rid = registry.nextRequestId();
    commit("REQUEST");
    registry.addRequest(buildRequest(rid, mentorId, menteeId));
    return `OK REQUEST rid=${rid} status=pending mentor=${mentorId} mentee=${menteeId}`;
  }

  function resolveMentor(args, action) {
    const rid = decodeWord(args.req, 16);
    const request = registry.getRequest(rid);
    if (request === undefined) return "ERR NOTFOUND";
    if (request.status !== "pending") return "ERR STATE";
    const mentor = registry.getUser(request.mentor);
    const mentee = registry.getUser(request.mentee);
    if (mentor === undefined || mentee === undefined) return "ERR STATE";
    let status = "declined";
    if (action === "accept") {
      if (!mentor.active || !mentee.active) return "ERR STATE";
      if (registry.acceptedFor(mentor.id) >= mentor.capacity) return "ERR CAPACITY";
      status = "accepted";
    }
    commit("RESOLVE");
    request.status = status;
    return `OK RESOLVE rid=${rid} status=${status} mentor=${request.mentor} mentee=${request.mentee}`;
  }

  function mentor(args) {
    requireKeys(args, ["action"], ["mentor", "mentee", "req"]);
    const action = decodeEnum(args.action, ["request", "accept", "decline"]);
    if (action === "request") {
      requireKeys(args, ["action", "mentor", "mentee"]);
      return requestMentor(args);
    }
    requireKeys(args, ["action", "req"]);
    return resolveMentor(args, action);
  }

  function rollback(args) {
    requireKeys(args, ["steps"]);
    const steps = decodeInt(args.steps, 1, 100000);
    if (journal.size() === 0) return "ERR EMPTY";
    if (!journal.canRewind(steps)) return "ERR RANGE";
    const snapshot = journal.rewind(steps);
    registry.restore(snapshot);
    return `OK ROLLBACK steps=${steps} users=${Object.keys(registry.users).length} ` +
      `requests=${Object.keys(registry.requests).length}`;
  }

  return { register, update, remove, mentor, rollback, commit };
}

module.exports = { createOperations };
