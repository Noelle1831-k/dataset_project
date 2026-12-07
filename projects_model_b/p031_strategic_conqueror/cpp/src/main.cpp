#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
string upper_word(const string &line) {
  istringstream stream(line);
  string word;
  stream >> word;
  for (char &ch : word) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
  return word;
}

void emit(const vector<string> &lines) {
  for (const string &line : lines) cout << line << '\n';
}
}  // namespace

int main() {
  ios::sync_with_stdio(false);
  Registry registry;
  Journal journal;
  OperationEngine engine(registry, journal);
  string line;
  while (getline(cin, line)) {
    size_t begin = line.find_first_not_of(" \t\r\n");
    if (begin == string::npos) continue;
    size_t end = line.find_last_not_of(" \t\r\n");
    string clean = line.substr(begin, end - begin + 1);
    string head = upper_word(clean);
    if (head == "EXIT" || head == "QUIT") break;
    string command;
    FieldMap fields;
    vector<string> out;
    Status status;
    try {
      status = decode_line(clean, command, fields);
      if (status != Status::Ok) {
        cout << status_code(status) << '\n';
        continue;
      }
      if (command == "INIT") {
        status = engine.init(fields, out);
      } else if (command == "MARCH") {
        status = engine.march(fields, out);
      } else if (command == "RECRUIT") {
        status = engine.recruit(fields, out);
      } else if (command == "ROLLBACK") {
        status = engine.rollback(fields, out);
      } else if (command == "FILTER") {
        vector<Territory> rows;
        status = filter_regions(registry, fields, rows);
        if (status == Status::Ok) out = filter_lines(rows);
      } else if (command == "REPORT") {
        status = engine.ready() ? Status::Ok : Status::NoInit;
        if (status == Status::Ok) out = report_lines(registry, engine.empire());
      } else {
        status = Status::Cmd;
      }
    } catch (...) {
      status = Status::Internal;
    }
    if (status == Status::Ok) {
      emit(out);
    } else {
      cout << status_code(status) << '\n';
    }
  }
  return 0;
}
