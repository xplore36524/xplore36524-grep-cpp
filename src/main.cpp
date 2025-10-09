#include <iostream>
#include <string>

bool contains_char_within(const std::string& input_line, char min, char max) {
    for (const char& c : input_line) {
        if (c >= min && c <= max) {
            return true;
        }
    }
    return false;
}

bool contains_char(const std::string& input_line, char finding) {
    for (const char& c : input_line) {
        if (c == finding) {
            return true;
        }
    }
    return false;
}

int count_char(const std::string& input_line, char counting) {
    int count = 0;
    for (const char& c : input_line) {
        if (c == counting) count++;
    }
    return count;
}

int find_next_char(const std::string& string, int startIndex, char finding) {
    for (int i = startIndex; i < string.length(); i++) {
        if (string[i] == finding) return i;
    }
    return -1;
}

bool is_digit(char c) {
    return (c >= '0' && c <= '9');
}

bool is_alphanum(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

bool match_pattern(const std::string& input_line, const std::string& pattern) {

    int pattern_index = 0;
    int max_pattern_index = 0;

    int curr_start = 0;

    for (int input_index = 0; input_index < input_line.length(); input_index++) {
        char ic = input_line[input_index];
        if (pattern[pattern_index] == '\\') {
            if (pattern[pattern_index + 1] == 'd') {
                if (is_digit(ic)) {
                    pattern_index += 2;
                } else {
                    pattern_index = 0;
                    curr_start++;
                    input_index = curr_start;
                }
            } else if (pattern[pattern_index + 1] == 'w') {
                if (is_alphanum(ic)) {
                    pattern_index += 2;
                } else {
                    pattern_index = 0;
                    curr_start++;
                    input_index = curr_start;
                }
            }
        } else if (pattern[pattern_index] == '[') {
            int end_index = find_next_char(pattern, pattern_index, ']');
            if (end_index == -1) {
                throw std::runtime_error("Pattern group doesn't end");
            }
            int start_index = pattern_index + 1;
            bool negative = false;
            if (pattern[pattern_index + 1] == '^') {
                start_index++;
                negative = true;
            }

            bool found = false;
            for (int i = start_index; i < end_index; i++) {
                if (ic == pattern[i]) {
                    found = true;
                }
            }

            if (found != negative) {
                pattern_index = end_index + 1;
            } else {
                pattern_index = 0;
                curr_start++;
                input_index = curr_start;
            }
        } else {
            if (ic == pattern[pattern_index]) {
                pattern_index++;
            } else {
                pattern_index = 0;
                curr_start++;
                input_index = curr_start;
            }
        }

        if (pattern_index > max_pattern_index) {
            max_pattern_index = pattern_index;
        }
    }

    return max_pattern_index == pattern.length();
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
