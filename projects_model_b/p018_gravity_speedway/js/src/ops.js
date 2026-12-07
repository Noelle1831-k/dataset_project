/* Stateful operation engine for Gravity Speedway. */
const {
  CRAFT_PROFILE,
  STATUS,
  STATUSES,
  createRacer,
  energyCost,
  segmentGain,
  statusFor,
} = require("./domain");
const {
  canonicalChoice,
  parseInteger,
  validIdentifier,
  validateFields,
} = require("./lexer");
const { createJournal } = require("./journal");
const { renderStats, summarize } = require("./metrics");
const { createRegistry } = require("./registry");
const { filterRacers, rankRacers, renderRacer } = require("./search");

const CRAFTS = Object.keys(CRAFT_PROFILE);
const FILTER_KEYS = ["craft", "status"];
const BOARD_KEYS = ["limit", "craft", "status", "stats"];

function hasField(fields, key) {
  return Object.prototype.hasOwnProperty.call(fields, key);
}

function createEngine() {
  const repository = createRegistry();
  const journal = createJournal();

  function register(fields) {
    const error = validateFields(
      fields,
      ["id", "craft", "accel", "handling"],
      ["id", "craft", "accel", "handling"],
    );
    if (error !== undefined) {
      return [error];
    }
    const racerId = fields.id;
    const craft = canonicalChoice(fields.craft, CRAFTS);
    const accel = parseInteger(fields.accel, 1, 20);
    const handling = parseInteger(fields.handling, 1, 20);
    if (!validIdentifier(racerId) || craft === undefined ||
        accel === undefined || handling === undefined) {
      return ["ERR BAD_ARG"];
    }
    if (repository.get(racerId) !== undefined) {
      return ["ERR DUPLICATE"];
    }
    const racer = createRacer(racerId, craft, accel, handling);
    journal.record(repository.snapshot());
    repository.add(racer);
    return [`OK REGISTER id=${racerId} craft=${craft} accel=${accel} handling=${handling}`];
  }

  function run(fields) {
    const error = validateFields(fields, ["id", "throttle", "steer"],
                                  ["id", "throttle", "steer"]);
    if (error !== undefined) {
      return [error];
    }
    const racer = repository.get(fields.id);
    const throttle = parseInteger(fields.throttle, 1, 10);
    const steer = parseInteger(fields.steer, -5, 5);
    if (racer === undefined) {
      return ["ERR NOT_FOUND"];
    }
    if (throttle === undefined || steer === undefined) {
      return ["ERR BAD_ARG"];
    }
    if (racer.status === STATUS.FINISHED) {
      return ["ERR FINISHED"];
    }
    const cost = energyCost(racer, throttle, steer);
    if (cost > racer.energy) {
      return ["ERR ENERGY"];
    }
    journal.record(repository.snapshot());
    const gain = segmentGain(racer, throttle, steer);
    racer.distance += gain;
    racer.energy -= cost;
    racer.runs += 1;
    racer.bestGain = Math.max(racer.bestGain, gain);
    racer.status = statusFor(racer.distance, racer.energy);
    return [
      `OK RUN id=${racer.racerId} gain=${gain} distance=${racer.distance} ` +
      `energy=${racer.energy} status=${racer.status}`,
    ];
  }

  function tune(fields) {
    const error = validateFields(fields, ["id", "accel", "handling"], ["id"]);
    if (error !== undefined) {
      return [error];
    }
    if (!hasField(fields, "accel") && !hasField(fields, "handling")) {
      return ["ERR BAD_ARG"];
    }
    const racer = repository.get(fields.id);
    const accel = hasField(fields, "accel")
      ? parseInteger(fields.accel, 1, 20) : undefined;
    const handling = hasField(fields, "handling")
      ? parseInteger(fields.handling, 1, 20) : undefined;
    if (racer === undefined) {
      return ["ERR NOT_FOUND"];
    }
    if ((hasField(fields, "accel") && accel === undefined) ||
        (hasField(fields, "handling") && handling === undefined)) {
      return ["ERR BAD_ARG"];
    }
    if (racer.status === STATUS.FINISHED) {
      return ["ERR FINISHED"];
    }
    journal.record(repository.snapshot());
    if (accel !== undefined) {
      racer.accel = accel;
    }
    if (handling !== undefined) {
      racer.handling = handling;
    }
    return [
      `OK TUNE id=${racer.racerId} accel=${racer.accel} handling=${racer.handling}`,
    ];
  }

  function rollback(fields) {
    const error = validateFields(fields, ["n"], ["n"]);
    if (error !== undefined) {
      return [error];
    }
    const count = parseInteger(fields.n, 1, 32);
    if (count === undefined) {
      return ["ERR BAD_ARG"];
    }
    const snapshot = journal.rollback(count);
    if (snapshot === undefined) {
      return ["ERR ROLLBACK"];
    }
    repository.restore(snapshot);
    return [
      `OK ROLLBACK n=${count} remaining=${journal.depth()} ` +
      `racers=${repository.count()}`,
    ];
  }

  function filter(fields) {
    const error = validateFields(fields, FILTER_KEYS, []);
    if (error !== undefined) {
      return [error];
    }
    const craft = hasField(fields, "craft")
      ? canonicalChoice(fields.craft, CRAFTS) : undefined;
    const status = hasField(fields, "status")
      ? canonicalChoice(fields.status, STATUSES) : undefined;
    if ((hasField(fields, "craft") && craft === undefined) ||
        (hasField(fields, "status") && status === undefined)) {
      return ["ERR BAD_ARG"];
    }
    const found = filterRacers(repository.sortedAll(), craft, status);
    const lines = found.map(renderRacer);
    lines.push(`END FILTER count=${found.length}`);
    return lines;
  }

  function leaderboard(fields) {
    const error = validateFields(fields, BOARD_KEYS, []);
    if (error !== undefined) {
      return [error];
    }
    const limit = hasField(fields, "limit")
      ? parseInteger(fields.limit, 1, 64) : 64;
    const stats = hasField(fields, "stats")
      ? parseInteger(fields.stats, 0, 1) : 0;
    const craft = hasField(fields, "craft")
      ? canonicalChoice(fields.craft, CRAFTS) : undefined;
    const status = hasField(fields, "status")
      ? canonicalChoice(fields.status, STATUSES) : undefined;
    if (limit === undefined || stats === undefined) {
      return ["ERR BAD_ARG"];
    }
    if ((hasField(fields, "craft") && craft === undefined) ||
        (hasField(fields, "status") && status === undefined)) {
      return ["ERR BAD_ARG"];
    }
    const matched = filterRacers(repository.sortedAll(), craft, status);
    const ranked = rankRacers(matched, limit);
    const lines = ranked.map((racer, index) => (
      `RANK position=${index + 1} id=${racer.racerId} distance=${racer.distance} ` +
      `best=${racer.bestGain} runs=${racer.runs} status=${racer.status}`
    ));
    if (stats === 1) {
      lines.push(renderStats(summarize(matched)));
    }
    lines.push(`END LEADERBOARD count=${matched.length}`);
    return lines;
  }

  return { register, run, tune, rollback, filter, leaderboard };
}

module.exports = { createEngine, hasField };
