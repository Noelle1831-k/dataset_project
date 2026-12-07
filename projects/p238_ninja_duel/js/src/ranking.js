const parser = require("./parser");
const query = require("./query");
const st = require("./store");

function scoreNinja(ninja) {
  let total = ninja.hp * 100 + ninja.stamina * 10 + ninja.atk * 5;
  total += st.STANCE_SCORE[ninja.stance];
  return total;
}

function compareRank(a, b) {
  const sa = scoreNinja(a);
  const sb = scoreNinja(b);
  if (sa !== sb) {
    return sb - sa;
  }
  return a.seq - b.seq;
}

function handleTop(store, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const duel = parser.parseDuel(args[0], store.duels);
  if (duel === null) {
    return "ERR NO_DUEL";
  }
  const k = parser.parseIntStrict(args[1]);
  if (k === null) {
    return "ERR ARGS";
  }
  if (k <= 0) {
    return "ERR ARGS";
  }
  const pool = query.livingInDuel(store, duel);
  pool.sort(compareRank);
  const kept = pool.slice(0, k);
  const parts = [];
  for (let i = 0; i < kept.length; i += 1) {
    parts.push(kept[i].nid + ":" + scoreNinja(kept[i]));
  }
  const head = "TOP d" + duel + " " + kept.length;
  if (parts.length === 0) {
    return head;
  }
  return head + " " + parts.join(" ");
}

module.exports = { scoreNinja, compareRank, handleTop };
