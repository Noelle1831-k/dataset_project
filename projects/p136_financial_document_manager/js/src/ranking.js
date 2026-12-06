const { parseTypeOrAll, validK } = require("./parser");

function rankCompare(left, right) {
  if (left.amount !== right.amount) {
    return right.amount - left.amount;
  }
  if (left.due !== right.due) {
    return left.due - right.due;
  }
  if (left.id < right.id) {
    return -1;
  }
  return left.id > right.id ? 1 : 0;
}

function topDocuments(store, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const k = validK(args[0]);
  if (k === null) {
    return ["ERR ARG"];
  }
  const dtype = parseTypeOrAll(args[1]);
  if (dtype === null) {
    return ["ERR ARG"];
  }
  const selected = [];
  for (const doc of store.docs) {
    if (dtype === "ALL" || doc.dtype === dtype) {
      selected.push(doc);
    }
  }
  selected.sort(rankCompare);
  const limit = k < selected.length ? k : selected.length;
  const result = ["OK TOP " + limit];
  let index = 0;
  while (index < limit) {
    result.push(selected[index].line());
    index += 1;
  }
  return result;
}

module.exports = { rankCompare, topDocuments };
