// Predicate filtering and deterministic ranking over registry snapshots.
const { VEHICLES, effectiveStats } = require("./domain");
const { parseChoice, parseInteger, requireKeys } = require("./lexer");

function scanFilter(registry, args) {
  if (!requireKeys(args, [], ["vehicle", "min_speed"])) return ["ERR SYNTAX"];
  let vehicle = null;
  let minSpeed = null;
  if (args.vehicle !== undefined) {
    vehicle = parseChoice(args.vehicle, VEHICLES);
    if (!vehicle) return ["ERR ARG"];
  }
  if (args.min_speed !== undefined) {
    minSpeed = parseInteger(args.min_speed, 0, 120);
    if (minSpeed === null) return ["ERR ARG"];
  }
  const rows = [];
  for (const racer of registry.all()) {
    const [speed, accel, handling] = effectiveStats(racer);
    if (vehicle !== null && racer.vehicle !== vehicle) continue;
    if (minSpeed !== null && speed < minSpeed) continue;
    rows.push(`ROW id=${racer.racerId} vehicle=${racer.vehicle} speed=${speed} accel=${accel} handling=${handling} points=${racer.points}`);
  }
  return [`FILTER count=${rows.length}`, ...rows];
}

function rankLeaderboard(registry, top) {
  if (!Number.isInteger(top) || top < 1) return ["ERR ARG"];
  const entrants = registry.all();
  entrants.sort((left, right) => {
    if (left.points !== right.points) return right.points - left.points;
    const leftBest = left.bestMs > 0 ? left.bestMs : 1000000000;
    const rightBest = right.bestMs > 0 ? right.bestMs : 1000000000;
    if (leftBest !== rightBest) return leftBest - rightBest;
    return left.racerId < right.racerId ? -1 : 1;
  });
  const chosen = entrants.slice(0, top);
  const lines = [`LEADERBOARD top=${top} count=${chosen.length}`];
  chosen.forEach((racer, index) => {
    lines.push(`LEAD rank=${index + 1} id=${racer.racerId} points=${racer.points} races=${racer.races} best_ms=${racer.bestMs}`);
  });
  return lines;
}

module.exports = { scanFilter, rankLeaderboard };
