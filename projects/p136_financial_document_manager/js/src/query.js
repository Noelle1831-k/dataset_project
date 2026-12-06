const { parseTypeOrAll } = require("./parser");

function matchesType(doc, dtype) {
  return dtype === "ALL" || doc.dtype === dtype;
}

function matchesStatus(doc, status) {
  if (status === "ALL") {
    return true;
  }
  return doc.status() === status;
}

function selectDocuments(store, dtype, status) {
  const selected = [];
  for (const doc of store.docs) {
    if (!matchesType(doc, dtype)) {
      continue;
    }
    if (!matchesStatus(doc, status)) {
      continue;
    }
    selected.push(doc);
  }
  selected.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  return selected;
}

function listDocuments(store, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const dtype = parseTypeOrAll(args[0]);
  if (dtype === null) {
    return ["ERR ARG"];
  }
  const status = args[1];
  if (status !== "ALL" && status !== "ACTIVE" && status !== "EXPIRED") {
    return ["ERR ARG"];
  }
  const rows = selectDocuments(store, dtype, status);
  const result = ["OK LIST " + rows.length];
  for (const doc of rows) {
    result.push(doc.line());
  }
  return result;
}

module.exports = { matchesType, matchesStatus, selectDocuments, listDocuments };
