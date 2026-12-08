"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { applyStrategy, runSteps } = require("./ops");
const { createJournal } = require("./journal");
const search = require("./search");
const metrics = require("./metrics");

function result(lines, stop = false) {
  return { lines, stop };
}

function failure(code) {
  return result(["ERR " + code]);
}

class RacingApp {
  constructor() {
    this.state = domain.createRaceState(domain.createConfig(1200, 3, 80));
    this.journal = createJournal();
    this.registry = createRegistry(this.state);
    this.stop = false;
  }

  bindState(state) {
    this.state = state;
    this.registry = createRegistry(state);
  }

  handleInit(line) {
    if (lexer.checkKeys(line, ["track", "laps", "grip"])) {
      return failure("SYNTAX");
    }
    const [track, trackCode] = lexer.getInt(line, "track", 1000, 5000);
    if (trackCode) return failure(trackCode);
    const [laps, lapsCode] = lexer.getInt(line, "laps", 1, 20);
    if (lapsCode) return failure(lapsCode);
    const [grip, gripCode] = lexer.getInt(line, "grip", 20, 100);
    if (gripCode) return failure(gripCode);
    this.bindState(domain.createRaceState(domain.createConfig(track, laps, grip)));
    this.journal.clear();
    return result([`OK INIT track=${track} laps=${laps} grip=${grip} tick=0 cars=0`]);
  }

  handleRegister(line) {
    const allowed = ["id", "team", "speed", "grip", "boost", "mode", "aggression"];
    if (lexer.checkKeys(line, allowed)) return failure("SYNTAX");
    const [cid, idCode] = lexer.getName(line, "id");
    if (idCode) return failure(idCode);
    const [team, teamCode] = lexer.getName(line, "team");
    if (teamCode) return failure(teamCode);
    const [speed, speedCode] = lexer.getInt(line, "speed", 1, 100);
    if (speedCode) return failure(speedCode);
    const [grip, gripCode] = lexer.getInt(line, "grip", 1, 100);
    if (gripCode) return failure(gripCode);
    const [boost, boostCode] = lexer.getInt(line, "boost", 1, 100);
    if (boostCode) return failure(boostCode);
    const [aggression, aggrCode] = lexer.getInt(line, "aggression", 0, 100, false);
    if (aggrCode) return failure(aggrCode);
    const [mode, modeCode] = lexer.getChoice(line, "mode", domain.MODES, false);
    if (modeCode) return failure(modeCode);
    const car = domain.createCar(cid, team, speed, grip, boost, mode || "PACE", aggression);
    if (!domain.validCarFields(speed, grip, boost, aggression)) return failure("RANGE");
    if (this.registry.has(cid)) return failure("DUPLICATE");
    if (this.registry.count() >= domain.MAX_CARS) return failure("RANGE");
    this.journal.push(this.state);
    this.registry.add(car);
    return result([
      `OK REGISTER id=${cid} team=${team} speed=${speed} grip=${grip} boost=${boost} ` +
      `mode=${car.mode} aggression=${aggression}`,
    ]);
  }

  handleStrategy(line) {
    if (lexer.checkKeys(line, ["id", "mode", "aggression"])) return failure("SYNTAX");
    const [cid, idCode] = lexer.getName(line, "id");
    if (idCode) return failure(idCode);
    const [mode, modeCode] = lexer.getChoice(line, "mode", domain.MODES);
    if (modeCode) return failure(modeCode);
    const [aggression, aggrCode] = lexer.getInt(line, "aggression", 0, 100, false);
    if (aggrCode) return failure(aggrCode);
    const car = this.registry.find(cid);
    if (car === undefined) return failure("NOT_FOUND");
    this.journal.push(this.state);
    const code = applyStrategy(car, mode, aggression);
    if (code) {
      this.journal.pop();
      return failure(code);
    }
    return result([`OK STRATEGY id=${cid} mode=${mode} aggression=${aggression}`]);
  }

