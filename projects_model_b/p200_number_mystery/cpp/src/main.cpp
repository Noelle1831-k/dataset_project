#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct CommandResult {
  bool stop = false;
  Status status = Status::Ok;
  vector<string> lines;
};

CommandResult failure(Status status) {
  return CommandResult{false, status, {}};
}

CommandResult handle_filter(Engine& engine, const ParsedLine& line) {
  const Status params = lex_require_params(line, {"min", "max", "parity", "order", "top"}, {});
  if (params != Status::Ok) {
    return failure(params);
  }
  if (!engine.initialized) {
    return failure(Status::State);
  }
  i64 minimum = -999999;
  i64 maximum = 999999;
  i64 top = 0;
  auto status = lex_optional_int(line, "min", -999999, 999999, -999999, minimum);
  if (status != Status::Ok) {
    return failure(status);
  }
  status = lex_optional_int(line, "max", -999999, 999999, 999999, maximum);
  if (status != Status::Ok) {
    return failure(status);
  }
  if (minimum > maximum) {
    return failure(Status::Bounds);
  }
  status = lex_optional_int(line, "top", TOP_MIN, TOP_MAX, 0, top);
  if (status != Status::Ok) {
    return failure(status);
  }
  string parity;
  string order;
  status = lex_text_param(line, "parity", {"any", "even", "odd"}, "any", parity);
  if (status != Status::Ok) {
    return failure(status);
  }
  status = lex_text_param(line, "order", {"asc", "desc"}, "asc", order);
  if (status != Status::Ok) {
    return failure(status);
  }
  const SearchResult selected = search_filter(
      engine.registry.items, minimum, maximum, parity, order, top);
  CommandResult result;
  for (const Entry& entry : selected.entries) {
    result.lines.push_back(format_entry(entry));
  }
  result.lines.push_back(format_filter(
      static_cast<i64>(selected.entries.size()), selected.sum, selected.top));
  return result;
}

CommandResult handle_report(Engine& engine, const ParsedLine& line) {
  const Status params = lex_require_params(line, {"detail"}, {});
  if (params != Status::Ok) {
    return failure(params);
  }
  if (!engine.initialized) {
    return failure(Status::State);
  }
  i64 detail = 0;
  const Status status = lex_optional_int(line, "detail", 0, 1, 0, detail);
  if (status != Status::Ok) {
    return failure(status);
  }
  const Stats stats = calculate_metrics(engine.registry.values(), engine.target);
  CommandResult result;
  if (detail == 1) {
    for (const Entry& entry : engine.registry.items) {
      result.lines.push_back(format_entry(entry));
    }
  }
  const bool alert = engine.alert_for(stats.matched, stats.count);
  result.lines.push_back(format_report(stats, engine.target, engine.passes,
                                       engine.revision, alert));
  return result;
}

CommandResult handle(Engine& engine, const ParsedLine& line) {
  if (line.command == "exit" || line.command == "quit") {
    const Status params = lex_require_params(line, {}, {});
    if (params != Status::Ok) {
      return failure(params);
    }
    CommandResult result;
    result.stop = true;
    return result;
  }
  if (line.command == "init") {
    const Status params = lex_require_params(line, {"level", "mode"}, {"level", "mode"});
    if (params != Status::Ok) {
      return failure(params);
    }
    i64 level = 0;
    string mode;
    auto status = lex_decode_int(line.params.at("level"), LEVEL_MIN, LEVEL_MAX, level);
    if (status != Status::Ok) {
      return failure(status);
    }
    status = lex_text_param(line, "mode", {"asc", "desc"}, "", mode);
    if (status != Status::Ok) {
      return failure(status);
    }
    status = engine.init(level, mode);
    if (status != Status::Ok) {
      return failure(status);
    }
    CommandResult result;
    result.lines.push_back("OK INIT level=" + std::to_string(engine.level)
                           + " mode=" + engine.mode + " target=" + std::to_string(engine.target));
    return result;
  }
  if (line.command == "add") {
    const Status params = lex_require_params(line, {"value"}, {"value"});
    if (params != Status::Ok) {
      return failure(params);
    }
    i64 value = 0;
    const Status status = lex_decode_int(line.params.at("value"), VALUE_MIN, VALUE_MAX, value);
    if (status != Status::Ok) {
      return failure(status);
    }
    Entry created;
    const Status applied = engine.add(value, created);
    if (applied != Status::Ok) {
      return failure(applied);
    }
    CommandResult result;
    result.lines.push_back("OK ADD id=" + std::to_string(created.ident)
                           + " value=" + std::to_string(created.value)
                           + " count=" + std::to_string(engine.registry.count()));
    return result;
  }
  if (line.command == "step") {
    const Status params = lex_require_params(line, {"n"}, {});
    if (params != Status::Ok) {
      return failure(params);
    }
    i64 n = 1;
    const Status decode = lex_optional_int(line, "n", 1, STEP_MAX, 1, n);
    if (decode != Status::Ok) {
      return failure(decode);
    }
    StepReport report;
    const Status applied = engine.step(n, report);
    if (applied != Status::Ok) {
      return failure(applied);
    }
    CommandResult result;
    result.lines.push_back("OK STEP n=" + std::to_string(report.n)
                           + " pass=" + std::to_string(report.passes)
                           + " count=" + std::to_string(report.count)
                           + " match=" + std::to_string(report.matched)
                           + " sum=" + std::to_string(report.sum));
    return result;
  }
  if (line.command == "undo") {
    const Status params = lex_require_params(line, {"n"}, {});
    if (params != Status::Ok) {
      return failure(params);
    }
    i64 n = 1;
    const Status decode = lex_optional_int(line, "n", 1, STEP_MAX, 1, n);
    if (decode != Status::Ok) {
      return failure(decode);
    }
    UndoReport report;
    const Status applied = engine.undo(n, report);
    if (applied != Status::Ok) {
      return failure(applied);
    }
    CommandResult result;
    result.lines.push_back("OK UNDO n=" + std::to_string(report.n)
                           + " count=" + std::to_string(report.count)
                           + " pass=" + std::to_string(report.passes)
                           + " revision=" + std::to_string(report.revision));
    return result;
  }
  if (line.command == "filter") {
    return handle_filter(engine, line);
  }
  if (line.command == "report") {
    return handle_report(engine, line);
  }
  return failure(Status::Syntax);
}

}  // namespace

int main() {
  Engine engine;
  string raw;
  while (std::getline(std::cin, raw)) {
    try {
      bool blank = false;
      ParsedLine line;
      const Status parsed = lex_parse_line(raw, blank, line);
      if (parsed != Status::Ok) {
        std::cout << "ERR " << status_code(parsed) << '\n';
        continue;
      }
      if (blank) {
        continue;
      }
      const CommandResult result = handle(engine, line);
      for (const string& output : result.lines) {
        std::cout << output << '\n';
      }
      if (result.status != Status::Ok) {
        std::cout << "ERR " << status_code(result.status) << '\n';
      }
      if (result.stop) {
        break;
      }
    } catch (...) {
      std::cout << "ERR BOUNDS" << '\n';
    }
  }
  return 0;
}
