"use strict";

// stdin-to-stdout table router for the collage layout CLI.
const fs = require("fs");
const { ProtocolError, parseLine, requireExact } = require("./lexer");
const { renderReport } = require("./metrics");
const { createOperationEngine } = require("./ops");
const { renderPhoto, selectLayers } = require("./search");

function run(text) {
  const engine = createOperationEngine();
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    try {
      const parsed = parseLine(raw);
      if (parsed.command === null) {
        continue;
      }
      const command = parsed.command;
      const fields = parsed.fields;
      if (command === "EXIT" || command === "QUIT") {
        if (Object.keys(fields).length > 0) {
          throw new ProtocolError("SYNTAX");
        }
        break;
      }
      if (["CREATE", "PLACE", "ADJUST", "STYLE", "ROLLBACK"].includes(command)) {
        for (const line of engine.apply(command, fields)) {
          console.log(line);
        }
        continue;
      }
      if (command === "FILTER") {
        const selected = selectLayers(engine.state.getRegistry().allPhotos(), fields);
        console.log(`OK FILTER matched=${selected.length}`);
        for (const photo of selected) {
          console.log(renderPhoto(photo));
        }
        continue;
      }
      if (command === "REPORT") {
        requireExact(fields, ["template"]);
        const registry = engine.state.getRegistry();
        const template = registry.getTemplate(fields.template);
        console.log(renderReport(template, registry.photosFor(template.id)));
        continue;
      }
      throw new ProtocolError("SYNTAX");
    } catch (error) {
      const code = error && error.code ? error.code : "SYNTAX";
      console.log(`ERR ${code}`);
    }
  }
  return 0;
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { run };
