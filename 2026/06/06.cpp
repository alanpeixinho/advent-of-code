#include <algorithm>
#include <cassert>
#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iterator>
#include <list>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

struct Graph {
    unordered_map<int, set<int>> edges;
    void add_edge(int node1, int node2) {
        edges[node1].insert(node2);
        edges[node2].insert(node1);
    }
    void remove_node(int node) {
        for (int n: edges[node]) {
            edges[n].erase(node);
            if (edges[n].empty())
                edges.erase(n);
        }
        edges.erase(node);
    }
    Graph() {}
    Graph(Graph& other)
        :edges(other.edges) {
    }
};

int dist(Graph& g, int source, int target) {

    deque<pair<int, int>> q;
    unordered_set<int> visited;
    visited.reserve(g.edges.size());

    visited.insert(source);
    q.push_back({source, 0});

    while (!q.empty()) {
        const auto& [node, level] = q.front();
        q.pop_front();
        if (node == target) {
            return level;
        }
        for (int child: g.edges[node]) {
            if (visited.find(child) == cend(visited)) {
                q.push_back({child, level + 1});
                visited.insert(child);
            }
        }
    }
    return INT_MAX;
}

vector<int> path_traversal(Graph& g, int source, int target) {

    deque<pair<int, int>> q;
    unordered_set<int> visited;
    unordered_map<int, int> parent;
    parent.reserve(g.edges.size());
    visited.reserve(g.edges.size());

    visited.insert(source);
    q.push_back({source, 0});

    const int NIL = -1;
    parent[source] = NIL;

    while (!q.empty()) {
        const auto& [node, level] = q.front();
        q.pop_front();
        if (node == target) {
            break;
        }
        for (int child: g.edges[node]) {
            if (visited.find(child) == cend(visited)) {
                parent[child] = node;
                q.push_back({child, level + 1});
                visited.insert(child);
            }
        }
    }

    vector<int> nodes_path;
    int cur = target;

    while (cur != NIL) {
        nodes_path.push_back(cur);
        cur = parent[cur];
    }

    return { crbegin(nodes_path), crend(nodes_path) };
}

// check if they share a corner, ie have distance 2
bool are_dist2(Graph& g, int n1, int n2) {
    for (int child: g.edges[n1]) {
        if (g.edges[child].find(n2) != cend(g.edges[child]))
            return true;
    }
    return false;
}


unordered_set<int> filter_degree(Graph& graph, int degree) {
    unordered_set<int> nodes;
    nodes.reserve(4);
    for (const auto& [node, edges]: graph.edges) {
        if (degree == edges.size()) {
            nodes.insert(node);
        }
    }
    return nodes;
}

void print_graph(Graph& g) {
    for (auto& [n1, edge]: g.edges) {
        for (int n2: edge) {
        }
    }
}

void print_grid(vector<int>& grid, int nrows, int ncols) {
    for (int i = 0; i < nrows; ++i) {
        for (int j = 0; j < ncols; ++j) {
            printf("%d ", grid[i * ncols + j]);
        }
        printf("\n");
    }
}

vector<int> order_corners(Graph& graph, vector<vector<int>>& all_corners, unordered_set<int>& corners) {
    if (all_corners.empty()) { // first level
       vector<int> ordered_corners {cbegin(corners), cend(corners)};
       int dists[4] = { 0,
           dist(graph, ordered_corners[0], ordered_corners[1]),
           dist(graph, ordered_corners[0], ordered_corners[2]),
           dist(graph, ordered_corners[0], ordered_corners[3])
       };
       //make more distant corners be in diagonal
       if (dists[2] < dists[1]) {
           swap(ordered_corners[1], ordered_corners[2]);
       } else if (dists[2] < dists[3]) {
           swap(ordered_corners[3], ordered_corners[2]);
       }
       return ordered_corners;
    } else {
        // find corners that are 2 degree childs of last corners to keep order
        auto& last_corners = all_corners.back();
        vector<int> ordered_corners;
        for (int last_corner: last_corners) {
            for (int corner: corners) {
                if (are_dist2(graph, last_corner, corner)) {
                    ordered_corners.push_back(corner);
                    break;
                }
            }
        }
        return ordered_corners;
    }
}

