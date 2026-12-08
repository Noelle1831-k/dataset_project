/** Factory for stateful mutation commands and state guards. */
"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const { replayAthlete } = require("./journal");

function createOperations(repository, journal) {
  function init(fields) {
    const error = lexer.requireFields(fields, ["athlete", "sport", "equipment"]);
    if (error) {
      return { error, line: null };
    }
    if (!domain.validAthleteId(fields.athlete)) {
      return { error: "ARG", line: null };
    }
    const sport = lexer.decodeEnum(fields, "sport", domain.SPORTS);
    if (sport.error) {
      return { error: sport.error, line: null };
    }
    const equipment = lexer.decodeEnum(fields, "equipment", domain.EQUIPMENT);
    if (equipment.error) {
      return { error: equipment.error, line: null };
    }
    const athlete = domain.createAthlete(fields.athlete, sport.value, equipment.value);
    if (!repository.addAthlete(athlete)) {
      return { error: "DUP", line: null };
    }
    return {
      error: null,
      line: `OK INIT athlete=${fields.athlete} sport=${sport.value} equipment=${equipment.value}`,
    };
  }

  function plan(fields) {
    const error = lexer.requireFields(fields, ["athlete", "goal", "readiness", "minutes"]);
    if (error) {
      return { error, line: null };
    }
    const athlete = repository.getAthlete(fields.athlete);
    if (athlete === undefined) {
      return { error: "NOT_FOUND", line: null };
    }
    const goal = lexer.decodeEnum(fields, "goal", domain.GOALS);
    if (goal.error) {
      return { error: goal.error, line: null };
    }
    const readiness = lexer.decodeInt(fields, "readiness", 0, 100);
    if (readiness.error) {
      return { error: readiness.error, line: null };
    }
    const minutes = lexer.decodeInt(fields, "minutes", 10, 240);
    if (minutes.error) {
      return { error: minutes.error, line: null };
    }
    const planId = repository.issuePlanId();
    if (planId === null) {
      return { error: "CAP", line: null };
    }
    const session = domain.createPlan(
      planId, athlete.athleteId, goal.value, readiness.value,
      minutes.value, athlete.equipment
    );
    repository.addPlan(session);
    return {
      error: null,
      line: `OK PLAN id=${planId} athlete=${athlete.athleteId} goal=${goal.value} sets=${session.sets} reps=${session.reps} target=${session.target}`,
    };
  }

  function complete(fields) {
    const error = lexer.requireFields(fields, ["athlete", "session", "effort"]);
    if (error) {
      return { error, line: null };
    }
    const athlete = repository.getAthlete(fields.athlete);
    if (athlete === undefined) {
      return { error: "NOT_FOUND", line: null };
    }
    const session = repository.getPlan(fields.session);
    if (session === undefined || session.athleteId !== athlete.athleteId) {
      return { error: "NOT_FOUND", line: null };
    }
    if (session.status !== domain.PENDING) {
      return { error: "STATE", line: null };
    }
    const effort = lexer.decodeInt(fields, "effort", 0, 100);
    if (effort.error) {
      return { error: effort.error, line: null };
    }
    if (!journal.record(athlete, session.planId)) {
      return { error: "CAP", line: null };
    }
    const quality = 50 + Math.floor(effort.value / 2);
    const score = Math.floor(session.target * quality / 100)
      + Math.floor(session.sets * session.reps / 4);
    athlete.total += score;
    athlete.fatigue = Math.min(100, athlete.fatigue + 3 + Math.floor(effort.value / 20));
    athlete.completed += 1;
    session.score = score;
    session.status = domain.COMPLETED;
    return {
      error: null,
      line: `OK COMPLETE athlete=${athlete.athleteId} session=${session.planId} score=${score} total=${athlete.total} fatigue=${athlete.fatigue}`,
    };
  }

  function rollback(fields) {
    const error = lexer.requireFields(fields, ["athlete", "steps"]);
    if (error) {
      return { error, line: null };
    }
    const athlete = repository.getAthlete(fields.athlete);
    if (athlete === undefined) {
      return { error: "NOT_FOUND", line: null };
    }
    const steps = lexer.decodeInt(fields, "steps", 1, 10);
    if (steps.error) {
      return { error: steps.error, line: null };
    }
    const snapshots = journal.takeLast(athlete.athleteId, steps.value);
    if (snapshots.length === 0) {
      return { error: "EMPTY", line: null };
    }
    replayAthlete(athlete, snapshots, repository);
    return {
      error: null,
      line: `OK ROLLBACK athlete=${athlete.athleteId} restored=${snapshots.length} total=${athlete.total} fatigue=${athlete.fatigue}`,
    };
  }

  function inspect(fields) {
    const error = lexer.requireFields(fields, [], ["athlete", "session"]);
    if (error) {
      return { error, line: null };
    }
    const keys = Object.keys(fields);
    if (keys.length !== 1) {
      return { error: "ARG", line: null };
    }
    if (keys[0] === "athlete") {
      const athlete = repository.getAthlete(fields.athlete);
      if (athlete === undefined) {
        return { error: "NOT_FOUND", line: null };
      }
      const pending = repository.pendingCount(athlete.athleteId);
      return {
        error: null,
        line: `OK INSPECT athlete=${athlete.athleteId} sport=${athlete.sport} equipment=${athlete.equipment} total=${athlete.total} fatigue=${athlete.fatigue} completed=${athlete.completed} pending=${pending}`,
      };
    }
    const session = repository.getPlan(fields.session);
    if (session === undefined) {
      return { error: "NOT_FOUND", line: null };
    }
    return {
      error: null,
      line: `OK INSPECT session=${session.planId} athlete=${session.athleteId} goal=${session.goal} status=${session.status} score=${session.score}`,
    };
  }

  return { init, plan, complete, rollback, inspect };
}

module.exports = { createOperations };
