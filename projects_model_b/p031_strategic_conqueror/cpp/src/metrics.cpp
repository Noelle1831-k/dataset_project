#include "common.hpp"
using namespace std;
using namespace engine;

OwnedSummary engine::owned_summary(const Registry &registry) {
  OwnedSummary summary;
  for (const Territory &territory : registry.owned()) {
    summary.owned += 1;
    summary.value += territory.value;
    summary.power += territory_power(territory);
  }
  summary.average = summary.owned > 0 ? summary.value / summary.owned : 0;
  return summary;
}

vector<string> engine::report_lines(const Registry &registry, const Empire &empire) {
  OwnedSummary summary = owned_summary(registry);
  vector<string> lines;
  ostringstream head;
  head << "REPORT TURN=" << empire.turn << " GOLD=" << empire.gold
       << " TROOPS=" << empire.troops << " CAPACITY=" << empire.capacity
       << " OWNED=" << summary.owned << " CAPTURED=" << empire.captured
       << " VALUE=" << summary.value << " POWER=" << summary.power
       << " AVERAGE=" << summary.average;
  lines.push_back(head.str());
  for (const Territory &territory : leaderboard(registry, 3)) {
    ostringstream rank;
    rank << "RANK id=" << territory.tid << " value=" << territory.value
         << " defense=" << territory.defense << " terrain=" << territory.terrain;
    lines.push_back(rank.str());
  }
  return lines;
}

string engine::status_code(Status status) {
  switch (status) {
    case Status::Ok: return "";
    case Status::NotFound: return "ERR NOT_FOUND";
    case Status::Empty: return "ERR EMPTY_JOURNAL";
    case Status::Range: return "ERR ARG_RANGE";
    case Status::Type: return "ERR ARG_TYPE";
    case Status::Value: return "ERR ARG_VALUE";
    case Status::Key: return "ERR ARG_KEY";
    case Status::Missing: return "ERR ARG_MISSING";
    case Status::Syntax: return "ERR SYNTAX";
    case Status::Duplicate: return "ERR ARG_DUP";
    case Status::Troops: return "ERR TROOPS";
    case Status::Gold: return "ERR GOLD";
    case Status::Capacity: return "ERR CAPACITY";
    case Status::Owned: return "ERR OWNED";
    case Status::Cmd: return "ERR CMD";
    case Status::NoInit: return "ERR NO_INIT";
    default: return "ERR INTERNAL";
  }
}
