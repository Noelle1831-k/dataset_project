const fs = require("fs");
const { runLines } = require("./core");

function readStdin() {
  try {
    return fs.readFileSync(0, "utf8");
  } catch (err) {
    return "";
  }
}

function main() {
  const data = readStdin();
  const lines = data.split("\n");
  const engine = runLines(lines);
  for (const line of engine.lines) {
    process.stdout.write(line + "\n");
  }
  return 0;
}

process.exitCode = main();