vector<vector<int>> find_corner_levels(Graph& graph) {

    const int n_nodes = graph.edges.size();
    Graph tmp_graph { graph };

    vector<vector<int>> all_corners;
    //vector<vector<int>> all_borders;

    int level = 0;
    while (!tmp_graph.edges.empty()) {
        unordered_set<int> corners = filter_degree(tmp_graph, 2);
        unordered_set<int> borders = filter_degree(tmp_graph, 3);
        for (int n: borders)
            tmp_graph.remove_node(n);
        for (int n: corners)
            tmp_graph.remove_node(n);
        //all_borders.push_back(borders);
        all_corners.push_back(order_corners(graph, all_corners, corners));
    }

    return all_corners;
}

inline int coord_to_idx(int ncols, int i, int j) {
    return i * ncols + j;
}

vector<int> fill_grid(Graph& g) {
    const vector<vector<int>> all_corners = find_corner_levels(g);
    const int ncols = sqrt(g.edges.size()); // assume squared
    const int nrows = ncols;
    const int n_levels = all_corners.size();
    vector<int> grid(nrows * ncols);

    for (int level = 0; level < n_levels; ++level) {
        {
            auto corners_path = path_traversal(g, all_corners[level][0], all_corners[level][1]);
            for (int ni = 0; ni < corners_path.size(); ++ni) {
                grid[coord_to_idx(ncols, level, level + ni)] = corners_path[ni];
            }
        }
        {
            auto corners_path = path_traversal(g, all_corners[level][1], all_corners[level][2]);
            for (int ni = 0; ni < corners_path.size(); ++ni) {
                grid[coord_to_idx(ncols, level + ni, ncols - 1 -level)] = corners_path[ni];
            }
        }
        {
            auto corners_path = path_traversal(g, all_corners[level][2], all_corners[level][3]);
            for (int ni = 0; ni < corners_path.size(); ++ni) {
                grid[coord_to_idx(ncols, nrows - 1 - level, ncols - 1 - level - ni)] = corners_path[ni];
            }
        }
        {
            auto corners_path = path_traversal(g, all_corners[level][3], all_corners[level][0]);
            for (int ni = 0; ni < corners_path.size(); ++ni) {
                grid[coord_to_idx(ncols, nrows - 1 - level - ni, level)] = corners_path[ni];
            }
        }

    }

    return grid;
}

int max_dist(Graph& g, int source) {

    deque<pair<int, int>> q;
    unordered_set<int> visited;
    visited.reserve(g.edges.size());

    visited.insert(source);
    q.push_back({source, 0});

    int max_level = 0;
    while (!q.empty()) {
        const auto& [node, level] = q.front();
        max_level = max(max_level, level);
        q.pop_front();
        for (int child: g.edges[node]) {
            if (visited.find(child) == cend(visited)) {
                q.push_back({child, level + 1});
                visited.insert(child);
            }
        }
    }
    return max_level;
}

pair<int, int> find_grid_pos(const vector<int>& grid, int node) {
    const int ncols = sqrt(grid.size()); // assume square
    for (int i = 0; i < grid.size(); ++i) {
        if (grid[i] == node) {
            return { i / ncols, i % ncols };
        }
    }
    return {INT_MAX, INT_MAX};
}

Graph read_input() {
    Graph g;
    while (true) {
        char line[4096];
        int node;
        fgets(line, sizeof(line), stdin);
        sscanf(line, "%d", &node);
        if (feof(stdin))
            break;
        char* line_ptr = strstr(line, "-") + 1;
        while (true) {
            int child;
            sscanf(line_ptr, "%d", &child);
            g.add_edge(node, child);
            line_ptr = strstr(line_ptr, ",");
            if (line_ptr == nullptr)
                break;
            line_ptr++;
        }
    }
    return g;
}

