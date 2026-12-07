// State-mutating transitions for tiers, players, rolls and token spends.
const parser = require("./parser");
const store = require("./store");

function cmdTier(game, hist, args) {
  if (args.length !== 1) {
    return parser.ERR_ARGS;
  }
  const value = parser.requireRange(args[0], 1, 9);
  if (value === null) {
    return parser.ERR_NUM;
  }
  if (game.tiers.length >= store.MAX_TIERS) {
    return "ERR CAP";
  }
  hist.push(game);
  const count = game.addTier(value);
  return "OK TIER " + value + " " + count;
}

function cmdAdd(game, hist, args) {
  if (args.length !== 2) {
    return parser.ERR_ARGS;
  }
  const pid = parser.requireRange(args[0], 1, 100000);
  if (pid === null) {
    return parser.ERR_NUM;
  }
  const name = parser.parseName(args[1]);
  if (name === null) {
    return parser.ERR_ARGS;
  }
  if (game.hasPlayer(pid)) {
    return "ERR DUP";
  }
  if (!game.capacityOk()) {
    return "ERR CAP";
  }
  hist.push(game);
  game.addPlayer(pid, name);
  return "OK ADD " + pid + " " + name;
}

function cmdRoll(game, hist, args) {
  if (args.length !== 1) {
    return parser.ERR_ARGS;
  }
  const pid = parser.requireRange(args[0], 1, 100000);
  if (pid === null) {
    return parser.ERR_NUM;
  }
  const player = game.getPlayer(pid);
  if (player === undefined) {
    return parser.ERR_NOT_FOUND;
  }
  hist.push(game);
  const d1 = game.nextDie();
  const d2 = game.nextDie();
  const gain = d1 + d2 + game.tierSum();
  player.score += gain;
  player.rolls += 1;
  player.tokens += game.tiers.length;
  game.recordRoll(new store.RollRecord(pid, d1, d2, gain));
  return "OK ROLL " + pid + " " + d1 + " " + d2 + " " + gain;
}

function cmdStep(game, hist, args) {
  if (args.length !== 2) {
    return parser.ERR_ARGS;
  }
  const pid = parser.requireRange(args[0], 1, 100000);
  const spent = parser.requireRange(args[1], 1, 1000);
  if (pid === null || spent === null) {
    return parser.ERR_NUM;
  }
  const player = game.getPlayer(pid);
  if (player === undefined) {
    return parser.ERR_NOT_FOUND;
  }
  if (game.tiers.length < 1) {
    return "ERR NOTOWER";
  }
  if (player.tokens < spent) {
    return "ERR FUNDS";
  }
  hist.push(game);
  const gain = Math.floor(spent / 100) + game.tiers.length;
  player.tokens -= spent;
  player.score += gain;
  player.rolls += 1;
  return "OK STEP " + pid + " " + spent + " " + gain + " " + player.score;
}

function totalScore(players) {
  let total = 0;
  for (let i = 0; i < players.length; i += 1) {
    total += players[i].score;
  }
  return total;
}

module.exports = { cmdTier, cmdAdd, cmdRoll, cmdStep, totalScore };
