#include "common.hpp"
using namespace std;
using namespace engine;

int engine::runStream(istream& stream) {
  Engine engine;
  string raw;
  while (std::getline(stream, raw)) {
    vector<string> lines;
    bool stop = false;
    try {
      string command;
      map<string, string> options;
      if (!tokenize(raw, command, options)) {
        continue;
      }
      stop = engine.execute(command, options, lines);
      for (const string& line : lines) {
        std::cout << line << "\n";
      }
    } catch (const InputError& error) {
      std::cout << "ERR " << error.code << "\n";
    } catch (const DomainError&) {
      std::cout << "ERR DOMAIN\n";
    } catch (const std::exception&) {
      std::cout << "ERR INTERNAL\n";
    }
    if (stop) {
      break;
    }
  }
  return 0;
}

int main() {
  return engine::runStream(std::cin);
}
