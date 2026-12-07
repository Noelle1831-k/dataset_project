#include "app.hpp"

#include <iostream>

std::string dispatch_command(Store &st, History &log, const std::string &name,
    const std::vector<std::string> &args) {
  if (name == "INIT") {
    return op_init(st, log, args);
  }
  if (name == "VISIT") {
    return op_visit(st, log, args);
  }
  if (name == "SCAN") {
    return op_scan(st, log, args);
  }
  if (name == "REPAIR") {
    return op_repair(st, log, args);
  }
  if (name == "UNDO") {
    return op_undo(st, log, args);
  }
  if (name == "REPORT") {
    return op_report(st, args);
  }
  if (name == "CATALOG") {
    return op_catalog(st, args);
  }
  if (name == "RANK") {
    return op_rank(st, args);
  }
  if (name == "STATS") {
    return op_stats(st, args);
  }
  return "ERR SYNTAX";
}

int main() {
  Store st = new_store();
  History log;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::string name;
    std::vector<std::string> args;
    if (!parse_command(line, name, args)) {
      continue;
    }
    if (name == "QUIT") {
      break;
    }
    std::string result = dispatch_command(st, log, name, args);
    if (!result.empty()) {
      std::cout << result << "\n";
    }
  }
  return 0;
}
