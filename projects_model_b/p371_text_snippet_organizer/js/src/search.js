// Predicate filters, total-order comparators and bounded ranked scans.
"use strict";

const { normalizeTags } = require("./domain");
const {
  CommandError,
  requireKeys,
  tokenText,
  parseIntArg,
} = require("./lexer");

function fieldKey(item, field) {
  if (field === "score") return item.score;
  if (field === "title") return item.title;
  if (field === "len") return item.body.length;
  return item.id;
}

function compareItems(left, right, field, order) {
  const a = fieldKey(left, field);
  const b = fieldKey(right, field);
  if (a !== b) {
    const result = a < b ? -1 : 1;
    return order === "asc" ? result : -result;
  }
  return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
}

function runSearch(items, args) {
  requireKeys(args, [], ["tag", "term", "min_len", "max_len", "sort",
    "order", "limit"]);
  const minLen = parseIntArg(args, "min_len", 0, 0, 1000);
  const maxLen = parseIntArg(args, "max_len", 1000, 0, 1000);
  const limit = parseIntArg(args, "limit", 20, 0, 100);
  if (minLen > maxLen) {
    throw new CommandError("ARG");
  }
  const field = (args.sort || "score").toLowerCase();
  if (!["score", "id", "title", "len"].includes(field)) {
    throw new CommandError("ARG");
  }
  const order = (args.order || "desc").toLowerCase();
  if (order !== "asc" && order !== "desc") {
    throw new CommandError("ARG");
  }
  let tag = null;
  if (args.tag !== undefined) {
    const tags = normalizeTags(args.tag);
    if (tags.length !== 1) {
      throw new CommandError("ARG");
    }
    tag = tags[0];
  }
  let term = "";
  if (args.term !== undefined) {
    term = tokenText(args.term, 1, 24).toLowerCase();
  }
  const rows = items.filter((item) => {
    const length = item.body.length;
    if (length < minLen || length > maxLen) return false;
    if (tag !== null && !item.tags.includes(tag)) return false;
    if (term && !(item.title + " " + item.body + " " + item.desc)
      .toLowerCase().includes(term)) return false;
    return true;
  });
  rows.sort((a, b) => compareItems(a, b, field, order));
  const chosen = rows.slice(0, limit);
  const lines = [`RESULT ${chosen.length}`];
  for (const item of chosen) {
    lines.push(`ITEM ${item.id}|${item.score}|${item.body.length}|` +
      `${item.tags.length ? item.tags.join(",") : "-"}|${item.title}`);
  }
  return lines;
}

module.exports = { runSearch, compareItems, fieldKey };
