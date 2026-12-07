#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

ReportStats summarize(i64 stationCount, const vector<Route>& routes) {
  ReportStats stats;
  stats.stations = stationCount;
  stats.routes = static_cast<i64>(routes.size());
  if (routes.empty()) return stats;
  vector<i64> minutes;
  for (const Route& route : routes) {
    minutes.push_back(route.minutes);
    stats.fare += route.fare;
    stats.distance += route.distance;
    stats.emission += route.emission;
  }
  sort(minutes.begin(), minutes.end());
  i64 totalMinutes = 0;
  for (i64 value : minutes) totalMinutes += value;
  i64 count = stats.routes;
  stats.avg = totalMinutes / count;
  stats.median = minutes[static_cast<size_t>((count - 1) / 2)];
  i64 p90Index = (90 * count + 99) / 100 - 1;
  stats.p90 = minutes[static_cast<size_t>(p90Index)];
  return stats;
}

string formatReport(const ReportStats& stats) {
  return "REPORT routes=" + to_string(stats.routes) +
         " stations=" + to_string(stats.stations) +
         " avg_min=" + to_string(stats.avg) +
         " median_min=" + to_string(stats.median) +
         " p90_min=" + to_string(stats.p90) +
         " total_fare=" + to_string(stats.fare) +
         " total_distance=" + to_string(stats.distance) +
         " emission=" + to_string(stats.emission);
}

string formatRoute(const Route& route) {
  return "ROUTE id=" + route.id + " from=" + route.from + " to=" + route.to +
         " mode=" + route.mode + " minutes=" + to_string(route.minutes) +
         " traffic=" + to_string(route.traffic) + " status=" + route.status +
         " fare=" + to_string(route.fare) + " distance=" + to_string(route.distance) +
         " emission=" + to_string(route.emission);
}

vector<string> formatFilter(const vector<Route>& routes) {
  vector<string> lines;
  lines.push_back("FILTER count=" + to_string(routes.size()));
  for (const Route& route : routes) lines.push_back(formatRoute(route));
  return lines;
}

}  // namespace engine
