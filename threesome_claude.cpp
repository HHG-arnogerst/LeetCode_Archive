#include <iostream>
#include <vector>
#include <algorithm>
using std::vector;
using std::sort;

// Lưu trạng thái đang tìm
struct MatrixState {
    vector<vector<int> > matrix;
    vector<bool> used;
};

// Lưu một kết quả hoàn chỉnh
struct MatrixResult {
    int idx;
    vector<vector<int> > matrix;
};

// Quản lý tất cả kết quả
struct MatrixCollection {
    vector<MatrixResult> results;
};

auto choose(const vector<int> &arr, MatrixState &state, int first) -> void;

auto solve(const vector<int> &arr, MatrixState &state, MatrixCollection &collection) -> void;

auto traverseMatrix(const vector<vector<int> > &matrix) -> void;

auto main() -> int {
    vector<int> arr = {2,-3,0,-2,-5,-5,-4,1,2,-2,2,0,2,-4,5,5,-10};

    // Sắp xếp để cố định thứ tự phần tử
    sort(arr.begin(), arr.end());

    MatrixState matrixState;
    matrixState.used.resize(arr.size(), false);

    MatrixCollection matrixCollection;
    solve(arr, matrixState, matrixCollection);

    for (const auto &result: matrixCollection.results) {
        traverseMatrix(result.matrix);
    }

    return 0;
}

auto solve(const vector<int> &arr, MatrixState &state, MatrixCollection &collection) -> void {
    for (int i = 0; i < static_cast<int>(arr.size()); ++i) {
        if (arr[i] > 0) break;
        if (i > 0 && arr[i] == arr[i - 1]) continue;

        state.used[i] = true;
        choose(arr, state, i);
        state.used[i] = false;

        if (!state.matrix.empty()) {
            MatrixResult result;
            result.idx = collection.results.size();
            result.matrix = state.matrix;
            collection.results.push_back(result);

            state.matrix.clear();
        }
    }
}

auto choose(const vector<int> &arr, MatrixState &state, int first) -> void {
    int left = first + 1;
    int right = static_cast<int>(arr.size()) - 1;

    while (left < right) {
        int sum = arr[first] + arr[left] + arr[right];

        if (sum < 0) {
            ++left;
        } else if (sum > 0) {
            --right;
        } else {
            state.used[left] = state.used[right] = true;
            state.matrix.push_back({arr[first], arr[left], arr[right]});
            state.used[left] = state.used[right] = false;

            ++left;
            --right;
            while (left < right && arr[left] == arr[left - 1]) ++left;
        }
    }
}

auto traverseMatrix(const vector<vector<int> > &matrix) -> void {
    for (const auto &row: matrix) {
        std::cout << "---------------------------------------\n";
        for (const auto &col: row) {
            std::cout << col << " ";
        }
        std::cout << std::endl;
    }
}