"use strict";

const lex = require("./lexer");

const STATUS_ACTIVE = "active";
const STATUS_ARCHIVED = "archived";
const DEFAULT_TIER = "misc";
const MAX_ENTITIES = 128;

function createEntity(fields) {
  return {
    id: fields.id,
    path: fields.path,
    tier: fields.tier,
    bytes: fields.bytes,
    files: fields.files,
    depth: fields.depth,
    status: fields.status,
  };
}

function cloneEntity(entity) {
  return createEntity(entity);
}

function checkInvariants(entity) {
  const ok = entity.id.length >= 1 && entity.id.length <= 32
    && entity.path.startsWith("/")
    && entity.bytes >= 0 && entity.bytes <= lex.BYTES_MAX
    && entity.files >= 0 && entity.files <= lex.FILES_MAX
    && entity.depth >= 0 && entity.depth <= lex.DEPTH_MAX
    && (entity.status === STATUS_ACTIVE || entity.status === STATUS_ARCHIVED);
  if (!ok) {
    throw new lex.ParseError("RANGE", "entity invariant");
  }
  return true;
}

function buildEntity(pairs) {
  for (const key of ["id", "path", "bytes", "files"]) {
    if (!Object.prototype.hasOwnProperty.call(pairs, key)) {
      throw new lex.ParseError("ARG_REQUIRED", "missing " + key);
    }
  }
  const entity = createEntity({
    id: lex.toId(pairs.id),
    path: lex.toPath(pairs.path),
    tier: lex.toTier(pairs.tier === undefined ? DEFAULT_TIER : pairs.tier),
    bytes: lex.toInt(pairs.bytes, "bytes", 0, lex.BYTES_MAX),
    files: lex.toInt(pairs.files, "files", 0, lex.FILES_MAX),
    depth: lex.toInt(pairs.depth === undefined ? "0" : pairs.depth, "depth", 0, lex.DEPTH_MAX),
    status: lex.toStatus(pairs.status === undefined ? STATUS_ACTIVE : pairs.status),
  });
  checkInvariants(entity);
  return entity;
}

function updatedEntity(base, pairs) {
  const touched = Object.keys(pairs).filter((key) => key !== "id");
  if (touched.length === 0) {
    throw new lex.ParseError("ARG_REQUIRED", "nothing to update");
  }
  const entity = cloneEntity(base);
  if (pairs.bytes !== undefined) {
    entity.bytes = lex.toInt(pairs.bytes, "bytes", 0, lex.BYTES_MAX);
  }
  if (pairs.files !== undefined) {
    entity.files = lex.toInt(pairs.files, "files", 0, lex.FILES_MAX);
  }
  if (pairs.depth !== undefined) {
    entity.depth = lex.toInt(pairs.depth, "depth", 0, lex.DEPTH_MAX);
  }
  if (pairs.tier !== undefined) {
    entity.tier = lex.toTier(pairs.tier);
  }
  if (pairs.status !== undefined) {
    entity.status = lex.toStatus(pairs.status);
  }
  checkInvariants(entity);
  return entity;
}

function shareBp(bytes, total) {
  if (total <= 0) {
    return 0;
  }
  return Math.floor((bytes * 10000) / total);
}

function isArchived(entity) {
  return entity.status === STATUS_ARCHIVED;
}

module.exports = {
  DEFAULT_TIER, MAX_ENTITIES, STATUS_ACTIVE, STATUS_ARCHIVED,
  buildEntity, checkInvariants, cloneEntity, createEntity, isArchived, shareBp, updatedEntity,
};
