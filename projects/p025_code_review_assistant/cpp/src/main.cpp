#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "core.hpp"

using namespace std;

int main(void) {
    ios::sync_with_stdio(false);
    Engine engine;
    string line;
    while (getline(cin, line)) {
        if (is_blank(line)) {
            continue;
        }
        size_t start = 0;
        while (start < line.size() && is_blank(line.substr(start, 1))) {
            start++;
        }
        size_t cut = start;
        while (cut < line.size()) {
            string one = line.substr(cut, 1);
            if (one == " " || one == "\t" || one == "\r") {
                break;
            }
            cut++;
        }
        string first = line.substr(start, cut - start);
        size_t rest_at = cut;
        while (rest_at < line.size()) {
            string one = line.substr(rest_at, 1);
            if (one != " " && one != "\t" && one != "\r") {
                break;
            }
            rest_at++;
        }
        if (first == "QUIT" && rest_at == line.size()) {
            break;
        }
        vector<string> result;
        try {
            result = dispatch(engine, line);
        } catch (EngineError &err) {
            result.push_back("ERR " + err.code);
        } catch (exception &) {
            result.push_back("ERR SYNTAX");
        }
        for (size_t i = 0; i < result.size(); i++) {
            cout << result[i] << "\n";
        }
    }
    cout.flush();
    return 0;
}
