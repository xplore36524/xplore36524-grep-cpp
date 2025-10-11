#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

std::string pop_head(const std::string& text, int amount = 1) {
    return text.substr(amount, text.length() - amount);
}

bool match_here(const std::string& text, const std::string& pattern) {
    if (pattern.empty()) return true;
    if(pattern.at(0) == '$') {
        return text.empty();
    }
    if (text.empty()) return false;
    if(pattern.at(0) == '.') {
        return match_here(pop_head(text), pop_head(pattern));
    }
    else if(pattern.size() > 1 && pattern.at(1) == '?') {
        return match_here(text, pop_head(pattern, 2)) || match_here(pop_head(text), pop_head(pattern, 2));
    }
    else if (pattern.at(0) == '\\') {
        if (pattern.size() < 2)
            throw std::runtime_error("Dangling escape character");

        if (pattern.at(1) == 'd') {
            return std::isdigit(text.at(0)) && match_here(pop_head(text), pop_head(pattern, 2));
        } else if (pattern.at(1) == 'w') {
            return (std::isalnum(text.at(0)) || text.at(0) == '_') && match_here(pop_head(text), pop_head(pattern, 2));
        } else {
            throw std::runtime_error("Unhandled escape sequence");
        }
    }
    else if (pattern.at(0) == '[') {
        int i = 1;
        std::vector<char> match_chars;
        while (i < pattern.size() && pattern.at(i) != ']') {
            match_chars.push_back(pattern.at(i));
            i++;
        }
        if (i >= pattern.size())
            throw std::runtime_error("Unterminated character class");

        bool neg = (pattern.size() > 1 && pattern.at(1) == '^');
        if (neg) match_chars.erase(match_chars.begin());

        bool found = std::find(match_chars.begin(), match_chars.end(), text.at(0)) != match_chars.end();
        if (found != neg)
            return match_here(pop_head(text), pop_head(pattern, i + 1));
        return false;
    }
    else if (pattern.at(0) == '+') {
        return match_here(text, pop_head(pattern)) || match_here(pop_head(text), pattern);
    }

    if (!text.empty() && text.at(0) == pattern.at(0))
        return match_here(pop_head(text), pop_head(pattern));
    return false;
}


bool match_pattern(std::string& input_line, const std::string& pattern) {
    if (pattern.at(0) == '^') return match_here(input_line, pop_head(pattern));
    while (!input_line.empty()) {
        if (match_here(input_line, pattern)) return true;
        input_line = pop_head(input_line);
    }
    return false;

}

int main(int argc, char* argv[]) {
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    // You can use print statements as follows for debugging, they'll be visible when running tests.
    std::cerr << "Logs from your program will appear here" << std::endl;

    if (argc != 3) {
        std::cerr << "Expected two arguments" << std::endl;
        return 1;
    }

    std::string flag = argv[1];
    std::string pattern = argv[2];

    if (flag != "-E") {
        std::cerr << "Expected first argument to be '-E'" << std::endl;
        return 1;
    }

    std::string input_line;
    std::getline(std::cin, input_line);
    
    try {
        if (match_pattern(input_line, pattern)) {
            // std::cout << "0" << std::endl;
            return 0;
        } else {
            // std::cout << "1" << std::endl;
            return 1;
        }
    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
