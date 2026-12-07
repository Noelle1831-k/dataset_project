#include "common.hpp"

using namespace std;

namespace engine {

Router::Router() : registry(), journal(), engine(registry, journal) {}

namespace {

typedef vector<string> (*HandlerFn)(Router &, const Request &);

vector<string> err_line(const string &err) {
  return vector<string>(1, "ERR " + err);
}

vector<string> do_register(Router &router, const Request &req) {
  string err;
  i64 id = 0;
  i64 dist = 0;
  i64 mins = 0;
  i64 budget = 0;
  string name;
  string route;
  if (lex_req_int(req, "id", id, err) != ST_OK) {
    return err_line(err);
  }
  if (lex_req_word(req, "name", name, err) != ST_OK) {
    return err_line(err);
  }
  if (lex_req_word(req, "route", route, err) != ST_OK) {
    return err_line(err);
  }
  if (lex_req_int(req, "dist", dist, err) != ST_OK) {
    return err_line(err);
  }
  if (lex_req_int(req, "mins", mins, err) != ST_OK) {
    return err_line(err);
  }
  if (lex_req_int(req, "budget", budget, err) != ST_OK) {
    return err_line(err);
  }
  Trip trip;
  const StatusCode status =
      router.engine.register_trip(id, name, route, dist, mins, budget, trip, err);
  if (status != ST_OK) {
    return err_line(err);
  }
  vector<string> lines;
  lines.push_back("OK REGISTER id=" + to_string(trip.id) + " score=" + to_string(trip.score));
  return lines;
}

vector<string> do_update(Router &router, const Request &req) {
  string err;
  i64 id = 0;
  if (lex_req_int(req, "id", id, err) != ST_OK) {
    return err_line(err);
  }
  TripPatch patch;
  if (req.has("dist")) {
    if (lex_opt_int(req, "dist", 0, patch.dist, err) != ST_OK) {
      return err_line(err);
    }
    patch.has_dist = true;
  }
  if (req.has("mins")) {
    if (lex_opt_int(req, "mins", 0, patch.mins, err) != ST_OK) {
      return err_line(err);
    }
    patch.has_mins = true;
  }
  if (req.has("budget")) {
    if (lex_opt_int(req, "budget", 0, patch.budget, err) != ST_OK) {
      return err_line(err);
    }
    patch.has_budget = true;
  }
  if (req.has("route")) {
    if (lex_opt_word(req, "route", patch.route, err) != ST_OK) {
      return err_line(err);
    }
    patch.has_route = true;
  }
  if (req.has("status")) {
    if (lex_req_enum(req, "status", dom_statuses(), patch.status, err) != ST_OK) {
      return err_line(err);
    }
    patch.has_status = true;
  }
  Trip trip;
  const StatusCode status = router.engine.update_trip(id, patch, trip, err);
  if (status != ST_OK) {
    return err_line(err);
  }
  vector<string> lines;
  lines.push_back("OK UPDATE id=" + to_string(trip.id) + " status=" + trip.status +
                  " score=" + to_string(trip.score));
  return lines;
}

vector<string> do_remove(Router &router, const Request &req) {
  string err;
  i64 id = 0;
  if (lex_req_int(req, "id", id, err) != ST_OK) {
    return err_line(err);
  }
  Trip trip;
  const StatusCode status = router.engine.remove_trip(id, trip, err);
  if (status != ST_OK) {
    return err_line(err);
  }
  return vector<string>(1, "OK REMOVE id=" + to_string(trip.id));
}

vector<string> do_rollback(Router &router, const Request &req) {
  string err;
  i64 steps = 1;
  if (lex_opt_int(req, "steps", 1, steps, err) != ST_OK) {
    return err_line(err);
  }
  if (steps < 0) {
    return err_line("BAD_STEPS");
  }
  const size_t applied = router.engine.rollback(steps);
  vector<string> lines;
  lines.push_back("ROLLBACK ok=" + to_string(static_cast<i64>(applied)) +
                  " depth=" + to_string(static_cast<i64>(router.journal.depth())));
  return lines;
}

vector<string> do_filter(Router &router, const Request &req) {
  string err;
  string route;
  const bool has_route = req.has("route");
  if (has_route && lex_opt_word(req, "route", route, err) != ST_OK) {
    return err_line(err);
  }
  i64 low = 0;
  i64 high = 0;
  const bool has_min = req.has("min");
  const bool has_max = req.has("max");
  if (has_min && lex_opt_int(req, "min", 0, low, err) != ST_OK) {
    return err_line(err);
  }
  if (has_max && lex_opt_int(req, "max", 0, high, err) != ST_OK) {
    return err_line(err);
  }
  string status;
  const bool has_status = req.has("status");
  if (has_status && lex_req_enum(req, "status", dom_statuses(), status, err) != ST_OK) {
    return err_line(err);
  }
  const vector<string> orders = {"ASC", "DESC"};
  string order;
  if (lex_opt_enum(req, "order", orders, "ASC", order, err) != ST_OK) {
    return err_line(err);
  }
  if (has_min && (low < 0 || low > kMaxBps)) {
    return err_line("BAD_RANGE");
  }
  if (has_max && (high < 0 || high > kMaxBps)) {
    return err_line("BAD_RANGE");
  }
  if (has_min && has_max && low > high) {
    return err_line("BAD_RANGE");
  }
  const vector<Trip> found = srch_filter(router.registry, has_route, route, has_min, low, has_max,
                                         high, has_status, status, order == "DESC");
  vector<string> lines;
  lines.push_back("FILTER count=" + to_string(static_cast<i64>(found.size())));
  for (size_t i = 0; i < found.size(); ++i) {
    lines.push_back(met_render_trip(found[i]));
  }
  return lines;
}

vector<string> do_leaderboard(Router &router, const Request &req) {
  string err;
  i64 k = 5;
  if (lex_opt_int(req, "k", 5, k, err) != ST_OK) {
    return err_line(err);
  }
  if (k < 0) {
    return err_line("BAD_K");
  }
  string route;
  const bool has_route = req.has("route");
  if (has_route && lex_opt_word(req, "route", route, err) != ST_OK) {
    return err_line(err);
  }
  string status;
  const bool has_status = req.has("status");
  if (has_status && lex_req_enum(req, "status", dom_statuses(), status, err) != ST_OK) {
    return err_line(err);
  }
  const vector<Trip> ranked = srch_topk(router.registry, k, has_route, route, has_status, status);
  vector<string> lines;
  lines.push_back("LEADERBOARD count=" + to_string(static_cast<i64>(ranked.size())));
  for (size_t i = 0; i < ranked.size(); ++i) {
    lines.push_back(met_render_rank(static_cast<i64>(i + 1), ranked[i]));
  }
  return lines;
}

vector<string> do_report(Router &router, const Request &req) {
  (void)req;
  return vector<string>(1, met_render_report(met_compute(router.registry)));
}

vector<string> do_inspect(Router &router, const Request &req) {
  string err;
  i64 id = 0;
  if (lex_req_int(req, "id", id, err) != ST_OK) {
    return err_line(err);
  }
  const Trip *trip = router.registry.get(id);
  if (trip == NULL) {
    return err_line("NOT_FOUND");
  }
  return vector<string>(1, met_render_inspect(*trip, router.journal.depth()));
}

}  // namespace

vector<string> Router::handle(const Request &req, bool &stop) {
  stop = false;
  if (req.verb == "EXIT" || req.verb == "QUIT") {
    stop = true;
    return vector<string>();
  }
  static const map<string, HandlerFn> handlers = {
      {"REGISTER", &do_register},   {"UPDATE", &do_update},       {"REMOVE", &do_remove},
      {"ROLLBACK", &do_rollback},   {"FILTER", &do_filter},       {"LEADERBOARD", &do_leaderboard},
      {"REPORT", &do_report},       {"INSPECT", &do_inspect},
  };
  map<string, HandlerFn>::const_iterator found = handlers.find(req.verb);
  if (found == handlers.end()) {
    return vector<string>(1, "ERR UNKNOWN_CMD");
  }
  return found->second(*this, req);
}

int run_stream(istream &in, ostream &out) {
  Router router;
  string line;
  while (getline(in, line)) {
    Request req;
    string err;
    const StatusCode status = lex_split(line, req, err);
    if (status != ST_OK) {
      out << "ERR " << err << "\n";
      continue;
    }
    if (req.blank) {
      continue;
    }
    bool stop = false;
    const vector<string> lines = router.handle(req, stop);
    for (size_t i = 0; i < lines.size(); ++i) {
      out << lines[i] << "\n";
    }
    if (stop) {
      break;
    }
  }
  return 0;
}

}  // namespace engine

int main() {
  return engine::run_stream(std::cin, std::cout);
}
