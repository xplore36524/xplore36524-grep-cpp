#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>

namespace fs = std::filesystem;

std::string pop_head(const std::string& text, int amount = 1) {
    return text.substr(amount, text.length() - amount);
}

bool match_here(const std::string& text, const std::string& pattern) {
    if (pattern.empty()) return true;
    if(pattern.at(0) == '$') {
        return text.empty();
    }
    if (text.empty()){
        if(pattern.size() > 1 && (pattern.at(1) == '*' || pattern.at(1) == '?' || pattern.at(1) == '+')) {
            return match_here(text, pop_head(pattern, 2));
        }
        return false;
    }
    else if(pattern.size() > 1 && pattern.at(1) == '?') {
        std::cout<<"? case";
        if(pattern.at(0) == text.at(0) || pattern.at(0) == '.') {
            return match_here(text, pop_head(pattern, 2)) || match_here(pop_head(text), pop_head(pattern, 2));
        } else {
            std::cout<<"? case2";
            std::string after_question = pop_head(pattern, 2);
            if(after_question.empty() || after_question.at(0) == '$' )
                return false;
            std::cout<<"? case3";
            return match_here(text, pop_head(pattern, 2));
        }
    }
    else if (pattern.at(0) == '\\') {
        if (pattern.size() < 2)
            throw std::runtime_error("Dangling escape character");

        if (pattern.at(1) == 'd') {
            bool match1 = !text.empty() && std::isdigit(text.at(0));
            std::string after_escape = pop_head(pattern, 2);

            if(!after_escape.empty() && after_escape.at(0) == '+') {
                std::cout << "here3";
                if(!match1) return false;
                // std::cout << match_here(pop_head(text), pop_head(pattern, 3));
                return match_here(pop_head(text), pattern) || match_here(pop_head(text), pop_head(pattern, 3));
            } else if(!after_escape.empty() && after_escape.at(0) == '?') {
                return match_here(text, pop_head(pattern, 3)) || (match1 && match_here(pop_head(text), pop_head(pattern, 3)));
            } else {
                return match1 && match_here(pop_head(text), after_escape);
            }
        } else if (pattern.at(1) == 'w') {
            return (std::isalnum(text.at(0)) || text.at(0) == '_') && match_here(pop_head(text), pop_head(pattern, 2));
        } else {
            throw std::runtime_error("Unhandled escape sequence");
        }
    }
    else if(pattern.at(0) == '('){
        std::cout<<"group case";
        std::vector<std::string> group_patterns;
        int i = 1;
        std::string current_pattern;
        while(i < pattern.size() && pattern.at(i) != ')'){
            if(pattern.at(i) == '|'){
                group_patterns.push_back(current_pattern);
                current_pattern = "";
            } else {
                current_pattern += pattern.at(i);
            }
            i++;
        }
        if(i >= pattern.size())
            throw std::runtime_error("Unterminated group");
        group_patterns.push_back(current_pattern);

        for(std::string group_pattern : group_patterns){
            if(match_here(text, group_pattern + pop_head(pattern, i + 1)))
                return true;
        }
        return false;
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
        std::cout << "here";
        return false;
    }
    // else if (pattern.size() > 2 && pattern.at(0) == '.' && pattern.at(1) == '+' && pattern.at(2) == '?') {
    //     if (text.empty()) return false;

    //     // Lazy approach: consume minimally, then expand if needed
    //     for (int i = 1; i <= text.size(); ++i) {
    //         if (match_here(text.substr(i), pop_head(pattern, 3))) {
    //             return true;
    //         }
    //     }
    //     return false;
    // }
    else if (pattern.size() > 1 && pattern.at(1) == '+') {
        char c = pattern.at(0);

        // Special case: .+ should match any sequence of 1+ chars
        if (c == '.') {
            // std::cout << ". case";
            if (text.empty()) return false;
            // Greedy: try all possible lengths
            for (int i = text.size(); i > 0; --i) {
                if (match_here(text.substr(i), pop_head(pattern, 2))) {
                    // std::cout << "ok";
                    return true;
                }
            }
            return false;
        }

        // For literal a+
        if (text.empty() || text.at(0) != c) return false;

        int i = 1;
        while (i < text.size() && text.at(i) == c) {
            i++;
        }

        // Try to match after consuming all occurrences (backtrack)
        do {
            if (match_here(text.substr(i), pop_head(pattern, 2))) {
                return true;
            }
        } while (--i >= 1);

        return false;
    }
    else if (pattern.at(0) == '.') {
        return match_here(pop_head(text), pop_head(pattern));
    }
    else if (!text.empty() && text.at(0) == pattern.at(0))
        return match_here(pop_head(text), pop_head(pattern));
    return false;
}


