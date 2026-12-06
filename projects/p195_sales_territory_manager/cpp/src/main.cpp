#include "app.hpp"

#include <cctype>
#include <iostream>

static std::vector<std::string> err_line(const std::string &code) {
    return std::vector<std::string>(1, "ERR " + code);
}

static std::vector<std::string> do_undo(Store &st, History &h, const std::string &rest) {
    std::vector<std::string> tokens = prs::tokenize(rest);
    if (tokens.size() > 1) {
        return err_line("ARGS");
    }
    long long count = 1;
    if (tokens.size() == 1) {
        if (!prs::parse_non_negative(tokens[0], count)) {
            return err_line("ARGS");
        }
        if (count < 1) {
            return err_line("DOMAIN");
        }
    }
    long long replayed = 0;
    if (!hist::undo(h, st, count, replayed)) {
        return err_line("NOHIST");
    }
    return std::vector<std::string>(1, "OK UNDO " + std::to_string(replayed));
}

static std::string upper_copy(const std::string &text) {
    std::string out;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        out.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(text[i]))));
    }
    return out;
}

static bool dispatch(Store &st, History &h, const std::string &cmd, const std::string &rest, std::vector<std::string> &out) {
    if (cmd == "ADD_REP") {
        out = mut::add_rep(st, h, rest);
    } else if (cmd == "ADD_TERR") {
        out = mut::add_terr(st, h, rest);
    } else if (cmd == "ASSIGN") {
        out = mut::assign(st, h, rest);
    } else if (cmd == "RECORD") {
        out = mut::record(st, h, rest);
    } else if (cmd == "UNASSIGN") {
        out = mut::unassign(st, h, rest);
    } else if (cmd == "SET_ACTIVE") {
        out = mut::set_active(st, h, rest);
    } else if (cmd == "DEL_REP") {
        out = mut::del_rep(st, h, rest);
    } else if (cmd == "QUERY") {
        out = qry::query_cmd(st, rest);
    } else if (cmd == "RANK") {
        out = rank::rank_cmd(st, rest);
    } else if (cmd == "STATS") {
        out = ana::stats_cmd(st, rest);
    } else if (cmd == "UNDO") {
        out = do_undo(st, h, rest);
    } else if (cmd == "QUIT") {
        return false;
    } else {
        out = err_line("SYNTAX");
    }
    return true;
}

int main(void) {
    std::ios::sync_with_stdio(false);
    Store st;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string cmd;
        std::string rest;
        prs::head_and_rest(line, cmd, rest);
        if (cmd.empty()) {
            continue;
        }
        std::vector<std::string> out;
        bool keep_going = dispatch(st, hist, upper_copy(cmd), rest, out);
        for (std::size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << '\n';
        }
        if (!keep_going) {
            break;
        }
    }
    return 0;
}
