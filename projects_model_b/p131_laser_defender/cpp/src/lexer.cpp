#include "../src/common.hpp"
using namespace std;
using namespace engine;

vector<string> engine::tokenize(const string &line) {
 vector<string> tokens; istringstream stream(line); string token;
 while (stream >> token) tokens.push_back(token);
 return tokens;
}

bool engine::decode_int(const string &text, int low, int high, const string &label, Decoded &out) {
 size_t start = text.empty() ? 0 : (text[0] == '-' ? 1 : 0);
 if (start == text.size()) { out.error = "ERR SYNTAX " + label + " expected integer"; return false; }
 for (size_t i = start; i < text.size(); ++i) if (!isdigit(static_cast<unsigned char>(text[i]))) {
  out.error = "ERR SYNTAX " + label + " expected integer"; return false;
 }
 int value = 0; try { value = stoi(text); } catch (...) { out.error = "ERR SYNTAX " + label + " expected integer"; return false; }
 if (value < low || value > high) { out.error = "ERR RANGE " + label + " outside " + to_string(low) + ".." + to_string(high); return false; }
 out.ok = true; out.value = value; return true;
}

bool engine::valid_name(const string &text) {
 if (text.empty() || text.size() > 16) return false;
 for (char ch : text) if (!isalnum(static_cast<unsigned char>(ch)) && ch != '_') return false;
 return true;
}

bool engine::need(const vector<string> &tokens, size_t count, const string &usage, string &error) {
 if (tokens.size() == count) return false; error = "ERR SYNTAX " + usage; return true;
}

bool engine::upper_word(const string &text, const vector<string> &allowed, string &word, string &error) {
 word = text; for (char &ch : word) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
 if (find(allowed.begin(), allowed.end(), word) != allowed.end()) return true;
 error = "ERR SYNTAX expected"; for (size_t i = 0; i < allowed.size(); ++i) error += (i ? "|" : " ") + allowed[i];
 return false;
}
