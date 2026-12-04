#include <cassert>
#include <cstdio>
#include <iterator>

using namespace std;

int color_to_idx(char c) {
    switch (c) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
        default:
            printf("%c\n", c);
            assert(false);
    }
}

int step(int current, int next) {
    const int cur_step = (6 + next - current) % 6;
    return cur_step == 0 ? 6 : cur_step;
}

int run(const char* program) {
    int steps = 0;
    int current = 0;
    int pc = 0;
    while (true) {
        const char c = program[pc++];
        if (c == '\0' || c == '\n')
            break;
        const int next = color_to_idx(c);
        steps += step(current, next);
        current = next;
    }
    return steps;
}

int opt_run(const char* program) {
    int count[6] = {0};
    int pc = 0;
    int total = 0;
    while (true) {
        if (program[pc] == '\n' || program[pc] == '\0')
            break;
        count[color_to_idx(program[pc++])]++;
        total++;
    }

    int current = 0;
    int steps = 0;
    while (total > 0) {
        int max = 0;
        int next;
        for (int i = 0; i < 6; ++i) {
            const int step_i = step(current, i);
            if (count[i] > 0 && step_i > max) {
                max = step_i;
                next = i;
            }
        }
        steps += step(current, next);
        count[next]--;
        total--;
        current = next;
    }

    return steps;
}

int main() {
    char program[4096];
    fgets(program, sizeof(program), stdin);
    printf("%s\n", program);
    printf("steps = %d\n", run(program));
    printf("optimized steps = %d\n", opt_run(program));
    return 0;
}

