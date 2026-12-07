"use strict";

const ROOT = "ROOT";
const ALERT_BYTES = 1048576;
const MAX_DEPTH = 32;

function createFolder(fid, parent, size, files) {
  return { fid, parent, size, files };
}

function copyFolder(folder) {
  return createFolder(folder.fid, folder.parent, folder.size, folder.files);
}

function parentLabel(parent) {
  return parent || ROOT;
}

function isAlerting(folder) {
  return folder.size >= ALERT_BYTES;
}

function checkLinkage(lookup, fid, parent) {
  if (parent === ROOT) {
    return null;
  }
  if (parent === fid) {
    return "ERR CYCLE";
  }
  if (lookup(parent) === undefined) {
    return "ERR NOT_FOUND";
  }
  let node = parent;
  let hops = 0;
  while (node !== ROOT) {
    const entry = lookup(node);
    if (entry === undefined) {
      return null;
    }
    if (entry.parent === fid) {
      return "ERR CYCLE";
    }
    node = entry.parent;
    hops += 1;
    if (hops > MAX_DEPTH) {
      return "ERR CYCLE";
    }
  }
  return null;
}

function depthOf(lookup, parent) {
  let depth = 0;
  let node = parent;
  while (node !== ROOT && node) {
    const entry = lookup(node);
    if (entry === undefined) {
      break;
    }
    depth += 1;
    node = entry.parent;
    if (depth > MAX_DEPTH) {
      break;
    }
  }
  return depth;
}

module.exports = {
  ROOT, ALERT_BYTES, MAX_DEPTH, createFolder, copyFolder,
  parentLabel, isAlerting, checkLinkage, depthOf,
};
