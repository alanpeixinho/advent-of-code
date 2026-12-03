#include <algorithm>
#include <climits>
#include <cstdio>
#include <unordered_map>

using namespace std;

void sort_count_3(int* id, int* count) {
    if (count[1] < count[2]) {
        swap(count[1], count[2]);
        swap(id[1], id[2]);
    }
    if (count[0] < count[1]) {
        swap(count[0], count[1]);
        swap(id[0], id[1]);
    }
}

int main() {
    unordered_map<int, int> counter;
    while (true) {
        int id;
        scanf("%d", &id);
        if (feof(stdin))
            break;
        counter[id]++;
    }


    int topk_count[3] = { 0 };
    int topk_id[3] = { 0 };

    int bottomk_count[3] = { INT_MAX, INT_MAX, INT_MAX };
    int bottomk_id[3] = { 0 };

    for (const auto& [id, count] : counter) {
        if (count > topk_count[2]) {
            topk_count[2] = count;
            topk_id[2] = id;
            sort_count_3(topk_id, topk_count);
        }
        if (count < bottomk_count[0]) {
            bottomk_count[0] = count;
            bottomk_id[0] = id;
            sort_count_3(bottomk_id, bottomk_count);
        }
    }

    printf("Top3 = %ld\n", long(topk_id[0]) * long(topk_id[1]) * long(topk_id[2]));
    printf("Bottom3 = %ld\n", long(bottomk_id[0]) * long(bottomk_id[1]) * long(bottomk_id[2]));

    return 0;
}
