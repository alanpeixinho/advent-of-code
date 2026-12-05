#include <climits>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>

using namespace std;

bool read_input(char* line, size_t n) {
    cin.getline(line, n);
    size_t sz = strlen(line);
    if (line[sz - 1] == '\n') {
        line[sz - 1] = '\0';
    }
    return !feof(stdin);
}

bool matches(const char* line, const char* instructions) {
    size_t pc = 0;
    const size_t n_instructions = strlen(instructions);
    for (size_t i = 0; line[i]; ++i) {
        if (instructions[pc] != line[i] && line[i] != '?')
            return false;
        pc = (pc + 1) % n_instructions;
    }
    return true;
}

int code2num(char c) {
    switch (c) {
        case 'r':
            return 0;
        case 'g':
            return 1;
        case 'b':
            return 2;
        case 'y':
            return 3;
        case 'o':
            return 4;
        case 'v':
            return 5;
    }
    return -1;
}

char num2code(int n) {
    constexpr char mapper[] = "rgbyov";
    return mapper[n];
}

void next_instruction(char* instructions) {
    int idx = 0;
    int carry = 0;
    do {
        int num = code2num(instructions[idx]) + 1;
        if (num >= 6) {
            num = 0;
            carry = 1;
        } else {
            carry = 0;
        }
        instructions[idx++] = num2code(num);
    } while (carry > 0);
}

bool can_split(const char* line, size_t offset) {
    char fixed_symbols[offset];
    memset(fixed_symbols, '?', offset);
    const size_t sz = strlen(line);
    for (size_t i = 0; i < sz; i += offset) {
        for (size_t j = 0; j < offset && (i + j) < sz; ++j) {
            if (line[i + j] != '?') {
                if (fixed_symbols[j] != '?' && fixed_symbols[j] != line[i + j])
                    return false; // a different symbol has already appeared at this position
                else
                    fixed_symbols[j] = line[i + j];
            }
        }
    }
    return true;
}

int main() {
    char line[1024];
    char instructions[1024];

    stringstream full_line_stream;

    {
        // part 1
        int count = 0;
        while (read_input(line, sizeof(line))) {
            full_line_stream << line;
            memset(instructions, 0, sizeof(instructions));
            instructions[0] = 'r';
            for (int i = 0; i < INT_MAX; ++i) {
                if (matches(line, instructions)) {
                    count += strlen(instructions);
                    break;
                }
                next_instruction(instructions);
            }
        }

        printf("# of instructions: %d\n", count);
    }

    {
        // part 2
        // this is actually a smarter way to do it,
        // and might work on part 1 as well
        string full_line = full_line_stream.str();

        int count = 0;
        for (int i = 1; i <= full_line.size(); ++i) {
            if (can_split(full_line.c_str(), i)) {
                count = i;
                break;
            }
        }

        printf("# of instructions: %d\n", count);
    }
    return 0;
}
