"use strict";

const {
  CAPACITY, MAX_FILES, MAX_SIZE, ERR_BAD_ARG, decodeInt, validId,
  requireKeys,
} = require("./lexer");
const { ROOT, checkLinkage, createFolder } = require("./domain");

function failure(code) {
  return { ok: false, lines: [code] };
}

function createOperationEngine(registry, journal) {
  function register(args) {
    const surface = requireKeys(args, ["id", "size", "files"], ["parent"]);
    if (surface) {
      return failure(surface);
    }
    const fid = args.id;
    const size = decodeInt(args.size, MAX_SIZE);
    const files = decodeInt(args.files, MAX_FILES);
    const parent = args.parent === undefined ? ROOT : args.parent;
    if (!validId(fid)) {
      return failure(ERR_BAD_ARG);
    }
    if (size === null || files === null) {
      return failure(ERR_BAD_ARG);
    }
    if (parent !== ROOT && !validId(parent)) {
      return failure(ERR_BAD_ARG);
    }
    if (registry.lookup(fid) !== undefined) {
      return failure("ERR EXISTS");
    }
    const linkage = checkLinkage(registry.lookup, fid, parent);
    if (linkage !== null) {
      return failure(linkage);
    }
    if (registry.count() >= CAPACITY) {
      return failure("ERR CAPACITY");
    }
    const folder = createFolder(fid, parent, size, files);
    registry.add(folder);
    journal.recordAdd(folder);
    return { ok: true, lines: [`OK REGISTER id=${fid} size=${size} files=${files} total=${registry.count()}`] };
  }

  function update(args) {
    const surface = requireKeys(args, ["id", "size", "files"]);
    if (surface) {
      return failure(surface);
    }
    const fid = args.id;
    const size = decodeInt(args.size, MAX_SIZE);
    const files = decodeInt(args.files, MAX_FILES);
    if (!validId(fid) || size === null || files === null) {
      return failure(ERR_BAD_ARG);
    }
    const folder = registry.lookup(fid);
    if (folder === undefined) {
      return failure("ERR NOT_FOUND");
    }
    const oldSize = folder.size;
    const oldFiles = folder.files;
    registry.update(fid, size, files);
    journal.recordUpdate(folder, oldSize, oldFiles);
    return { ok: true, lines: [`OK UPDATE id=${fid} size=${size} files=${files} total=${registry.count()}`] };
  }

  function remove(args) {
    const surface = requireKeys(args, ["id"]);
    if (surface) {
      return failure(surface);
    }
    const fid = args.id;
    if (!validId(fid)) {
      return failure(ERR_BAD_ARG);
    }
    const folder = registry.lookup(fid);
    if (folder === undefined) {
      return failure("ERR NOT_FOUND");
    }
    registry.remove(fid);
    journal.recordRemove(folder);
    return { ok: true, lines: [`OK REMOVE id=${fid} remaining=${registry.count()}`] };
  }

  function rollback(args) {
    const surface = requireKeys(args, ["n"]);
    if (surface) {
      return failure(surface);
    }
    const steps = decodeInt(args.n, 2048);
    if (steps === null) {
      return failure(ERR_BAD_ARG);
    }
    const result = journal.rollback(steps, registry);
    if (result.error !== null) {
      return failure(result.error);
    }
    return { ok: true, lines: [`OK ROLLBACK reverted=${result.reverted} journal=${journal.length()}`] };
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
