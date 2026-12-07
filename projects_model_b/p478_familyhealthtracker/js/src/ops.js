"use strict";

const { METRIC_NAMES, buildMember, roleFromText } = require("./domain");
const {
  exactKeys, parseDecimal10, parseInteger, validId, validName,
} = require("./lexer");
const { MAX_MEMBERS } = require("./registry");

function typedField(field, text) {
  if (field === "name" && validName(text)) {
    return text;
  }
  if (field === "role") {
    return roleFromText(text);
  }
  if (field === "weight") {
    return parseDecimal10(text, 100, 5000);
  }
  if (field === "height") {
    return parseInteger(text, 30, 250);
  }
  if (field === "goal") {
    return parseInteger(text, 0, 50000);
  }
  return undefined;
}

function assignField(member, field, value) {
  if (field === "weight") {
    member.weight10 = value;
  } else if (field === "height") {
    member.heightCm = value;
  } else {
    member[field] = value;
  }
}

function createOperationEngine(repository, journal) {
  function register(args) {
    if (!exactKeys(args, ["id", "name", "age", "role", "weight", "height"], ["goal"])) {
      return "ERR SYNTAX";
    }
    const memberId = args.id;
    if (!validId(memberId) || !validName(args.name)) {
      return "ERR BAD_ARG";
    }
    const age = parseInteger(args.age, 0, 120);
    const role = roleFromText(args.role);
    const weight10 = parseDecimal10(args.weight, 100, 5000);
    const height = parseInteger(args.height, 30, 250);
    const goal = parseInteger(args.goal === undefined ? "8000" : args.goal, 0, 50000);
    if ([age, role, weight10, height, goal].some((value) => value === undefined)) {
      return "ERR BAD_ARG";
    }
    if (repository.getMember(memberId) !== undefined) {
      return "ERR DUPLICATE";
    }
    if (repository.memberCount() >= MAX_MEMBERS) {
      return "ERR FULL";
    }
    journal.record("REGISTER", repository.snapshot());
    repository.addMember(buildMember(memberId, args.name, age, role,
      weight10, height, goal));
    return `OK REGISTERED id=${memberId} role=${args.role}`;
  }

  function update(args) {
    if (!exactKeys(args, ["id", "field", "value"])) {
      return "ERR SYNTAX";
    }
    const member = repository.getMember(args.id);
    if (member === undefined) {
      return "ERR NOT_FOUND";
    }
    const value = typedField(args.field, args.value);
    if (value === undefined) {
      return "ERR BAD_ARG";
    }
    journal.record("UPDATE", repository.snapshot());
    assignField(member, args.field, value);
    return `OK UPDATED id=${member.id} field=${args.field}`;
  }

  function remove(args) {
    if (!exactKeys(args, ["id"])) {
      return "ERR SYNTAX";
    }
    const member = repository.getMember(args.id);
    if (member === undefined) {
      return "ERR NOT_FOUND";
    }
    journal.record("REMOVE", repository.snapshot());
    repository.removeMember(member.id);
    return `OK REMOVED id=${member.id}`;
  }

  function log(args) {
    if (!exactKeys(args, ["id", "metric", "value", "day"])) {
      return "ERR SYNTAX";
    }
    const member = repository.getMember(args.id);
    if (member === undefined) {
      return "ERR NOT_FOUND";
    }
    const metric = args.metric;
    const day = parseInteger(args.day, 1, 365);
    if (!METRIC_NAMES.includes(metric) || day === undefined) {
      return "ERR BAD_ARG";
    }
    let parsed;
    if (metric === "weight") {
      parsed = parseDecimal10(args.value, 100, 5000);
    } else if (metric === "height") {
      parsed = parseInteger(args.value, 30, 250);
    } else if (metric === "steps") {
      parsed = parseInteger(args.value, 0, 50000);
    } else if (metric === "bp_sys") {
      parsed = parseInteger(args.value, 50, 250);
    } else {
      parsed = parseInteger(args.value, 30, 150);
    }
    if (parsed === undefined) {
      return "ERR BAD_ARG";
    }
    journal.record("LOG", repository.snapshot());
    if (metric === "weight") {
      member.weight10 = parsed;
    } else if (metric === "height") {
      member.heightCm = parsed;
    } else if (metric === "steps") {
      member.steps = parsed;
    } else if (metric === "bp_sys") {
      member.bpSys = parsed;
    } else {
      member.bpDia = parsed;
    }
    member.logs += 1;
    return `OK LOG id=${member.id} metric=${metric} value=${args.value} day=${day}`;
  }

  function schedule(args) {
    if (!exactKeys(args, ["id", "kind", "day", "title"])) {
      return "ERR SYNTAX";
    }
    const member = repository.getMember(args.id);
    if (member === undefined) {
      return "ERR NOT_FOUND";
    }
    if (!["appt", "med"].includes(args.kind) || !validName(args.title)) {
      return "ERR BAD_ARG";
    }
    const day = parseInteger(args.day, 1, 365);
    if (day === undefined) {
      return "ERR BAD_ARG";
    }
    for (const row of repository.appointmentsFor(member.id)) {
      if (row.kind === args.kind && row.day === day && row.title === args.title) {
        return "ERR DUPLICATE";
      }
    }
    journal.record("SCHEDULE", repository.snapshot());
    const row = repository.schedule(member.id, args.kind, day, args.title);
    return `OK SCHEDULED seq=${row.seq} id=${member.id} kind=${row.kind} day=${row.day} title=${row.title}`;
  }

  function rollback(args) {
    if (!exactKeys(args, ["steps"])) {
      return "ERR SYNTAX";
    }
    const steps = parseInteger(args.steps, 1, 64);
    if (steps === undefined) {
      return "ERR BAD_ARG";
    }
    const entry = journal.undo(steps);
    if (entry === null) {
      return "ERR EMPTY";
    }
    repository.restore(entry.snapshot);
    return `OK ROLLBACK steps=${steps} label=${entry.label} members=${repository.memberCount()}`;
  }

  return { register, update, remove, log, schedule, rollback };
}

module.exports = { createOperationEngine };
