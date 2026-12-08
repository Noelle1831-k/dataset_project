#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const map<string, set<string>>& command_args() {
  static const map<string, set<string>> table = {
      {"RESCUE", {"id", "species", "habitat", "health"}},
      {"CARE", {"id", "kind", "units"}},
      {"RELEASE", {"id"}},
      {"ROLLBACK", {"steps"}},
      {"FILTER", {"species", "habitat", "status", "min_wellness"}},
      {"LEADERBOARD", {"top"}},
      {"STATS", {}},
  };
  return table;
}

}  // namespace

Args normalize(const string& command, const vector<Token>& pairs) {
  Args args = decode_args(pairs, command_args().at(command));
  if (command == "RESCUE") {
    require_keys(args, {"id", "species", "habitat", "health"});
    args["id"] = decode_id(args.at("id"));
    args["species"] = decode_choice(args.at("species"), kSpecies);
    args["habitat"] = decode_choice(args.at("habitat"), kHabitats);
    args["health"] = to_string(decode_int(args.at("health"), 0, 100));
  } else if (command == "CARE") {
    require_keys(args, {"id", "kind", "units"});
    args["id"] = decode_id(args.at("id"));
    args["kind"] = decode_choice(args.at("kind"), kCareKinds);
    args["units"] = to_string(decode_int(args.at("units"), 1, 9));
  } else if (command == "RELEASE") {
    require_keys(args, {"id"});
    args["id"] = decode_id(args.at("id"));
  } else if (command == "ROLLBACK") {
    require_keys(args, {"steps"});
    args["steps"] = to_string(decode_int(args.at("steps"), 1, 512));
  } else if (command == "FILTER") {
    if (args.count("species") != 0) {
      args["species"] = decode_choice(args.at("species"), kSpecies);
    }
    if (args.count("habitat") != 0) {
      args["habitat"] = decode_choice(args.at("habitat"), kHabitats);
    }
    if (args.count("status") != 0) {
      args["status"] = decode_choice(args.at("status"), kStatuses);
    }
    if (args.count("min_wellness") != 0) {
      args["min_wellness"] = to_string(decode_int(args.at("min_wellness"), 0, 100));
    }
  } else if (command == "LEADERBOARD") {
    require_keys(args, {"top"});
    args["top"] = to_string(decode_int(args.at("top"), 1, 50));
  }
  return args;
}

vector<string> dispatch(Engine& engine, Repository& registry, Journal& journal,
                        const string& command, const Args& args) {
  if (command == "RESCUE") {
    return {engine.rescue(args)};
  }
  if (command == "CARE") {
    return {engine.care(args)};
  }
  if (command == "RELEASE") {
    return {engine.release(args)};
  }
  if (command == "ROLLBACK") {
    if (journal.replay(registry, stoll(args.at("steps"))) != Status::Ok) {
      throw RequestError(Status::Empty, "EMPTY");
    }
    return {"OK ROLLBACK steps=" + args.at("steps") +
            " depth=" + to_string(journal.depth())};
  }
  if (command == "FILTER") {
    const vector<Animal> rows = filter_residents(registry, args);
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(rows.size()));
    for (const Animal& animal : rows) {
      lines.push_back(render_row(animal));
    }
    return lines;
  }
  if (command == "LEADERBOARD") {
    const vector<Animal> rows = rank_residents(registry, stoll(args.at("top")));
    vector<string> lines;
    lines.push_back("OK LEADERBOARD count=" + to_string(rows.size()));
    for (const Animal& animal : rows) {
      lines.push_back(render_row(animal));
    }
    return lines;
  }
  return {summarize(registry)};
}

int run(istream& input, ostream& output) {
  Repository registry;
  Journal journal;
  Engine engine;
  engine.registry = &registry;
  engine.journal = &journal;

  string line;
  while (getline(input, line)) {
    try {
      string command;
      vector<Token> pairs;
      tokenize(line, command, pairs);
      if (command.empty()) {
        continue;
      }
      if (command == "EXIT" || command == "QUIT") {
        break;
      }
      if (command_args().count(command) == 0) {
        throw RequestError(Status::BadArg, "UNKNOWN");
      }
      const Args args = normalize(command, pairs);
      for (const string& row : dispatch(engine, registry, journal, command, args)) {
        output << row << '\n';
      }
    } catch (const RequestError& error) {
      output << "ERR " << error.code() << '\n';
    }
  }
  return 0;
}

}  // namespace engine

int main() {
  std::ios::sync_with_stdio(false);
  return engine::run(std::cin, std::cout);
}
