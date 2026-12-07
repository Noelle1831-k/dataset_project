#include "app.hpp"

std::vector<std::string> dispatch_line(Store &store, History &history, const std::string &line) {
    ParsedCommand parsed = parse_command(line);
    if (!parsed.present) {
        return std::vector<std::string>();
    }
    const std::vector<std::string> &args = parsed.args;
    if (parsed.name == "ADD") {
        return std::vector<std::string>{add_product(store, history, args)};
    }
    if (parsed.name == "UPDATE") {
        return std::vector<std::string>{update_product(store, history, args)};
    }
    if (parsed.name == "DELETE") {
        return std::vector<std::string>{delete_product(store, history, args)};
    }
    if (parsed.name == "UNDO") {
        if (!args.empty()) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return std::vector<std::string>{perform_undo(store, history)};
    }
    if (parsed.name == "LIST") {
        if (args.size() > 1) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        std::string category = args.empty() ? "" : args[0];
        if (!category.empty() && !valid_category(category)) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return list_products(store, category);
    }
    if (parsed.name == "RANK") {
        if (args.size() != 1 && args.size() != 2) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        long long limit = 0;
        if (!parse_positive_int(args[0], limit)) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        std::string category = args.size() == 2 ? args[1] : "";
        if (!category.empty() && !valid_category(category)) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return rank_lines(store, category, limit);
    }
    if (parsed.name == "REPORT") {
        if (args.size() > 1) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        std::string category = args.empty() ? "" : args[0];
        if (!category.empty() && !valid_category(category)) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return report_lines(store, category);
    }
    return std::vector<std::string>{"ERR CMD"};
}

int run_cli(std::istream &input, std::ostream &output) {
    Store store;
    History history;
    std::string line;
    while (std::getline(input, line)) {
        ParsedCommand parsed = parse_command(line);
        if (!parsed.present) {
            continue;
        }
        if (parsed.name == "QUIT") {
            if (!parsed.args.empty()) {
                output << "ERR ARGS\n";
                continue;
            }
            break;
        }
        std::vector<std::string> lines = dispatch_line(store, history, line);
        for (const std::string &result : lines) {
            output << result << '\n';
        }
    }
    return 0;
}

int main() {
    return run_cli(std::cin, std::cout);
}