  handleStep(line) {
    if (lexer.checkKeys(line, ["n"])) return failure("SYNTAX");
    const [count, countCode] = lexer.getInt(line, "n", 1, 20);
    if (countCode) return failure(countCode);
    if (this.registry.count() === 0) return failure("EMPTY");
    if (this.registry.activeCount() === 0) return failure("COMPLETE");
    this.journal.push(this.state);
    const lines = [];
    runSteps(this.state, count, (text) => lines.push(text));
    return result(lines);
  }

  handleStandings(line) {
    if (lexer.checkKeys(line, ["team", "min_score", "sort", "top"])) return failure("SYNTAX");
    const [team, teamCode] = lexer.getName(line, "team", false);
    if (teamCode) return failure(teamCode);
    const [minScore, scoreCode] = lexer.getInt(line, "min_score", 0, 1000000, false);
    if (scoreCode) return failure(scoreCode);
    const [sortModeRaw, sortCode] = lexer.getChoice(line, "sort", search.SORTS, false);
    if (sortCode) return failure(sortCode);
    const [topRaw, topCode] = lexer.getInt(line, "top", 1, domain.MAX_CARS, false);
    if (topCode) return failure(topCode);
    const sortMode = sortModeRaw || "score";
    const top = topRaw || domain.MAX_CARS;
    const teamFilter = team || null;
    const cohort = search.selectCars(this.state, teamFilter, minScore);
    if (cohort.length === 0) return failure("EMPTY");
    const ranked = search.rankCars(this.state, teamFilter, minScore, sortMode, top);
    const lines = [`LEADERBOARD count=${cohort.length} shown=${ranked.length} sort=${sortMode}`];
    ranked.forEach((car, index) => lines.push(metrics.rankLine(index + 1, car)));
    lines.push(metrics.metricLine(metrics.evaluateMetrics(cohort)));
    return result(lines);
  }

  handleInspect(line) {
    if (lexer.checkKeys(line, ["id"])) return failure("SYNTAX");
    const [cid, idCode] = lexer.getName(line, "id");
    if (idCode) return failure(idCode);
    const car = this.registry.find(cid);
    if (car === undefined) return failure("NOT_FOUND");
    return result([metrics.carLine(car)]);
  }

  handleUndo(line) {
    if (lexer.checkKeys(line, ["steps"])) return failure("SYNTAX");
    const [stepsRaw, stepsCode] = lexer.getInt(line, "steps", 1, 50, false);
    if (stepsCode) return failure(stepsCode);
    const steps = stepsRaw || 1;
    const restored = this.journal.undo(steps);
    if (restored.code) return failure(restored.code);
    this.bindState(restored.state);
    return result([`OK UNDO steps=${steps} tick=${this.state.tick} cars=${this.state.cars.length}`]);
  }

  dispatch(line) {
    switch (line.command) {
      case "INIT": return this.handleInit(line);
      case "REGISTER": return this.handleRegister(line);
      case "STRATEGY": return this.handleStrategy(line);
      case "STEP": return this.handleStep(line);
      case "STANDINGS": return this.handleStandings(line);
      case "INSPECT": return this.handleInspect(line);
      case "UNDO": return this.handleUndo(line);
      case "EXIT":
      case "QUIT":
        return Object.keys(line.pairs).length === 0 ? result([], true) : failure("SYNTAX");
      default: return failure("UNKNOWN");
    }
  }

  execute(raw) {
    const parsed = lexer.parseLine(raw);
    if (parsed.code) return failure(parsed.code);
    return this.dispatch(parsed.line);
  }

  run(input) {
    const output = [];
    const source = input.split(/\r?\n/);
    for (const raw of source) {
      if (!raw.trim()) continue;
      let answer;
      try {
        answer = this.execute(raw);
      } catch (error) {
        answer = failure("SYNTAX");
      }
      for (const line of answer.lines) output.push(line);
      if (answer.stop) {
        this.stop = true;
        break;
      }
    }
    if (output.length > 0) {
      process.stdout.write(output.join("\n") + "\n");
    }
    return 0;
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const app = new RacingApp();
  return app.run(input);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { RacingApp };
