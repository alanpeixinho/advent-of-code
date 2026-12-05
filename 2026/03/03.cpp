#include <algorithm>
#include <cstdio>
#include <cstring>
#include <set>
#include <unordered_set>
#include <vector>

using namespace std;

struct Pos {
    int row, col;
    bool operator<(const Pos& other) const {
        if (row < other.row)
            return true;
        else if (row > other.row)
            return false;
        return col < other.col;
    }
    bool operator==(const Pos& other) const = default;
};

template <>
struct std::hash<Pos> {
    std::size_t operator()(const Pos& p) const noexcept {
        return p.row * 100000 + p.col;
    }
};

struct SparseGrid {
    int nrows, ncols;
    unordered_set<Pos> points;
};

bool occupied(const SparseGrid& grid, int row, int col) {
    if (row < 0 || col < 0 || row >= grid.nrows || col >= grid.ncols)
        return false;
    return grid.points.find(Pos{row, col}) != cend(grid.points);
}

void occupy(SparseGrid& grid, int row, int col) {
    grid.points.insert(Pos{row, col});
}

void print_grid(const SparseGrid& grid) {
    for (int i = 0; i < grid.nrows; ++i) {
        for (int j = 0; j < grid.ncols; ++j) {
            const char cur = occupied(grid, i, j) ? '#' : '.';
            putc(cur, stdout);
        }
        putc('\n', stdout);
    }
}

SparseGrid read_input() {
    SparseGrid grid;

    for (int i = 0; ; ++i) {
        char line[4096];
        fgets(line, sizeof(line), stdin);
        if (feof(stdin)) {
            grid.nrows = i;
            break;
        }
        if (i == 0) {
            grid.ncols = strlen(line) - 1;
        }
        for (int j = 0; line[j] == '.' || line[j] == '#'; ++j) {
            if (line[j] == '#') {
                occupy(grid, i, j);
            }
        }
    }
    return grid;
}

int count_squares(const SparseGrid& grid, int side) {
    int count = 0;
    for (const Pos& pos: grid.points) {
        if (pos.row + side >= grid.nrows || pos.col + side >= grid.ncols)
            continue;
        if (occupied(grid, pos.row + side, pos.col) &&
                occupied(grid, pos.row, pos.col + side) &&
                occupied(grid, pos.row + side, pos.col + side)) {
            count++;
        }
    }
    return count;
}

Pos rot_90(Pos shift) {
    return Pos {
        .row = shift.col,
        .col = -shift.row
    };
}

int rotated_count_squares(const SparseGrid& grid, Pos shift) {
    int count = 0;
    for (const Pos& pos: grid.points) {
        bool all_occupied = true;

        Pos cur_pos = pos;
        Pos rot_shift = shift;
        for (int i = 1; i < 4 && all_occupied; ++i) {
            cur_pos = Pos {
                .row = cur_pos.row + rot_shift.row,
                .col = cur_pos.col + rot_shift.col
            };
            rot_shift = rot_90(rot_shift);
            all_occupied &= occupied(grid, cur_pos.row, cur_pos.col);
        }

        count += all_occupied;
    }
    return count;
}

int main() {

    SparseGrid grid = read_input();
    int count = 0;
    const int max_side = min(grid.nrows, grid.ncols);
    for (int side = 1; side <= max_side; ++side) {
        count += count_squares(grid, side);
    }
    printf("# of squares: %d\n", count);
    int count_rotated = 0;
    for (int shift_row = 0; shift_row <= max_side; ++shift_row)
        for (int shift_col = 0; shift_col <= max_side; ++shift_col) {
            if (shift_row * shift_row + shift_col * shift_col > max_side * max_side)
                continue;
            if (shift_row == 0 && shift_col == 0)
                continue;
            count_rotated += rotated_count_squares(grid, Pos {shift_row, shift_col});
        }
    // subtract non rotated count, because I endup counting twice
    // in clockwise and counter clockwise order
    printf("# of rotated squares: %d\n", count_rotated - count);

    return 0;
}
