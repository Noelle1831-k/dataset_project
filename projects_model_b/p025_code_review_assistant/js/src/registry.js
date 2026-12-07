"use strict";

function createRegistry() {
  return { files: new Map(), issues: new Map() };
}

function addFile(registry, record) {
  if (registry.files.has(record.id)) throw new Error("DUP");
  registry.files.set(record.id, record);
}

function addIssue(registry, record) {
  if (registry.issues.has(record.id)) throw new Error("DUP");
  registry.issues.set(record.id, record);
}

function getFile(registry, fileId) {
  if (!registry.files.has(fileId)) throw new Error("NOTFOUND");
  return registry.files.get(fileId);
}

function getIssue(registry, issueId) {
  if (!registry.issues.has(issueId)) throw new Error("NOTFOUND");
  return registry.issues.get(issueId);
}

function dropIssue(registry, issueId) {
  if (!registry.issues.has(issueId)) throw new Error("NOTFOUND");
  registry.issues.delete(issueId);
}

function cloneRegistry(registry) {
  const copy = createRegistry();
  for (const record of registry.files.values()) copy.files.set(record.id, { ...record });
  for (const record of registry.issues.values()) copy.issues.set(record.id, { ...record });
  return copy;
}

function counts(registry) { return [registry.files.size, registry.issues.size]; }

module.exports = { createRegistry, addFile, addIssue, getFile, getIssue, dropIssue, cloneRegistry, counts };
