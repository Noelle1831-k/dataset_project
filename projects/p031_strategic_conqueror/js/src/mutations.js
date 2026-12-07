const {
  parseNonNeg,
  terrainCost,
  terrainMul,
  unitMul,
  isTerrain,
  isUnit,
} = require("./parser");
const { makeRecord, MAX_TERRITORIES } = require("./store");

function recomputePower(rec) {
  rec.power = Math.floor((rec.troops * terrainMul(rec.terrain)) / 100);
}

function doInit(world, hist, args) {
  if (args.length === 0) {
    hist.push("RESET", world.snapshot());
    world.reset();
    return "OK RESET";
  }
  if (args.length !== 5) {
    return "ERR ARGS";
  }
  const tid = args[0];
  const owner = args[1];
  const terrain = args[2];
  const okTroops = parseNonNeg(args[3]);
  const okGold = parseNonNeg(args[4]);
  if (!okTroops.ok || !okGold.ok) {
    return "ERR RANGE";
  }
  if (!isTerrain(terrain)) {
    return "ERR TERRAIN";
  }
  if (world.get(tid) !== null) {
    return "ERR DUP_ID";
  }
  if (world.count() >= MAX_TERRITORIES) {
    return "ERR CAPACITY";
  }
  hist.push("INIT", world.snapshot());
  world.turn += 1;
  world.put(tid, makeRecord(owner, terrain, okTroops.value, okGold.value, world.turn));
  return "OK INIT " + tid;
}

function doRecruit(world, hist, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const okCount = parseNonNeg(args[1]);
  if (!okCount.ok || okCount.value <= 0) {
    return "ERR RANGE";
  }
  const rec = world.get(args[0]);
  if (rec === null) {
    return "ERR NO_ID";
  }
  const cost = okCount.value * 2;
  if (rec.gold < cost) {
    return "ERR GOLD";
  }
  hist.push("RECRUIT", world.snapshot());
  world.turn += 1;
  rec.gold -= cost;
  rec.troops += okCount.value;
  rec.power = Math.floor((rec.troops * terrainMul(rec.terrain)) / 100);
  rec.turn = world.turn;
  return "OK RECRUIT " + args[0] + " " + rec.troops;
}

function doMove(world, hist, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const soi = args[0];
  const dstId = args[1];
  const okCount = parseNonNeg(args[2]);
  if (!okCount.ok || okCount.value <= 0) {
    return "ERR RANGE";
  }
  if (soi === dstId) {
    return "ERR SAME";
  }
  const src = world.get(soi);
  const dst = world.get(dstId);
  if (src === null || dst === null) {
    return "ERR NO_ID";
  }
  if (src.owner !== dst.owner) {
    return "ERR OWNER";
  }
  if (src.troops < okCount.value) {
    return "ERR TROOPS";
  }
  const cost = okCount.value * terrainCost(dst.terrain);
  if (src.gold < cost) {
    return "ERR GOLD";
  }
  hist.push("MOVE", world.snapshot());
  world.turn += 1;
  src.troops -= okCount.value;
  src.gold -= cost;
  dst.troops += okCount.value;
  recomputePower(src);
  recomputePower(dst);
  src.turn = world.turn;
  dst.turn = world.turn;
  return "OK MOVE " + soi + " " + dstId + " " + src.troops;
}

function doAttack(world, hist, args) {
  if (args.length !== 4) {
    return "ERR ARGS";
  }
  const soi = args[0];
  const dstId = args[1];
  const okCount = parseNonNeg(args[2]);
  const unit = args[3];
  if (!okCount.ok || okCount.value <= 0) {
    return "ERR RANGE";
  }
  if (!isUnit(unit)) {
    return "ERR UNIT";
  }
  const src = world.get(soi);
  const dst = world.get(dstId);
  if (src === null || dst === null) {
    return "ERR NO_ID";
  }
  if (soi === dstId || src.owner === dst.owner) {
    return "ERR OWNER";
  }
  if (src.troops < okCount.value) {
    return "ERR TROOPS";
  }
  let attackEff = Math.floor((okCount.value * unitMul(unit)) / 100);
  const defendEff = Math.floor((dst.troops * terrainMul(dst.terrain)) / 100);
  if (attackEff <= 0) {
    attackEff = 1;
  }
  hist.push("ATTACK", world.snapshot());
  world.turn += 1;
  let result = "LOSS";
  if (attackEff > defendEff) {
    result = "WIN";
    const plunder = Math.floor(dst.gold / 2);
    dst.gold -= plunder;
    dst.owner = src.owner;
    dst.troops = attackEff - defendEff;
    src.troops -= okCount.value;
    src.gold += plunder;
  } else {
    let losses = Math.floor(attackEff / 2);
    if (losses > dst.troops) {
      losses = dst.troops;
    }
    dst.troops -= losses;
    src.troops -= okCount.value;
  }
  recomputePower(src);
  recomputePower(dst);
  src.turn = world.turn;
  dst.turn = world.turn;
  return "OK ATTACK " + result + " " + dstId + " " + dst.troops;
}

module.exports = { doInit, doRecruit, doMove, doAttack, recomputePower };
