#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
namespace {
i64 magnitude(i64 value) { return value < 0 ? -value : value; }

class ExpressionParser {
public:
    ExpressionParser(const vector<Token> &tokens, Registry &registry)
        : tokens_(tokens), registry_(registry) {}

    i64 parse() {
        i64 value = parseAdd();
        if (peek().kind != TokenKind::Eof) throw EngineError("SYNTAX");
        return value;
    }

private:
    const Token &peek() const { return tokens_[position_]; }
    Token take() { return tokens_[position_++]; }
    bool accept(const string &text) {
        const Token &token = peek();
        if (token.text == text &&
            (token.kind == TokenKind::Op || token.kind == TokenKind::Lp ||
             token.kind == TokenKind::Rp)) {
            ++position_;
            return true;
        }
        return false;
    }
    i64 checked(i64 value) const {
        if (magnitude(value) > MAX_VALUE) throw EngineError("RANGE");
        return value;
    }
    i64 parseAdd() {
        i64 value = parseMul();
        while (peek().kind == TokenKind::Op &&
               (peek().text == "+" || peek().text == "-")) {
            string op = take().text;
            i64 right = parseMul();
            value = op == "+" ? checked(value + right) : checked(value - right);
        }
        return value;
    }
    i64 parseMul() {
        i64 value = parseUnary();
        while (peek().kind == TokenKind::Op &&
               (peek().text == "*" || peek().text == "/" || peek().text == "%")) {
            string op = take().text;
            i64 right = parseUnary();
            if (op == "*") {
                if (value != 0 && magnitude(right) != 0 &&
                    magnitude(value) > MAX_VALUE / magnitude(right)) {
                    throw EngineError("RANGE");
                }
                value = checked(value * right);
            } else if (op == "/") {
                if (right == 0) throw EngineError("MATH");
                value = checked(truncDiv(value, right));
            } else {
                if (right == 0) throw EngineError("MATH");
                value = checked(truncMod(value, right));
            }
        }
        return value;
    }
    i64 parseUnary() {
        if (peek().kind == TokenKind::Op &&
            (peek().text == "+" || peek().text == "-")) {
            string op = take().text;
            i64 value = parseUnary();
            return op == "+" ? value : checked(-value);
        }
        return parsePower();
    }
    i64 parsePower() {
        i64 base = parsePrimary();
        if (peek().kind == TokenKind::Op && peek().text == "^") {
            take();
            i64 exponent = parseUnary();
            return checked(powInt(base, exponent));
        }
        return base;
    }
    i64 parsePrimary() {
        Token token = peek();
        if (token.kind == TokenKind::Num) {
            take();
            try {
                return checked(parseIntStrict(token.text));
            } catch (const EngineError &) {
                throw EngineError("SYNTAX");
            }
        }
        if (token.kind == TokenKind::Ident) {
            take();
            if (peek().kind == TokenKind::Lp) return parseFunction(token.text);
            const Variable *variable = registry_.getVariable(token.text);
            if (variable == nullptr) throw EngineError("NOT_FOUND");
            return variable->value;
        }
        if (token.kind == TokenKind::Lp) {
            take();
            i64 value = parseAdd();
            if (!accept(")")) throw EngineError("SYNTAX");
            return value;
        }
        throw EngineError("SYNTAX");
    }
    string lower(string text) const {
        for (char &ch : text) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
        return text;
    }
    i64 parseFunction(const string &rawName) {
        string name = lower(rawName);
        take();
        vector<i64> args;
        if (peek().kind != TokenKind::Rp) {
            args.push_back(parseAdd());
            while (peek().kind == TokenKind::Comma) {
                take();
                args.push_back(parseAdd());
            }
        }
        if (!accept(")")) throw EngineError("SYNTAX");
        return applyFunction(name, args);
    }
    i64 applyFunction(const string &name, const vector<i64> &args) {
        size_t count = args.size();
        if (name == "abs" || name == "sqrt" || name == "sin" || name == "cos" ||
            name == "log" || name == "exp") {
            if (count != 1) throw EngineError("ARG");
            i64 arg = args[0];
            if (name == "abs") return checked(magnitude(arg));
            if (name == "sqrt") return isqrt(arg);
            if (name == "sin") return sinDeg(arg);
            if (name == "cos") return cosDeg(arg);
            if (name == "log") return log10Floor(arg);
            if (arg < 0 || arg > 30) throw EngineError("RANGE");
            return exp2(arg);
        }
        if (name == "min" || name == "max" || name == "pow") {
            if (count != 2) throw EngineError("ARG");
            if (name == "min") return min(args[0], args[1]);
            if (name == "max") return max(args[0], args[1]);
            return checked(powInt(args[0], args[1]));
        }
        throw EngineError("NOT_FOUND");
    }

    const vector<Token> &tokens_;
    Registry &registry_;
    size_t position_ = 0;
};
}  // namespace

EvalResult evaluate(Registry &registry, const string &expression) {
    vector<Token> tokens = tokenize(expression);
    if (tokens.size() <= 1) throw EngineError("SYNTAX");
    i64 value = ExpressionParser(tokens, registry).parse();
    return EvalResult{normalized(tokens), value};
}
}  // namespace engine
