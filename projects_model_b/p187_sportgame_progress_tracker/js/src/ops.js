"use strict";

const {
  DomainError,
  makePerformance,
  ROLLBACK_MIN,
  ROLLBACK_MAX,
} = require("./domain");
const { REGISTER, LOG, UPDATE, REMOVE, createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createOperationEngine(registry, journal) {
  const repository = registry || createRegistry();
  const log = journal || createJournal();

  function applyRegister(params) {
    const athlete = repository.registerProfile(params.athlete, params.sport);
    log.record({ kind: REGISTER, athleteId: athlete.athleteId });
    return {
      ok: true,
      lines: [`OK REGISTER athlete=${athlete.athleteId} sport=${athlete.sport}`],
      stop: false,
    };
  }

  function applyLog(params) {
    const record = repository.logPerformance(
      params.athlete, params.game, params.score, params.minutes,
    );
    log.record({
      kind: LOG, athleteId: params.athlete, game: record.game,
      score: record.score, minutes: record.minutes, seq: record.seq,
    });
    return {
      ok: true,
      lines: [`OK LOG athlete=${params.athlete} game=${record.game} score=${record.score} minutes=${record.minutes}`],
      stop: false,
    };
  }

  function applyUpdate(params) {
    const changed = repository.updatePerformance(
      params.athlete, params.game, params.score, params.minutes,
    );
    log.record({
      kind: UPDATE, athleteId: params.athlete, game: changed.record.game,
      score: changed.oldScore, minutes: changed.oldMinutes, seq: changed.record.seq,
    });
    const line = `OK UPDATE athlete=${params.athlete} game=${changed.record.game} `
      + `score=${changed.record.score} minutes=${changed.record.minutes} `
      + `prev_score=${changed.oldScore} prev_minutes=${changed.oldMinutes}`;
    return { ok: true, lines: [line], stop: false };
  }

  function applyRemove(params) {
    const record = repository.removePerformance(params.athlete, params.game);
    log.record({
      kind: REMOVE, athleteId: params.athlete, game: record.game,
      score: record.score, minutes: record.minutes, seq: record.seq,
    });
    return {
      ok: true,
      lines: [`OK REMOVE athlete=${params.athlete} game=${record.game} score=${record.score} minutes=${record.minutes}`],
      stop: false,
    };
  }

  function undo(entry) {
    if (entry.kind === REGISTER) {
      repository.dropAthlete(entry.athleteId);
    } else if (entry.kind === LOG) {
      repository.dropGame(entry.athleteId, entry.game);
    } else if (entry.kind === UPDATE) {
      repository.restoreValues(
        entry.athleteId, entry.game, entry.score, entry.minutes, entry.seq,
      );
    } else if (entry.kind === REMOVE) {
      const snapshot = makePerformance(entry.game, entry.score, entry.minutes, entry.seq);
      repository.restoreGame(entry.athleteId, snapshot);
    }
  }

  function applyRollback(params) {
    const steps = params.steps;
    if (steps < ROLLBACK_MIN || steps > ROLLBACK_MAX) {
      throw new DomainError("ARG");
    }
    if (log.depth() < steps) {
      throw new DomainError("EMPTY");
    }
    let remaining = steps;
    while (remaining > 0) {
      const entry = log.popLatest();
      if (entry === undefined) {
        throw new DomainError("EMPTY");
      }
      undo(entry);
      remaining -= 1;
    }
    return { ok: true, lines: [`OK ROLLBACK steps=${steps} applied=${steps}`], stop: false };
  }

  return {
    repository,
    journal: log,
    applyRegister,
    applyLog,
    applyUpdate,
    applyRemove,
    applyRollback,
  };
}

module.exports = { createOperationEngine };
