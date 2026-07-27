#include "json.hpp"

void Parser::handle_object() {
    char ch = peek();

    if (ch == '}') {
        advance();
        clear_whitespace();
        return;
    }

    while (true) {
        ch = peek();
        if (ch != '"')
            std::exit(2);
        advance();
        handle_string();

        ch = peek();
        if (ch != ':')
            std::exit(3);

        advance();
        clear_whitespace();
        handle_value();

        ch = peek();
        if (ch == ',') {
            advance();
            clear_whitespace();
            continue;
        } else if (ch == '}') {
            advance();
            clear_whitespace();
            break;
        } else {
            std::exit(4);
        }
    }
}

void Parser::handle_array() {
    char ch = peek();

    if (ch == ']') {
        advance();
        clear_whitespace();
        return;
    }

    while (true) {
        handle_value();
        ch = peek();
        if (ch == ',') {
            advance();
            clear_whitespace();
            continue;
        } else if (ch == ']') {
            advance();
            clear_whitespace();
            break;
        } else {
            std::exit(5);
        }
    }
}

void Parser::handle_exponents() {
    char ch = peek();

    if (ch == '-' || ch == '+') {
        advance();
        ch = peek();
    }

    if (!std::isdigit(ch)) {
        std::exit(13);
    }

    while (std::isdigit(peek()) && advance()) {
        ;
    }

    ch = peek();
    if (std::isspace(ch)) {
        clear_whitespace();
    } else if (ch == ',') {
        return;
    } else {
        std::exit(14);
    }
}

void Parser::handle_floats() {
    char ch = peek();

    if (!std::isdigit(ch)) {
        std::exit(12);
    }

    while (std::isdigit(peek()) && advance()) {
        ;
    }

    ch = peek();
    if (ch == 'e' || ch == 'E') {
        advance();
        handle_exponents();
    } else if (std::isspace(ch)) {
        clear_whitespace();
    } else if (ch == ',') {
        return;
    } else {
        std::exit(456);
    }
}

void Parser::handle_number() {
    char ch = peek();

    if (ch == '-') {
        advance();
        ch = peek();
    }

    if (!std::isdigit(ch)) {
        std::exit(123);
    }

    while (std::isdigit(peek()) && advance()) {
        ;
    }

    ch = peek();
    if (ch == '.') {
        advance();
        handle_floats();
    } else if (ch == 'e' || ch == 'E') {
        advance();
        handle_exponents();
    } else if (std::isspace(ch)) {
        clear_whitespace();
    } else if (ch == ',') {
        return;
    } else {
        std::exit(234);
    }
}

void Parser::handle_boolean() {

    if (strncmp(&str[ptr], "true", 4) == 0) {
        advance(4);
    } else if (strncmp(&str[ptr], "false", 5) == 0) {
        advance(5);
    } else {
        std::exit(345);
    }

    clear_whitespace();
}

void Parser::handle_null() {

    if (strncmp(&str[ptr], "null", 4) == 0) {
        advance(4);
    } else {
        std::exit(69);
    }

    clear_whitespace();
}

void Parser::handle_value() {
    char ch = peek();

    if (ch == '"') {
        advance();
        handle_string();
    } else if (std::isdigit(ch) || ch == '-') {
        handle_number();
    } else if (ch == '{') {
        advance();
        clear_whitespace();
        handle_object();
    } else if (ch == '[') {
        advance();
        clear_whitespace();
        handle_array();
    } else if (ch == 't' || ch == 'f') {
        handle_boolean();
    } else if (ch == 'n') {
        handle_null();
    } else {
        std::exit(9);
    }
}

void Parser::handle_special() {
    static const char *allowed = "\"\\/bfnrtU";
    char ch = peek();
    int i = 0;

    while (allowed[i]) {
        if (ch == allowed[i]) {
            break;
        }
        ++i;
    }

    if (allowed[i] == 'U') {
        // handle unicode
        ;
    }

    if (allowed[i] == '\0')
        std::exit(8);

    advance();
}

void Parser::handle_string() {
    char ch;

    while (true) {
        ch = peek();
        if (ch == '\\') {
            advance();
            handle_special();
        } else if (ch == '"') {
            advance();
            clear_whitespace();
            break;
        } else if (ch) {
            advance();
        } else {
            std::exit(5);
        }
    }
}

void Parser::parse() {
    clear_whitespace();
    char ch = peek();

    switch (ch) {
        case '{': {
            advance();
            clear_whitespace();
            handle_object();
        } break;
        case '[': {
            advance();
            clear_whitespace();
            handle_array();
        } break;
        default:
            std::exit(1);
    }

    // there should only be whitespace and '\0' at the end of file
    ch = peek();
    if (!std::isspace(ch) && (ch != '}' || ch != ']')) {
        std::exit(42);
    }
}
