// Stateful operations and policy guards for expedition turns.
const {
  createExpedition, makeArtifact, validSite, profileSummary,
  STATUS_DIVING, STATUS_SURFACED,
} = require("./domain");
const { intField, parseKeyValues, rejectExtra } = require("./lexer");

function createOperations(startState, registry, journal) {
  let state = startState;

  function bind(nextState) {
    state = nextState;
    registry.bind(state);
  }

  function init(tokens) {
    const parsed = parseKeyValues(tokens);
    if (!parsed.ok) {
      return [`ERR ARG ${parsed.bad}`];
    }
    const extra = rejectExtra(parsed.fields, ["capacity", "oxygen"]);
    if (extra !== null) {
      return [`ERR ARG ${extra}`];
    }
    const capacity = intField(parsed.fields, "capacity", 60, 1, 500);
    const oxygen = intField(parsed.fields, "oxygen", 100, 1, 200);
    if (capacity === null || oxygen === null) {
      return ["ERR ARG capacity/oxygen"];
    }
    const previous = state;
    bind(createExpedition(capacity, oxygen, previous));
    journal.clear();
    return [`OK INIT capacity=${capacity} oxygen=${oxygen} runs=${previous.runs.length}`];
  }

  function dive(tokens) {
    if (!state.initialized) {
      return ["ERR INIT"];
    }
    const parsed = parseKeyValues(tokens);
    if (!parsed.ok || Object.keys(parsed.fields).length !== 1 || !parsed.fields.site) {
      return [`ERR ARG ${parsed.bad || "site"}`];
    }
    const site = parsed.fields.site;
    if (!validSite(site)) {
      return [`ERR SITE ${site}`];
    }
    if (state.status === STATUS_SURFACED) {
      return ["ERR STATE surfaced"];
    }
    const profile = profileSummary(site);
    if (state.oxygen < profile.cost) {
      return [`ERR OXYGEN needed=${profile.cost} available=${state.oxygen}`];
    }
    journal.record(state);
    state.turn += 1;
    state.dives += 1;
    state.site = site;
    state.depth = profile.depth;
    state.oxygen -= profile.cost;
    state.status = STATUS_DIVING;
    const artifact = registry.add(makeArtifact(state, site));
    if (artifact.hazard) {
      state.oxygen = Math.max(0, state.oxygen - 10);
    }
    const hazard = artifact.hazard ? "current" : "none";
    return [
      `OK DIVE turn=${state.turn} site=${site} depth=${profile.depth} oxygen=${state.oxygen}`,
      `FIND id=${artifact.id} type=${artifact.type} weight=${artifact.weight} value=${artifact.value} hazard=${hazard}`,
    ];
  }

  function collect(tokens) {
    if (!state.initialized) {
      return ["ERR INIT"];
    }
    const parsed = parseKeyValues(tokens);
    if (!parsed.ok || Object.keys(parsed.fields).length !== 1 || !parsed.fields.id) {
      return [`ERR ARG ${parsed.bad || "id"}`];
    }
    const id = intField(parsed.fields, "id", -1, 1, 1000000);
    if (id === null) {
      return ["ERR ARG id"];
    }
    if (state.status !== STATUS_DIVING) {
      return ["ERR STATE not-diving"];
    }
    const artifact = registry.find(id);
    if (artifact === null) {
      return [`ERR ID ${id}`];
    }
    if (artifact.collected) {
      return [`ERR COLLECTED id=${id}`];
    }
    const free = state.capacity - state.cargoWeight;
    if (artifact.weight > free) {
      return [`ERR CAPACITY id=${id} weight=${artifact.weight} free=${free}`];
    }
    journal.record(state);
    registry.collect(artifact);
    return [`OK COLLECT id=${id} cargo_count=${state.cargoCount} cargo_weight=${state.cargoWeight} cargo_value=${state.cargoValue}`];
  }

  function surface(tokens) {
    if (!state.initialized) {
      return ["ERR INIT"];
    }
    if (tokens.length > 0) {
      return ["ERR ARG surface"];
    }
    if (state.status !== STATUS_DIVING || state.dives === 0) {
      return ["ERR STATE no-dive"];
    }
    journal.record(state);
    const score = state.cargoValue + state.cargoWeight * 3 + state.dives * 5;
    const run = state.nextRun;
    registry.archive({
      run, score, cargo: state.cargoCount, weight: state.cargoWeight, turns: state.turn,
    });
    state.nextRun += 1;
    state.status = STATUS_SURFACED;
    return [`OK SURFACE run=${run} score=${score} cargo=${state.cargoCount} weight=${state.cargoWeight} turns=${state.turn}`];
  }

  function rollback(tokens) {
    if (!state.initialized) {
      return ["ERR INIT"];
    }
    const parsed = parseKeyValues(tokens);
    if (!parsed.ok) {
      return [`ERR ARG ${parsed.bad}`];
    }
    const extra = rejectExtra(parsed.fields, ["steps"]);
    if (extra !== null) {
      return [`ERR ARG ${extra}`];
    }
    const steps = intField(parsed.fields, "steps", 1, 1, 50);
    if (steps === null) {
      return ["ERR ARG steps"];
    }
    const outcome = journal.restore(steps);
    if (outcome.error === "EMPTY") {
      return ["ERR EMPTY"];
    }
    if (outcome.error === "STEPS") {
      return [`ERR STEPS steps=${steps} available=${journal.size()}`];
    }
    bind(outcome.target);
    return [`OK ROLLBACK steps=${steps} turn=${state.turn} status=${state.status} dives=${state.dives}`];
  }

  return {
    get state() { return state; },
    init, dive, collect, surface, rollback, bind,
  };
}

module.exports = { createOperations };