bool match_pattern(std::string input_line, const std::string& pattern) {
    if (pattern.at(0) == '^') return match_here(input_line, pop_head(pattern));
    while (!input_line.empty()) {
        if (match_here(input_line, pattern)) return true;
        input_line = pop_head(input_line);
    }
    return false;

}

int helper_function_for_recursive(const std::string& pattern, const std::string& directory) {
    int total_matches = 0;
    try {
        for (const auto& entry : fs::recursive_directory_iterator(directory)) {
            if (entry.is_regular_file()) {
                std::ifstream file(entry.path());
                if (!file.is_open()) {
                    std::cerr << "Could not open file: " << entry.path() << std::endl;
                    continue;   
                }
                std::string input_line;
                while (std::getline(file, input_line)) {
                    try {
                        if (match_pattern(input_line, pattern)) {
                            std::cout << entry.path().string() << ":" << input_line << std::endl;
                            total_matches++;
                        }
                    } catch (const std::runtime_error& e) {
                        std::cerr << e.what() << std::endl;
                        return 0;
                    }
                }
                file.close();
            }
            else {
                total_matches += helper_function_for_recursive(pattern, entry.path().string());
            }
        }
    } catch (const fs::filesystem_error& e) {
        std::cerr << "Filesystem error: " << e.what() << std::endl;
        return 0;
    }
    return total_matches;
}

int main(int argc, char* argv[]) {
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    // You can use print statements as follows for debugging, they'll be visible when running tests.
    std::cerr << "Logs from your program will appear here" << std::endl;

    if (argc < 3) {
        std::cerr << "Expected at least 2 arguments" << std::endl;
        return 1;
    }
    std::string flag = argv[1];
    // std::cout << "flag: " << flag << std::endl;
    // -r case recursively search all files in a directory
    if (flag == "-r") {
        std::string pattern = argv[3];
        std::string directory = argv[4];

        int ans = helper_function_for_recursive(pattern, directory);
        return ans > 0 ? 0 : 1;
    }
    std::string pattern = argv[2];
    // std::string filename;
    // if (argc == 4) {
    //     filename = argv[3];
    //     std::cout<<filename;
    //     // std::cerr << "Ignoring filename '" << filename << "' since reading from stdin" << std::endl;
    // }

    if (flag != "-E") {
        std::cerr << "Expected first argument to be '-E'" << std::endl;
        return 1;
    }

    std::string input_line;
    if(argc == 4) {
        std::string filename = argv[3];
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Could not open file: " << filename << std::endl;
            return 1;   
        }
        int matches = 0;
        while (std::getline(file, input_line)) {
            try {
                if (match_pattern(input_line, pattern)) {
                    std::cout << input_line << std::endl;
                    matches++;
                }
            } catch (const std::runtime_error& e) {
                std::cerr << e.what() << std::endl;
                return 1;
            }
        }
        file.close();
        return matches > 0 ? 0 : 1;
    }
    // multiple files case
    else if(argc >4) {
        for(int file_index = 3; file_index < argc; file_index++) {
            std::string filename = argv[file_index];
            std::ifstream file(filename);
            if (!file.is_open()) {
                std::cerr << "Could not open file: " << filename << std::endl;
                return 1;   
            }
            int matches = 0;
            while (std::getline(file, input_line)) {
                try {
                    if (match_pattern(input_line, pattern)) {
                        std::cout << filename << ":" << input_line << std::endl;
                        matches++;
                    }
                } catch (const std::runtime_error& e) {
                    std::cerr << e.what() << std::endl;
                    return 1;
                }
            }
            file.close();
            if(matches > 0) return 0;
        }
        return 1;
    }
    else{
        std::cout<<"here";
        std::getline(std::cin, input_line);
        try {
            if (match_pattern(input_line, pattern)) {
                std::cout << input_line << std::endl;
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
}

