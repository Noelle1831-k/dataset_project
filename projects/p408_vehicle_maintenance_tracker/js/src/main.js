"use strict";

const fs = require("fs");
const { splitLine, parseCommand } = require("./parser");
const { Store } = require("./store");
const { addVehicle, serviceVehicle, driveVehicle, dueStatus } = require("./mutations");
const { undo } = require("./history");
const { dueList, historyRows } = require("./query");
const { rankedRows } = require("./ranking");
const { historyHeader, rankHeader } = require("./analytics");

function run(input) {
  const store = new Store();
  const output = [];
  const lines = input.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = splitLine(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const parsed = parseCommand(tokens);
    if (parsed.err) {
      output.push("ERR " + parsed.err);
      continue;
    }
    if (parsed.cmd === "QUIT") {
      break;
    }
    if (parsed.cmd === "ADD") {
      const result = addVehicle(store, parsed.args.vid, parsed.args.interval,
        parsed.args.odometer);
      if (result.err) {
        output.push("ERR " + result.err);
      } else {
        output.push("OK ADD " + result.vehicle.vid + " " +
          result.vehicle.nextDue);
      }
    } else if (parsed.cmd === "SERVICE") {
      const result = serviceVehicle(store, parsed.args.vid,
        parsed.args.mileage, parsed.args.cost, parsed.args.stype);
      if (result.err) {
        output.push("ERR " + result.err);
      } else {
        output.push("OK SERVICE " + result.vehicle.vid + " " +
          result.vehicle.nextDue + " " + result.vehicle.totalCost + " " +
          result.vehicle.serviceCount);
      }
    } else if (parsed.cmd === "DRIVE") {
      const result = driveVehicle(store, parsed.args.vid, parsed.args.miles);
      if (result.err) {
        output.push("ERR " + result.err);
      } else {
        output.push("OK DRIVE " + result.vehicle.vid + " " +
          result.vehicle.odometer + " " + dueStatus(result.vehicle));
      }
    } else if (parsed.cmd === "DUE") {
      const rows = dueList(store, parsed.args.span);
      output.push("DUE " + rows.length);
      for (const row of rows) {
        output.push("D " + row.vid + " " + row.remaining + " " + row.nextDue);
      }
    } else if (parsed.cmd === "HIST") {
      const vehicle = store.find(parsed.args.vid);
      if (vehicle === undefined) {
        output.push("ERR NOENT");
      } else {
        output.push(historyHeader(vehicle));
        for (const event of historyRows(vehicle)) {
          output.push("E " + event.mileage + " " + event.cost + " " +
            event.stype);
        }
      }
    } else if (parsed.cmd === "RANK") {
      const rows = rankedRows(store, parsed.args.top);
      output.push(rankHeader(rows.length, store));
      for (const row of rows) {
        output.push("V " + row[0] + " " + row[1] + " " + row[2] + " " +
          row[3] + " " + row[4]);
      }
    } else if (parsed.cmd === "UNDO") {
      const kind = undo(store);
      if (kind === null) {
        output.push("ERR EMPTY");
      } else {
        output.push("OK UNDO " + kind);
      }
    }
  }
  return output.join("\n") + (output.length > 0 ? "\n" : "");
}

const text = fs.readFileSync(0, "utf8");
process.stdout.write(run(text));
