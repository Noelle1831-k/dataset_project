#include "common.hpp"

namespace engine {
namespace cmd {
std::string dispatch(const std::string& command, const ArgMap& pairs, Engine& engine) {
  if (command == "DEFINE") return engine.define(pairs);
  if (command == "UPDATE") return engine.update(pairs);
  if (command == "REMOVE") return engine.remove(pairs);
  if (command == "ROLLBACK") return engine.rollback(pairs);
  if (command == "FILTER") return srch::render_filter(engine.registry.shapes(), pairs);
  if (command == "REPORT") return met::render_report(engine.registry.shapes());
  throw ProtocolError("UNKNOWN_CMD");
}

int run_stream(std::istream& stream) {
  Engine engine;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.find_first_not_of(" \t\r\n") == std::string::npos) continue;
    try {
      lex::Tokens tokens = lex::split_line(line);
      if (tokens.command == "EXIT" || tokens.command == "QUIT") break;
      ArgMap pairs = lex::decode_pairs(tokens.parts);
      std::cout << dispatch(tokens.command, pairs, engine) << '\n';
    } catch (const ProtocolError& error) {
      std::cout << "ERR " << error.code << '\n';
    } catch (const std::exception&) {
      std::cout << "ERR BAD_ARG\n";
    }
  }
  return 0;
}
}  // namespace cmd
}  // namespace engine

int main() { return engine::cmd::run_stream(std::cin); }
