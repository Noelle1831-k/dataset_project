"use strict";

// Meeting record factories, field decoders and lifecycle invariants.
const { InputError, parseDate, parseIntStrict, validName } = require("./lexer");

const STATUSES = Object.freeze(["draft", "held", "closed"]);
const MUTABLE_FIELDS = Object.freeze([
  "title", "dept", "owner", "date", "duration", "attendees",
  "actions", "decisions", "status",
]);
const REGISTER_KEYS = Object.freeze(["id", "title", "dept", "date", "duration", "attendees"]);

function score(record) {
  return Math.floor(
    (600 * record.actions + 400 * record.decisions + 25 * record.attendees) * 1000 /
    (record.duration + 30),
  );
}

function density(record) {
  return Math.floor(record.actions * 10000 / record.duration);
}

function cloneRecord(record) {
  return { ...record };
}

function row(record) {
  return `ROW id=${record.id} title=${record.title} dept=${record.dept} owner=${record.owner} ` +
    `date=${String(record.date).padStart(8, "0")} duration=${record.duration} ` +
    `attendees=${record.attendees} actions=${record.actions} decisions=${record.decisions} ` +
    `status=${record.status} version=${record.version} score=${score(record)}`;
}

function detail(record) {
  return `id=${record.id} title=${record.title} dept=${record.dept} owner=${record.owner} ` +
    `date=${String(record.date).padStart(8, "0")} duration=${record.duration} ` +
    `attendees=${record.attendees} actions=${record.actions} decisions=${record.decisions} ` +
    `status=${record.status} version=${record.version}`;
}

function parseField(name, text) {
  switch (name) {
    case "id":
      return validName(text, 16);
    case "title":
      return validName(text, 32);
    case "dept":
      return validName(text, 24);
    case "owner":
      return validName(text, 24);
    case "date":
      return parseDate(text);
    case "duration":
      return parseIntStrict(text, 1, 1440);
    case "attendees":
      return parseIntStrict(text, 1, 500);
    case "actions":
    case "decisions":
      return parseIntStrict(text, 0, 100000);
    case "status":
      if (!STATUSES.includes(text)) {
        throw new InputError("ARG", "bad-status");
      }
      return text;
    default:
      throw new InputError("ARG", "unknown-field");
  }
}

function buildRecord(args) {
  for (const key of Object.keys(args)) {
    if (!REGISTER_KEYS.includes(key) && !["owner", "actions", "decisions"].includes(key)) {
      throw new InputError("ARG", "unknown-register-field");
    }
  }
  for (const key of REGISTER_KEYS) {
    if (!Object.prototype.hasOwnProperty.call(args, key)) {
      throw new InputError("ARG", "missing-field");
    }
  }
  const values = {};
  for (const key of REGISTER_KEYS) {
    values[key] = parseField(key, args[key]);
  }
  return {
    id: values.id,
    title: values.title,
    dept: values.dept,
    owner: validName(args.owner === undefined ? "na" : args.owner, 24),
    date: values.date,
    duration: values.duration,
    attendees: values.attendees,
    actions: parseIntStrict(args.actions === undefined ? "0" : args.actions, 0, 100000),
    decisions: parseIntStrict(args.decisions === undefined ? "0" : args.decisions, 0, 100000),
    status: "draft",
    version: 1,
  };
}

function applyUpdate(record, args) {
  if (record.status === "closed") {
    throw new InputError("LOCKED", "closed-record");
  }
  const changes = {};
  for (const key of Object.keys(args)) {
    if (key === "id") {
      throw new InputError("ARG", "id-immutable");
    }
    if (!MUTABLE_FIELDS.includes(key)) {
      throw new InputError("ARG", "unknown-update-field");
    }
    changes[key] = parseField(key, args[key]);
  }
  if (Object.keys(changes).length === 0) {
    throw new InputError("ARG", "no-update-fields");
  }
  if (changes.status !== undefined) {
    const nxt = changes.status;
    const legal = (record.status === "draft" && nxt === "held") ||
      (record.status === "held" && nxt === "closed");
    if (!legal) {
      throw new InputError("TRANSITION", "status-order");
    }
  }
  return { ...record, ...changes, version: record.version + 1 };
}

module.exports = {
  STATUSES,
  MUTABLE_FIELDS,
  score,
  density,
  cloneRecord,
  row,
  detail,
  parseField,
  buildRecord,
  applyUpdate,
};
