const fs = require("fs");
const { statsText } = require("./analytics");
const { History } = require("./history");
const { buy, harvest, plant, sell, step } = require("./mutations");
const {
  ANIMALS, CROPS, GOODS, SEASONS, indexIn, parseInteger, tokenize, upper, WEATHERS,
} = require("./parser");
const { queryAnimals, queryCrops, queryInventory, queryMarket } = require("./query");
const { rankLines } = require("./ranking");
const { Farm } = require("./store");

function printState(farm, history) {
  const weather = WEATHERS[farm.day % WEATHERS.length];
  const animalUnits = farm.animals.reduce((sum, animal) => sum + animal.qty, 0);
  const goods = farm.stock.map((qty, index) => `${GOODS[index]}=${qty}`).join(" ");
  console.log(`STATE day=${farm.day} season=${SEASONS[farm.season]} weather=${weather} cash=${farm.cash} energy=${farm.energy} xp=${farm.xp} level=${farm.level()}`);
  console.log(`FARM crops=${farm.crops.length} animals=${animalUnits}`);
  console.log(`GOODS ${goods}`);
  console.log(`HISTORY depth=${history.depth()}`);
}

function runQuery(farm, tokens) {
  if (tokens.length < 2 || tokens.length > 3) {
    console.log("ERR ARGS");
    return;
  }
  const category = upper(tokens[1]);
  const mode = tokens.length === 3 ? upper(tokens[2]) : "";
  let lines = [];
  if (category === "CROPS") {
    if (!["", "READY", "GROWING"].includes(mode)) {
      console.log("ERR ARGS");
      return;
    }
    lines = queryCrops(farm, mode);
  } else if (category === "ANIMALS") {
    if (!["", "YOUNG", "PRODUCING"].includes(mode)) {
      console.log("ERR ARGS");
      return;
    }
    lines = queryAnimals(farm, mode);
  } else if (category === "INVENTORY") {
    if (mode) {
      console.log("ERR ARGS");
      return;
    }
    lines = queryInventory(farm);
  } else if (category === "MARKET") {
    if (mode) {
      console.log("ERR ARGS");
      return;
    }
    lines = queryMarket(farm);
  } else {
    console.log("ERR UNKNOWN");
    return;
  }
  for (const line of lines) {
    console.log(line);
  }
}

function processCommand(farm, history, tokens) {
  const cmd = upper(tokens[0]);
  if (cmd === "QUIT") {
    return false;
  }
  if (cmd === "INIT") {
    if (tokens.length !== 4) {
      console.log("ERR ARGS");
      return true;
    }
    const cash = parseInteger(tokens[1]);
    const energy = parseInteger(tokens[2]);
    const season = indexIn(SEASONS, tokens[3]);
    if (cash === null || energy === null || cash < 0 || energy < 0 || season < 0) {
      console.log("ERR ARGS");
      return true;
    }
    farm.restore(new Farm(cash, energy, season).snapshot());
    history.clear();
    console.log(`OK INIT day=0 cash=${cash} energy=${energy} season=${SEASONS[season]}`);
    return true;
  }
  if (farm.day < 0) {
    console.log("ERR NO_INIT");
    return true;
  }
  if (cmd === "PLANT") {
    if (tokens.length !== 3) {
      console.log("ERR ARGS");
    } else {
      const kind = indexIn(CROPS, tokens[1]);
      const qty = parseInteger(tokens[2]);
      if (kind < 0 || qty === null) {
        console.log("ERR ARGS");
      } else {
        const before = farm.snapshot();
        const result = plant(farm, kind, qty);
        if (result.ok) {
          history.pushState(before);
        }
        console.log(result.message);
      }
    }
  } else if (cmd === "STEP") {
    if (tokens.length !== 2) {
      console.log("ERR ARGS");
    } else {
      const days = parseInteger(tokens[1]);
      if (days === null) {
        console.log("ERR ARGS");
      } else {
        const before = farm.snapshot();
        const result = step(farm, days);
        if (result.ok) {
          history.pushState(before);
        }
        console.log(result.message);
      }
    }
  } else if (cmd === "HARVEST") {
    if (tokens.length !== 2) {
      console.log("ERR ARGS");
    } else {
      const cropId = parseInteger(tokens[1]);
      if (cropId === null) {
        console.log("ERR ARGS");
      } else {
        const before = farm.snapshot();
        const result = harvest(farm, cropId);
        if (result.ok) {
          history.pushState(before);
        }
        console.log(result.message);
      }
    }
  } else if (cmd === "BUY") {
    if (tokens.length !== 3) {
      console.log("ERR ARGS");
    } else {
      const kind = indexIn(ANIMALS, tokens[1]);
      const qty = parseInteger(tokens[2]);
      if (kind < 0 || qty === null) {
        console.log("ERR ARGS");
      } else {
        const before = farm.snapshot();
        const result = buy(farm, kind, qty);
        if (result.ok) {
          history.pushState(before);
        }
        console.log(result.message);
      }
    }
  } else if (cmd === "SELL") {
    if (tokens.length !== 3) {
      console.log("ERR ARGS");
    } else {
      const good = indexIn(GOODS, tokens[1]);
      const qty = parseInteger(tokens[2]);
      if (good < 0 || qty === null) {
        console.log("ERR ARGS");
      } else {
        const before = farm.snapshot();
        const result = sell(farm, good, qty);
        if (result.ok) {
          history.pushState(before);
        }
        console.log(result.message);
      }
    }
  } else if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      console.log("ERR ARGS");
    } else if (!history.undo(farm)) {
      console.log("ERR NO_HISTORY");
    } else {
      console.log(`OK UNDO day=${farm.day} cash=${farm.cash} energy=${farm.energy}`);
    }
  } else if (cmd === "STATE") {
    if (tokens.length !== 1) {
      console.log("ERR ARGS");
    } else {
      printState(farm, history);
    }
  } else if (cmd === "QUERY") {
    runQuery(farm, tokens);
  } else if (cmd === "STATS") {
    if (tokens.length !== 1) {
      console.log("ERR ARGS");
    } else {
      for (const line of statsText(farm)) {
        console.log(line);
      }
      for (const line of rankLines(farm)) {
        console.log(line);
      }
    }
  } else {
    console.log("ERR UNKNOWN");
  }
  return true;
}

function main() {
  const content = fs.readFileSync(0, "utf8");
  const farm = new Farm(0, 0, 0);
  farm.day = -1;
  const history = new History();
  const lines = content.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (!processCommand(farm, history, tokens)) {
      break;
    }
  }
}

main();
