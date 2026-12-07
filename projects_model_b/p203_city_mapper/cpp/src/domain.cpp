#include "common.hpp"

using namespace std;

namespace engine {

bool validId(const string& value) {
  if (value.empty() || value.size() > 12) return false;
  char first = value[0];
  if (!isalnum(static_cast<unsigned char>(first))) return false;
  for (char ch : value) {
    bool valid = isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-';
    if (!valid) return false;
  }
  return true;
}

i64 checkedInt(i64 value, i64 low, i64 high) {
  if (value < low || value > high) throw CliError(Status::BadArg);
  return value;
}

string checkedMode(const string& value) {
  if (value != "walk" && value != "cycle" && value != "bus" && value != "rail") {
    throw CliError(Status::BadArg);
  }
  return value;
}

string checkedStatus(const string& value) {
  if (value != "open" && value != "closed") throw CliError(Status::BadArg);
  return value;
}

Station buildStation(const Params& fields) {
  string id = fields.get("id");
  if (!validId(id)) throw CliError(Status::BadArg);
  Station station;
  station.id = id;
  station.zone = checkedInt(decodeInt(fields, "zone"), 1, 10);
  station.hub = checkedInt(decodeInt(fields, "hub"), 0, 1);
  return station;
}

Route buildRoute(const Params& fields) {
  Route route;
  route.id = fields.get("id");
  route.from = fields.get("from");
  route.to = fields.get("to");
  if (!validId(route.id) || !validId(route.from) || !validId(route.to)) {
    throw CliError(Status::BadArg);
  }
  if (route.from == route.to) throw CliError(Status::BadArg);
  route.mode = checkedMode(fields.get("mode"));
  route.minutes = checkedInt(decodeInt(fields, "minutes"), 1, 1440);
  route.distance = checkedInt(decodeInt(fields, "distance"), 1, 100000);
  route.fare = checkedInt(decodeInt(fields, "fare"), 0, 100000);
  route.emission = checkedInt(decodeInt(fields, "emission"), 0, 100000);
  route.traffic = checkedInt(decodeInt(fields, "traffic", false, 0), 0, 5000);
  route.status = "open";
  return route;
}

i64 effectiveMinutes(const Route& route) {
  return (route.minutes * (10000 + route.traffic) + 9999) / 10000;
}

}  // namespace engine
