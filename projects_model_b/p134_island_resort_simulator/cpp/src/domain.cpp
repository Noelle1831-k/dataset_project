#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

Facility makeFacility(const string &fid, const string &kind, i64 cost, i64 appeal, i64 capacity) {
  Facility facility;
  facility.fid = fid; facility.kind = kind;
  facility.cost = cost; facility.appeal = appeal; facility.capacity = capacity;
  return facility;
}

string statusOf(const State &state) {
  return (state.target > 0 && state.reputation >= state.target) ? "TARGET" : "OPEN";
}

Snapshot capture(const State &state, const Registry &registry) {
  Snapshot snapshot;
  snapshot.state = state;
  snapshot.facilities = registry.all();
  return snapshot;
}

pair<State, vector<Facility>> restore(const Snapshot &snapshot) {
  State state = snapshot.state;
  vector<Facility> facilities;
  facilities.reserve(snapshot.facilities.size());
  for (const Facility &item : snapshot.facilities) {
    facilities.push_back(makeFacility(item.fid, item.kind, item.cost, item.appeal, item.capacity));
  }
  return {state, facilities};
}
}
