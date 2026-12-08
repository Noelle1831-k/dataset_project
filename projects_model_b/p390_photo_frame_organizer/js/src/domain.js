// Frame entities, immutable ids, defaults, and canonical metadata rendering.

const { ParseError, decodeInt, decodeToken } = require("./lexer");

const STATUS_ACTIVE = "active";
const STATUS_RETIRED = "retired";
const STATUSES = [STATUS_ACTIVE, STATUS_RETIRED];
const MUTABLE_FIELDS = ["name", "theme", "width", "height", "rating", "status", "tags"];

function makeId(value) {
  const ident = decodeToken(value, 16);
  if (/^[a-z0-9]/i.test(ident)) return ident;
  throw new ParseError("ARG");
}

function makeTags(raw) {
  if (raw === "") return [];
  const parts = raw.split(",");
  if (parts.length > 8) throw new ParseError("ARG");
  const seen = Object.create(null);
  const tags = [];
  for (const part of parts) {
    const tag = decodeToken(part, 12);
    if (!Object.prototype.hasOwnProperty.call(seen, tag)) {
      seen[tag] = true;
      tags.push(tag);
    }
  }
  tags.sort();
  return tags;
}

function createFrame(fields) {
  return { id: fields.id, name: fields.name, theme: fields.theme,
    width: fields.width, height: fields.height, rating: fields.rating,
    status: fields.status, tags: fields.tags.slice() };
}

function frameArea(frame) {
  return frame.width * frame.height;
}

function cloneFrame(frame) {
  return createFrame(frame);
}

function frameRecord(frame) {
  return `FRAME id=${frame.id} name=${frame.name} theme=${frame.theme} ` +
    `width=${frame.width} height=${frame.height} rating=${frame.rating} ` +
    `status=${frame.status} tags=${frame.tags.join(",")}`;
}

function buildFrame(pairs) {
  const required = ["id", "name", "theme", "width", "height", "rating"];
  for (const field of required) {
    if (!Object.prototype.hasOwnProperty.call(pairs, field)) throw new ParseError("ARG");
  }
  const allowed = required.concat(["status", "tags"]);
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) throw new ParseError("ARG");
  }
  const status = pairs.status === undefined ? STATUS_ACTIVE : pairs.status;
  if (!STATUSES.includes(status)) throw new ParseError("ARG");
  return createFrame({
    id: makeId(pairs.id),
    name: decodeToken(pairs.name, 24),
    theme: decodeToken(pairs.theme, 16),
    width: decodeInt(pairs.width, 1, 2000),
    height: decodeInt(pairs.height, 1, 2000),
    rating: decodeInt(pairs.rating, 0, 100),
    status,
    tags: makeTags(pairs.tags === undefined ? "" : pairs.tags),
  });
}

function applyUpdate(frame, pairs) {
  if (pairs.id === undefined) throw new ParseError("ARG");
  const allowed = ["id"].concat(MUTABLE_FIELDS);
  for (const key of Object.keys(pairs)) {
    if (!allowed.includes(key)) throw new ParseError("ARG");
  }
  if (Object.keys(pairs).length === 1) throw new ParseError("ARG");
  const changed = cloneFrame(frame);
  if (pairs.name !== undefined) changed.name = decodeToken(pairs.name, 24);
  if (pairs.theme !== undefined) changed.theme = decodeToken(pairs.theme, 16);
  if (pairs.width !== undefined) changed.width = decodeInt(pairs.width, 1, 2000);
  if (pairs.height !== undefined) changed.height = decodeInt(pairs.height, 1, 2000);
  if (pairs.rating !== undefined) changed.rating = decodeInt(pairs.rating, 0, 100);
  if (pairs.status !== undefined) {
    if (!STATUSES.includes(pairs.status)) throw new ParseError("ARG");
    changed.status = pairs.status;
  }
  if (pairs.tags !== undefined) changed.tags = makeTags(pairs.tags);
  return changed;
}

module.exports = { STATUS_ACTIVE, STATUS_RETIRED, STATUSES, MUTABLE_FIELDS,
  makeId, makeTags, createFrame, cloneFrame, frameArea, frameRecord, buildFrame,
  applyUpdate };
