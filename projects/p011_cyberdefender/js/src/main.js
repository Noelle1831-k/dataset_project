"use strict";

const fs = require("fs");
const { Store, execute } = require("./core");

function main() {
  let input = "";
  try {
    input = fs.readFileSync(0, "utf8");
  } catch (err) {
    input = "";
  }
  const store = new Store();
  const lines = input.split("\n");
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    if (line === "QUIT") {
      break;
    }
    const res = execute(store, line);
    if (res !== null && res !== undefined) {
      process.stdout.write(res + "\n");
    }
  }
}

main();
