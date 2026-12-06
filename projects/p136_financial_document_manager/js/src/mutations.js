const { validAmount, validDate, validId, validTag, parseType } = require("./parser");
const { Document } = require("./store");

function addDocument(store, history, args) {
  if (args.length !== 5) {
    return "ERR SYNTAX";
  }
  const [docId, dtype, amountToken, dueToken, tag] = args;
  if (!validId(docId)) {
    return "ERR ARG";
  }
  const parsedType = parseType(dtype);
  if (parsedType === null) {
    return "ERR ARG";
  }
  const amount = validAmount(amountToken);
  if (amount === null) {
    return "ERR ARG";
  }
  if (!validDate(dueToken)) {
    return "ERR ARG";
  }
  if (!validTag(tag)) {
    return "ERR ARG";
  }
  if (store.contains(docId)) {
    return "ERR DUP";
  }
  const due = Number(dueToken);
  history.record(store, "ADD", docId);
  store.add(new Document(docId, parsedType, amount, due, tag));
  return "OK ADD " + docId;
}

function updateDocument(store, history, args) {
  if (args.length !== 4) {
    return "ERR SYNTAX";
  }
  const [docId, amountToken, dueToken, tag] = args;
  if (!validId(docId)) {
    return "ERR ARG";
  }
  const amount = validAmount(amountToken);
  if (amount === null) {
    return "ERR ARG";
  }
  if (!validDate(dueToken)) {
    return "ERR ARG";
  }
  if (!validTag(tag)) {
    return "ERR ARG";
  }
  const doc = store.get(docId);
  if (doc === null) {
    return "ERR NOTFOUND";
  }
  history.record(store, "UPDATE", docId);
  doc.amount = amount;
  doc.due = Number(dueToken);
  doc.tag = tag;
  return "OK UPDATE " + docId;
}

function deleteDocument(store, history, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const docId = args[0];
  if (!validId(docId)) {
    return "ERR ARG";
  }
  const index = store.find(docId);
  if (index < 0) {
    return "ERR NOTFOUND";
  }
  history.record(store, "DELETE", docId);
  store.removeAt(index);
  return "OK DELETE " + docId;
}

module.exports = { addDocument, updateDocument, deleteDocument };
