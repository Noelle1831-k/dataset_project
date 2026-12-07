#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

static std::vector<std::string> err(const std::string &code) {
    std::vector<std::string> out;
    out.push_back("ERR " + code);
    return out;
}

static std::vector<std::string> handle_stats(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return err("SYNTAX");
    }
    std::string iid;
    if (!parse_ident(args[0], iid)) {
        return err("SYNTAX");
    }
    Image *img = st.find_image(iid);
    if (img == NULL) {
        return err("NO_IMG");
    }
    std::vector<std::string> out;
    out.push_back(format_stats(*img));
    return out;
}

static std::vector<std::string> handle_undo(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return err("SYNTAX");
    }
    std::string iid;
    if (!parse_ident(args[0], iid)) {
        return err("SYNTAX");
    }
    Image *img = st.find_image(iid);
    if (img == NULL) {
        return err("NO_IMG");
    }
    if (!undo_image(*img)) {
        return err("HIST_EMPTY");
    }
    std::vector<std::string> out;
    out.push_back("OK UNDO " + img->id + " rev=" + std::to_string(img->rev));
    return out;
}

static std::vector<std::string> handle_top(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return err("SYNTAX");
    }
    std::string iid;
    if (!parse_ident(args[0], iid)) {
        return err("SYNTAX");
    }
    Image *img = st.find_image(iid);
    if (img == NULL) {
        return err("NO_IMG");
    }
    int k = 0;
    if (!parse_int(args[1], 1, 100, k)) {
        return err("ARG");
    }
    if (k > img->n) {
        return err("RANGE");
    }
    return render_top(*img, k);
}

std::vector<std::string> dispatch(Store &st, const std::vector<std::string> &toks) {
    std::string cmd = toks[0];
    std::vector<std::string> args(toks.begin() + 1, toks.end());
    if (cmd == "DEF") {
        return cmd_def(st, args);
    }
    if (cmd == "LOAD") {
        return cmd_load(st, args);
    }
    if (cmd == "APPLY") {
        return cmd_apply(st, args);
    }
    if (cmd == "MIX") {
        return cmd_mix(st, args);
    }
    if (cmd == "UNDO") {
        return handle_undo(st, args);
    }
    if (cmd == "STATS") {
        return handle_stats(st, args);
    }
    if (cmd == "TOP") {
        return handle_top(st, args);
    }
    if (cmd == "LIST") {
        if (!args.empty()) {
            return err("SYNTAX");
        }
        return cmd_list(st);
    }
    return err("SYNTAX");
}

std::vector<std::string> run(const std::vector<std::string> &lines) {
    Store st;
    std::vector<std::string> out;
    for (size_t i = 0; i < lines.size(); i += 1) {
        std::vector<std::string> toks = tokenize(lines[i]);
        if (toks.empty()) {
            continue;
        }
        if (toks[0] == "QUIT") {
            out.push_back("BYE");
            break;
        }
        std::vector<std::string> rows = dispatch(st, toks);
        for (size_t j = 0; j < rows.size(); j += 1) {
            out.push_back(rows[j]);
        }
    }
    return out;
}

int main(void) {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    std::vector<std::string> out = run(lines);
    for (size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
