// stdin -> stdout command router for the CuisineConnect engine.

const fs = require("fs");
const {
  CommandError,
  tokenize,
  parse_arity,
  parse_bounded,
  parse_enum,
  parse_name,
  parse_pair,
  parse_slot,
  parse_status_filter,
} = require("./parser");
const { DIETS, MODES, Store } = require("./store");
const { History } = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handle_create(store, history, tokens) {
  if (tokens[0] === "RESTAURANT") {
    parse_arity(tokens, 5);
    const rid = parse_bounded(tokens[1], 1, 9999);
    const name = parse_name(tokens[2]);
    const capacity = parse_bounded(tokens[3], 1, 200);
    const prep = parse_bounded(tokens[4], 0, 600);
    mutations.add_restaurant(store, history, rid, name, capacity, prep);
    return ["OK RESTAURANT " + rid];
  }
  parse_arity(tokens, 7);
  const did = parse_bounded(tokens[1], 1, 99999);
  const rid = parse_bounded(tokens[2], 1, 9999);
  const name = parse_name(tokens[3]);
  const price = parse_bounded(tokens[4], 1, 100000);
  const prep = parse_bounded(tokens[5], 1, 240);
    const diet = parse_enum(tokens[6], DIETS);
  mutations.add_dish(store, history, did, rid, name, price, prep, diet);
  return ["OK DISH " + did];
}

function handle_order(store, history, tokens) {
  if (tokens.length < 7) {
    throw new CommandError("SYNTAX");
  }
  const oid = parse_bounded(tokens[1], 1, 999999);
  const rid = parse_bounded(tokens[2], 1, 9999);
  const slot = parse_slot(tokens[3]);
  const mode = parse_enum(tokens[4], MODES);
  const count = parse_bounded(tokens[5], 1, 5);
  const pairs = [];
  for (let i = 6; i < tokens.length; i += 1) {
    pairs.push(parse_pair(tokens[i]));
  }
  if (count !== pairs.length) {
    throw new CommandError("SYNTAX");
  }
  mutations.add_order(store, history, oid, rid, slot, mode, pairs);
  return ["OK ORDER " + oid];
}

function handle_mutation(store, history, tokens) {
  if (tokens[0] === "CUSTOM") {
    parse_arity(tokens, 3);
    const oid = parse_bounded(tokens[1], 1, 999999);
    const code = parse_enum(tokens[2], ["EXTRA", "LESS", "SPICY", "NOSALT"]);
    mutations.apply_custom(store, history, oid, code);
    return ["OK CUSTOM " + oid + " " + code];
  }
  if (tokens[0] === "SCHEDULE") {
    parse_arity(tokens, 3);
    const oid = parse_bounded(tokens[1], 1, 999999);
    const slot = parse_slot(tokens[2]);
    mutations.schedule(store, history, oid, slot);
    return ["OK SCHEDULE " + oid + " " + slot];
  }
  if (tokens[0] === "DEL") {
    parse_arity(tokens, 2);
    const oid = parse_bounded(tokens[1], 1, 999999);
    mutations.cancel(store, history, oid);
    return ["OK DEL " + oid];
  }
  parse_arity(tokens, 1);
  const undone = history.undo(store);
  return ["OK UNDO " + undone[0] + " " + undone[1]];
}

function handle_query(store, tokens) {
  if (tokens[0] === "MENU") {
    parse_arity(tokens, 2);
    return query.menu_report(store, parse_bounded(tokens[1], 1, 9999));
  }
  if (tokens[0] === "ORDERS") {
    parse_arity(tokens, 3);
    const rid = parse_bounded(tokens[1], 1, 9999);
    return query.orders_report(store, rid, parse_status_filter(tokens[2]));
  }
  if (tokens[0] === "RANK") {
    parse_arity(tokens, 3);
    const rid = parse_bounded(tokens[1], 1, 9999);
    return ranking.rank_report(store, rid, parse_bounded(tokens[2], 1, 500));
  }
  if (tokens.length > 2) {
    throw new CommandError("SYNTAX");
  }
  let rid = null;
  if (tokens.length === 2) {
    rid = parse_bounded(tokens[1], 1, 9999);
  }
  return analytics.stats_report(store, rid);
}

function dispatch(store, history, tokens) {
  const verb = tokens[0];
  if (verb === "RESTAURANT" || verb === "DISH") {
    return handle_create(store, history, tokens);
  }
  if (verb === "ORDER") {
    return handle_order(store, history, tokens);
  }
  if (verb === "CUSTOM" || verb === "SCHEDULE" || verb === "DEL" || verb === "UNDO") {
    return handle_mutation(store, history, tokens);
  }
  if (verb === "MENU" || verb === "ORDERS" || verb === "RANK" || verb === "STATS") {
    return handle_query(store, tokens);
  }
  throw new CommandError("UNKNOWN");
}

function run(text) {
  const store = new Store();
  const history = new History();
  const out = [];
  const rows = text.split("\n");
  for (const raw of rows) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    try {
      const lines = dispatch(store, history, tokens);
      for (const line of lines) {
        out.push(line);
      }
    } catch (err) {
      if (err instanceof CommandError) {
        out.push("ERR " + err.code);
        continue;
      }
      throw err;
    }
  }
  return out.join("\n");
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const text = run(input);
  if (text.length > 0) {
    process.stdout.write(text + "\n");
  }
  return 0;
}

main();

module.exports = { run, dispatch };
