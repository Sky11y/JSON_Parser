#ifndef JSON_HPP
#define JSON_HPP

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>
enum class State {
    DEFAULT,
    ARRAY,
    OBJECT,
    STRING,
    VALUE,
    WHITESPACE,
};

class Parser {
  public:
    Parser(std::string &s) : str(s) { parse(); };
    ~Parser() {};
    State state{State::DEFAULT};

    void parse();
    void handle_object();
    void handle_array();
    void handle_string();
    void handle_value();
    void handle_special();
    void handle_number();
    void handle_boolean();
    void handle_null();
    void handle_floats();
    void handle_exponents();

    // peek the next character
    char peek_next() { return str[ptr + 1]; };
    char peek() { return str[ptr]; };
    // advances the pointer. Returns false, if already at the end.
    bool advance(int n = 1) {
        while (n--) {
            if (ptr + 1 == str.size())
                return false;
            ++ptr;
        }
        return true;
    }

    char consume() {
        char ret = str[ptr];
        if (ret) {
            ++ptr;
        }
        return ret;
    }

    void clear_whitespace() {
        while (std::isspace(peek()) && advance()) {
            ;
        }
    }

  private:
    Parser() = delete;
    Parser(const Parser &s) = delete;
    Parser &operator=(const Parser &s) = delete;
    std::string_view str;
    size_t ptr = 0;
};

#endif
