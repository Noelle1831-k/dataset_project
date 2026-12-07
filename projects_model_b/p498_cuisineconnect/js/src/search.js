"use strict";
const { TAGS, totalOf } = require("./domain");
const { LexError, parseChoice, parseInteger, rejectUnknown } = require("./lexer");
const DISH_KEYS = new Set(["type", "id", "rest", "tag", "maxprice", "minprep", "sort", "order", "top"]);
const ORDER_KEYS = new Set([...DISH_KEYS, "status", "mode"]);
function compare(left, right) { return left < right ? -1 : (left > right ? 1 : 0); }
function stableSort(items, primary, descending) {
  items.sort((left, right) => compare(primary(left), primary(right)) * (descending ? -1 : 1));
  return items;
}
function prepare(args, kind) {
  rejectUnknown(args, kind === "dish" ? DISH_KEYS : ORDER_KEYS);
  const query = {
    id: args.id,
    rest: args.rest,
    tag: (args.tag || "").toLowerCase() || null,
    maxprice: "maxprice" in args ? parseInteger(args, "maxprice", 0, 1000000) : null,
    minprep: "minprep" in args ? parseInteger(args, "minprep", 0, 240) : null,
    top: parseInteger(args, "top", 1, 50, false, 50),
    desc: parseChoice(args, "order", ["asc", "desc"], "asc") === "desc",
  };
  if (query.tag !== null && !TAGS.has(query.tag)) throw new LexError("BAD_TAG", "tag");
  query.sort = kind === "dish"
    ? parseChoice(args, "sort", ["price", "prep", "id", "rest"], "id")
    : parseChoice(args, "sort", ["total", "slot", "qty", "id", "rest"], "id");
  return query;
}
function filterDishes(registry, args) {
  const query = prepare(args, "dish");
  const items = registry.dishList().filter((dish) => {
    if (query.id !== undefined && dish.did !== query.id) return false;
    if (query.rest !== undefined && dish.rest !== query.rest) return false;
    if (query.tag !== null && !dish.tags.includes(query.tag)) return false;
    if (query.maxprice !== null && dish.price > query.maxprice) return false;
    if (query.minprep !== null && dish.prep < query.minprep) return false;
    return true;
  });
  items.sort((left, right) => compare(left.did, right.did));
  const primary = {
    price: (dish) => dish.price, prep: (dish) => dish.prep,
    rest: (dish) => dish.rest, id: (dish) => dish.did,
  }[query.sort];
  return stableSort(items, primary, query.desc).slice(0, query.top);
}
function filterOrders(registry, args) {
  const query = prepare(args, "order");
  const status = args.status;
  const mode = args.mode;
  if (status !== undefined && !["active", "cancelled"].includes(status)) throw new LexError("BAD_CHOICE", "status");
  if (mode !== undefined && !["delivery", "pickup"].includes(mode)) throw new LexError("BAD_CHOICE", "mode");
  const pairs = registry.orderList().filter((order) => {
    const dish = registry.dishes[order.did];
    if (query.id !== undefined && order.oid !== query.id) return false;
    if (query.rest !== undefined && dish.rest !== query.rest) return false;
    if (query.tag !== null && !dish.tags.includes(query.tag)) return false;
    if (query.maxprice !== null && dish.price > query.maxprice) return false;
    if (query.minprep !== null && dish.prep < query.minprep) return false;
    if (status !== undefined && order.status !== status) return false;
    if (mode !== undefined && order.mode !== mode) return false;
    return true;
  }).map((order) => ({ order, total: totalOf(order, registry.dishes[order.did]) }));
  pairs.sort((left, right) => compare(left.order.oid, right.order.oid));
  const primary = {
    total: (pair) => pair.total, slot: (pair) => pair.order.slot,
    qty: (pair) => pair.order.qty, id: (pair) => pair.order.oid,
    rest: (pair) => registry.dishes[pair.order.did].rest,
  }[query.sort];
  return stableSort(pairs, primary, query.desc).slice(0, query.top);
}
module.exports = { filterDishes, filterOrders };
