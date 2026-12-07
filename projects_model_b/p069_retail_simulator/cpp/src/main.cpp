#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::handle_command(
    OperationEngine& engine_ctx, const string& command,
    const unordered_map<string, string>& fields) {
    vector<string> lines;
    if (command == "INIT") {
        require_keys(fields, {"capital", "reputation"});
        const i64 capital = decode_nonnegative(fields.at("capital"));
        const i64 reputation = decode_nonnegative(fields.at("reputation"));
        const StoreState& state = engine_ctx.initialize(capital, reputation);
        lines.push_back("OK INIT capital=" + to_string(state.capital) +
                        " reputation=" + to_string(state.reputation) +
                        " tick=" + to_string(state.tick) + " products=0");
        return lines;
    }
    if (command == "OPEN") {
        require_keys(fields, {"sku", "price", "cost", "stock"});
        const string sku = decode_sku(fields.at("sku"));
        const i64 price = decode_nonnegative(fields.at("price"));
        const i64 cost = decode_nonnegative(fields.at("cost"));
        const i64 stock = decode_nonnegative(fields.at("stock"));
        const Product& item = engine_ctx.open_product(sku, price, cost, stock);
        const StoreState& state = engine_ctx.state();
        lines.push_back("OK OPEN sku=" + item.sku +
                        " price=" + to_string(item.price) +
                        " cost=" + to_string(item.cost) +
                        " stock=" + to_string(item.stock) +
                        " capital=" + to_string(state.capital) +
                        " equity=" + to_string(equity_value(state)));
        return lines;
    }
    if (command == "UPDATE") {
        allow_only(fields, {"sku", "price", "stock"});
        if (fields.count("sku") == 0) {
            throw Fault(Status::BadArg, "ERR SYNTAX");
        }
        const string sku = decode_sku(fields.at("sku"));
        const bool set_price = fields.count("price") != 0;
        const bool set_stock = fields.count("stock") != 0;
        const i64 price = set_price ? decode_nonnegative(fields.at("price")) : 0;
        const i64 stock = set_stock ? decode_nonnegative(fields.at("stock")) : 0;
        const Product& item =
            engine_ctx.update_product(sku, price, set_price, stock, set_stock);
        const StoreState& state = engine_ctx.state();
        lines.push_back("OK UPDATE sku=" + item.sku +
                        " price=" + to_string(item.price) +
                        " stock=" + to_string(item.stock) +
                        " capital=" + to_string(state.capital) +
                        " equity=" + to_string(equity_value(state)));
        return lines;
    }
    if (command == "STEP") {
        require_keys(fields, {"ticks"});
        const i64 ticks = decode_nonnegative(fields.at("ticks"));
        const StepResult result = engine_ctx.step(ticks);
        const StoreState& state = engine_ctx.state();
        lines.push_back("OK STEP tick=" + to_string(state.tick) +
                        " sold=" + to_string(result.sold) +
                        " revenue=" + to_string(result.revenue) +
                        " margin=" + to_string(result.margin) +
                        " stockouts=" + to_string(result.stockouts) +
                        " reputation=" + to_string(state.reputation) +
                        " capital=" + to_string(state.capital));
        return lines;
    }
    if (command == "ROLLBACK") {
        allow_only(fields, {"steps"});
        const i64 steps =
            fields.count("steps") == 0 ? 1 : decode_nonnegative(fields.at("steps"));
        const StoreState& state = engine_ctx.rollback(steps);
        lines.push_back("OK ROLLBACK steps=" + to_string(steps) +
                        " tick=" + to_string(state.tick) +
                        " products=" + to_string(state.products.size()) +
                        " capital=" + to_string(state.capital));
        return lines;
    }
    if (command == "FILTER") {
        engine_ctx.ensure_active();
        const FilterCriteria criteria = parse_filter(fields);
        i64 matched = 0;
        const vector<const Product*> rows =
            filter_products(engine_ctx.state(), criteria, matched);
        return render_filter(matched, rows);
    }
    if (command == "REPORT") {
        engine_ctx.ensure_active();
        allow_only(fields, {"top"});
        const i64 top =
            fields.count("top") == 0 ? 3 : decode_nonnegative(fields.at("top"));
        if (top < 0 || top > 10) {
            throw Fault(Status::BadArg, "ERR ARG");
        }
        const Summary summary = engine_ctx.summarize();
        const Kpis kpis = calculate_kpis(engine_ctx.state());
        const vector<const Product*> ranked =
            top_products(engine_ctx.state(), top);
        return render_report(summary, kpis, ranked);
    }
    throw Fault(Status::BadArg, "ERR SYNTAX");
}

int main() {
    OperationEngine engine_ctx;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        try {
            const ParsedCommand parsed = parse_command_line(line);
            if (parsed.stop) {
                break;
            }
            if (parsed.command.empty()) {
                continue;
            }
            const vector<string> lines =
                handle_command(engine_ctx, parsed.command, parsed.fields);
            for (const string& output : lines) {
                cout << output << '\n';
            }
        } catch (const Fault& fault) {
            cout << fault.code << '\n';
        } catch (...) {
            cout << "ERR ARG" << '\n';
        }
    }
    return 0;
}
