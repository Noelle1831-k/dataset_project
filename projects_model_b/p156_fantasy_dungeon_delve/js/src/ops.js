// Stateful dungeon operations, policy thresholds and orchestration.
const lexer = require("./lexer");
const domain = require("./domain");
const metrics = require("./metrics");
const search = require("./search");

function createEngine(registry, journal) {
  function verdict(balance) {
    if (balance < domain.BALANCE_LOW) {
      return "REWARD_HEAVY";
    }
    if (balance > domain.BALANCE_HIGH) {
      return "DANGER_HEAVY";
    }
    return "BALANCED";
  }

  function opInit(tokens) {
    if (tokens.length !== 4) {
      return ["ERR ARGS"];
    }
    const ident = tokens[1];
    if (!lexer.validId(ident)) {
      return ["ERR BAD_ID"];
    }
    const depth = lexer.parseInteger(tokens[2]);
    const gold = lexer.parseInteger(tokens[3]);
    if (depth === undefined || gold === undefined) {
      return ["ERR TYPE"];
    }
    if (!lexer.inRange(depth, lexer.LIMITS.minDepth, lexer.LIMITS.maxDepth)) {
      return ["ERR RANGE"];
    }
    if (!lexer.inRange(gold, 0, lexer.LIMITS.maxGold)) {
      return ["ERR RANGE"];
    }
    if (registry.exists(ident)) {
      return ["ERR EXISTS"];
    }
    registry.add(domain.createDungeon(ident, depth, gold));
    return ["OK INIT " + ident + " " + depth + " " + gold];
  }

  function opPlace(tokens) {
    if (tokens.length !== 6) {
      return ["ERR ARGS"];
    }
    const ident = tokens[1];
    if (!lexer.validId(ident)) {
      return ["ERR BAD_ID"];
    }
    const room = lexer.parseInteger(tokens[2]);
    if (room === undefined) {
      return ["ERR TYPE"];
    }
    const dungeon = registry.get(ident);
    if (dungeon === undefined) {
      return ["ERR NO_DUNGEON"];
    }
    const kind = lexer.normalizeKind(tokens[3]);
    if (!domain.isKind(kind)) {
      return ["ERR BAD_KIND"];
    }
    const threat = lexer.parseInteger(tokens[4]);
    const reward = lexer.parseInteger(tokens[5]);
    if (threat === undefined || reward === undefined) {
      return ["ERR TYPE"];
    }
    if (!lexer.inRange(room, 1, dungeon.depth)) {
      return ["ERR BAD_ROOM"];
    }
    if (!lexer.inRange(threat, 0, lexer.LIMITS.maxThreat)) {
      return ["ERR RANGE"];
    }
    if (!lexer.inRange(reward, 0, lexer.LIMITS.maxReward)) {
      return ["ERR RANGE"];
    }
    journal.record(ident, "PLACE", dungeon.snapshot());
    dungeon.rooms[room - 1] = domain.createEncounter(kind, threat, reward);
    return ["OK PLACE " + ident + " " + room + " " + kind + " " + threat + " " + reward];
  }

  function opDelve(tokens) {
    if (tokens.length !== 3) {
      return ["ERR ARGS"];
    }
    const ident = tokens[1];
    if (!lexer.validId(ident)) {
      return ["ERR BAD_ID"];
    }
    const power = lexer.parseInteger(tokens[2]);
    if (power === undefined) {
      return ["ERR TYPE"];
    }
    const dungeon = registry.get(ident);
    if (dungeon === undefined) {
      return ["ERR NO_DUNGEON"];
    }
    if (!lexer.inRange(power, 0, lexer.LIMITS.maxPower)) {
      return ["ERR RANGE"];
    }
    const snap = dungeon.snapshot();
    let budget = power;
    let cleared = 0;
    let loot = 0;
    let outcome = "CLEAR";
    let slot = 0;
    while (slot < dungeon.depth) {
      const room = dungeon.rooms[slot];
      slot += 1;
      if (room === null || room === undefined) {
        continue;
      }
      const effort = room.effectiveThreat();
      if (budget < effort) {
        outcome = "DEFEAT";
        break;
      }
      budget -= Math.floor(effort / 4);
      cleared += 1;
      loot += room.reward;
    }
    let score = 0;
    if (outcome === "DEFEAT") {
      score = cleared * 100 + Math.floor(loot / 2);
    } else {
      score = cleared * 100 + loot + Math.floor(dungeon.gold / 10);
    }
    journal.record(ident, "DELVE", snap);
    dungeon.runs += 1;
    dungeon.lastScore = score;
    dungeon.lastOutcome = outcome;
    dungeon.totalCleared += cleared;
    return ["RUN " + ident + " " + outcome + " " + cleared + " " + loot + " " + score];
  }

  function opUndo(tokens) {
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    const ident = tokens[1];
    if (!lexer.validId(ident)) {
      return ["ERR BAD_ID"];
    }
    const dungeon = registry.get(ident);
    if (dungeon === undefined) {
      return ["ERR NO_DUNGEON"];
    }
    const entry = journal.pop(ident);
    if (entry === undefined) {
      return ["ERR NO_HISTORY"];
    }
    dungeon.restore(entry.snapshot);
    return ["UNDO " + ident + " " + entry.op + " " + entry.seq];
  }

  function opEval(tokens) {
    if (tokens.length !== 2) {
      return ["ERR ARGS"];
    }
    const ident = tokens[1];
    if (!lexer.validId(ident)) {
      return ["ERR BAD_ID"];
    }
    const dungeon = registry.get(ident);
    if (dungeon === undefined) {
      return ["ERR NO_DUNGEON"];
    }
    const info = metrics.rollup(dungeon);
    const balance = metrics.balanceBp(info.threatSum, info.rewardSum);
    const risky = metrics.riskyCount(dungeon, domain.ALERT_THREAT);
    return [
      "EVAL " +
        ident +
        " rooms=" +
        info.depth +
        " filled=" +
        info.filled +
        " threat_avg=" +
        info.threatAvg +
        " reward_avg=" +
        info.rewardAvg +
        " balance=" +
        balance +
        " risky=" +
        risky +
        " verdict=" +
        verdict(balance),
    ];
  }

  function opQuery(tokens) {
    if (tokens.length !== 3 && tokens.length !== 4) {
      return ["ERR ARGS"];
    }
    const ident = tokens[1];
    if (!lexer.validId(ident)) {
      return ["ERR BAD_ID"];
    }
    const dungeon = registry.get(ident);
    if (dungeon === undefined) {
      return ["ERR NO_DUNGEON"];
    }
    const mode = tokens[2].toLowerCase();
    if (mode === "top") {
      if (tokens.length !== 4) {
        return ["ERR ARGS"];
      }
      const limit = lexer.parseInteger(tokens[3]);
      if (limit === undefined) {
        return ["ERR TYPE"];
      }
      if (!lexer.inRange(limit, 1, lexer.LIMITS.maxDepth)) {
        return ["ERR RANGE"];
      }
      const rows = search.topRooms(dungeon, limit);
      const lines = ["TOP " + ident + " k=" + limit + " shown=" + rows.length];
      let rank = 0;
      for (const row of rows) {
        rank += 1;
        lines.push(
          "RANK " +
            rank +
            " " +
            row.slot +
            " " +
            row.room.kind +
            " " +
            row.room.threat +
            " " +
            row.room.reward
        );
      }
      return lines;
    }
    if (tokens.length !== 3) {
      return ["ERR ARGS"];
    }
    if (mode === "state") {
      return [metrics.fmtState(dungeon)];
    }
    if (mode === "rooms") {
      const lines = [];
      for (const row of search.roomScan(dungeon)) {
        if (row.room === null) {
          lines.push("ROOM " + row.slot + " EMPTY");
        } else {
          lines.push(
            "ROOM " +
              row.slot +
              " " +
              row.room.kind +
              " " +
              row.room.threat +
              " " +
              row.room.reward
          );
        }
      }
      return lines;
    }
    if (mode === "journal") {
      const lines = ["JOURNAL " + ident + " entries=" + journal.size(ident)];
      for (const item of journal.listing(ident)) {
        lines.push("ENTRY " + item.seq + " " + item.op);
      }
      return lines;
    }
    return ["ERR BAD_QUERY"];
  }

  function opStats(tokens) {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    const scores = [];
    for (const item of registry.scored()) {
      scores.push(item.lastScore);
    }
    const leader = registry.leader();
    const counts = {
      dungeons: registry.count(),
      runs: registry.sumRuns(),
      cleared: registry.sumCleared(),
      best: null,
      bestScore: 0,
      mean: metrics.meanScore(scores),
      median: metrics.medianScore(scores),
    };
    if (leader !== undefined) {
      counts.best = leader.ident;
      counts.bestScore = leader.lastScore;
    }
    return [metrics.fmtStats(counts)];
  }

  return { opInit, opPlace, opDelve, opUndo, opEval, opQuery, opStats };
}

module.exports = { createEngine };