inline pair<int, int> operator-(const pair<int, int>& p1, const pair<int, int>& p2) {
    return {p1.first - p2.first, p1.second - p2.second};
}

inline pair<int, int> operator+(const pair<int, int>& p1, const pair<int, int>& p2) {
    return {p1.first + p2.first, p1.second + p2.second};
}

inline void print_pos(const pair<int, int>& p) {
    printf("(%d, %d)", p.first, p.second);
}

inline bool operator==(const pair<int, int>& p1, const pair<int, int>& p2) {
    return p1.first == p2.first && p1.second == p2.second;
}

inline pair<int, int> rot90(const pair<int, int>& p, int side) {
    return {p.second, side - p.first};
}

inline pair<int, int> fliprow(const pair<int, int>& p, int side) {
    return {side - p.first, p.second};
}

inline pair<int, int> flipcol(const pair<int, int>& p, int side) {
    return {p.first, side - p.second};
}

bool points_register(const pair<int, int>& fixed_1, const pair<int, int>& fixed_2, const pair<int, int>& fixed_3,
        pair<int, int>& pos_1, pair<int, int>& pos_2, pair<int, int>& pos_3, pair<int, int>& pos_target, int ncols) {
    for (int rot = 0; rot < 4; ++rot) { // all possible combinations of rot and flip
        pos_1 = rot90(pos_1, ncols);
        pos_2 = rot90(pos_2, ncols);
        pos_3 = rot90(pos_3, ncols);
        pos_target = rot90(pos_target, ncols);

        for (int row = 0; row < 2; ++row) {
            pos_1 = fliprow(pos_1, ncols);
            pos_2 = fliprow(pos_2, ncols);
            pos_3 = fliprow(pos_3, ncols);
            pos_target = fliprow(pos_target, ncols);

            for (int col = 0; col < 2; ++col) {
                pos_1 = flipcol(pos_1, ncols);
                pos_2 = flipcol(pos_2, ncols);
                pos_3 = flipcol(pos_3, ncols);
                pos_target = flipcol(pos_target, ncols);

                if (fixed_1 - fixed_2 == pos_1 - pos_2 &&
                    fixed_1 - fixed_3 == pos_1 - pos_3 &&
                    fixed_2 - fixed_3 == pos_2 - pos_3) {
                    return true;
                }
            }
        }
    }
    return false;
}

int main() {

    Graph g = read_input();

    { // part 1
        int min_dist = INT_MAX, min_dist_node;
        for (const auto& [node, _]: g.edges) {
            const int dist = max_dist(g, node);
            if (dist < min_dist) {
                min_dist = dist;
                min_dist_node = node;
            }
        }
        printf("Center node: %d, distance: %d\n", min_dist_node, min_dist);
    }

    { // part 2 :kind of an ugly solution but good enouth
        const vector<int> grid = fill_grid(g);

        const int ncols = sqrt(grid.size()); // assume square

        const pair<int, int> fixed_1 {47, 30};
        const pair<int, int> fixed_2 {29, 59};
        const pair<int, int> fixed_3 {56, 35};

        pair<int, int> pos_1 = find_grid_pos(grid, 1);
        pair<int, int> pos_2 = find_grid_pos(grid, 2);
        pair<int, int> pos_3 = find_grid_pos(grid, 3);

        pair<int, int> pos_target = find_grid_pos(grid, 2026);
        if (!points_register(fixed_1, fixed_2, fixed_3, pos_1, pos_2, pos_3, pos_target, ncols))
            printf("Something went wrong\n");

        printf("Registered target point: ");
        print_pos( (fixed_1 - pos_1) + pos_target);
        printf("\n");
    }

    return 0;
}
