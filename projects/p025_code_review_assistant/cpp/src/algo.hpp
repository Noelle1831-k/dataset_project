#ifndef ALGO_HPP
#define ALGO_HPP

#include <string>
#include <vector>

const int LONG_LINE_LIMIT = 60;
const int MAX_TEXT_LEN = 4000;
const int DEEP_NEST_LIMIT = 4;
const int ID_CEILING = 1000000000;
const long long GROUP_LIMIT = 512;

struct Token {
    std::string tok;
    int line;
    int pos;
};

struct Violation {
    std::string rule;
    int line;
    std::string detail;
    int sev;
};

struct Report {
    std::vector<Violation> violations;
    int lines;
    int total;
    int millis;
    char grade;
};

std::vector<std::string> split_lines(const std::string &text);
std::vector<Token> tokenize(const std::string &text);
bool parse_group(const std::string &tok, long long &lo, long long &hi);
bool is_name_token(const std::string &tok);
char grade_for(int millis);
int avg_millis(long long total_millis, int count);
std::string fmt2(int millis);
std::string centre(const std::string &body);
bool violation_less(const Violation &a, const Violation &b);
Report run_rules(const std::string &text, const std::string &lang);

#endif
