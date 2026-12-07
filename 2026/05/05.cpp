#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <numeric>
#include <unordered_set>
#include <vector>

using namespace std;

enum Operation {
    append,
    multiply,
    divide,
    findreplace,
    octal,
    backspace
};

struct Button {
    Operation op;
    union {
        int val;
        struct {
            short val1, val2;
        };
    };
};

void print_button(Button btn) {
    switch(btn.op) {
        case append:
            printf("[%d]", btn.val);
            break;
        case multiply:
            printf("[*%d]", btn.val);
            break;
        case divide:
            printf("[/%d]", btn.val);
            break;
        case findreplace:
            printf("[%d->%d]", btn.val1, btn.val2);
            break;
        case octal:
            printf("[oct]");
            break;
        case backspace:
            printf("[bkspc]");
            break;
    }
}

Button read_button() {
    char str[1024];
    scanf("%s", str);
    Button btn;
    switch (str[1]) {
        case '*':
            btn.op = multiply;
            sscanf(&str[2], "%d", &btn.val);
            break;
        case '/':
            btn.op = divide;
            sscanf(&str[2], "%d", &btn.val);
            break;
        case 'o':
            btn.op = octal;
            break;
        case 'b':
            btn.op = backspace;
            break;
        default:
            if (str[2] == '-') {
                btn.op = findreplace;
                sscanf(&str[1], "%hd->%hd", &btn.val1, &btn.val2);
            } else {
                btn.op = append;
                sscanf(&str[1], "%d", &btn.val);
            }
    }
    return btn;
}

vector<Button> read_input() {
    vector<Button> buttons;
    while (true) {
        Button btn = read_button();
        if (feof(stdin))
            break;
        buttons.emplace_back(btn);
    }
    return buttons;
}

int dec2oct(int dec) {
    int oct = 0;
    int level = 1;

    while (dec > 0) {
        oct = (dec % 8) * level + oct;
        dec /= 8;
        level *= 10;
    }
    return oct;
}

int findrep(int val, int old_digit, int new_digit) {
    int new_val = 0;
    int level = 1;
    do {
        int digit = val % 10;
        digit = digit == old_digit ? new_digit : digit;
        new_val = digit * level + new_val;
        level *= 10;
        val /= 10;
    } while (val > 0);
    return new_val;
}

int apply(Button btn, int val) {
    switch (btn.op) {
        case append:
            return val * 10 + btn.val;
        case multiply:
            return val * btn.val;
        case divide:
            return val / btn.val;
        case findreplace:
            return findrep(val, btn.val1, btn.val2);
        case octal:
            return dec2oct(val);
        case backspace:
            return val / 10;
    }
    return -1;
}

void dfs(const vector<Button>& buttons, int cur, int level,
        unordered_set<int> &values) {
    values.insert(cur);
    if (level >= 3) {
        return;
    }
    for (const Button& btn : buttons) {
        const int next = apply(btn, cur);
        dfs(buttons, next, level + 1, values);
    }
}

void dfs2(const vector<Button>& buttons, int cur, int level,
        unordered_set<int> &values) {
    values.insert(cur);
    for (const Button& btn : buttons) {
        const int next = apply(btn, cur);
        if (values.find(next) == cend(values) && next <= 9999){
            dfs2(buttons, next, level + 1, values);
        }
    }
}

int main() {
    vector<Button> buttons = read_input();
    // part 1
    {
        unordered_set<int> values;
        dfs(buttons, 0, 0, values);
        const int sum = accumulate(cbegin(values), cend(values), 0);
        printf("Level 3 sum: %d\n", sum);
    }
    // part 2
    {
        unordered_set<int> values;
        dfs2(buttons, 0, 0, values);
        const int sum = accumulate(cbegin(values), cend(values), 0);
        printf("All sum: %d\n", sum);
    }
    return 0;
}
