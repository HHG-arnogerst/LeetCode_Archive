#include "iostream"
#include "vector""
#include "algorithm"
using std::vector;
using std::sort;
const int COLS = 3;


// Lưu trạng thái đang được Backtracking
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

auto reVec(vector<int> &vec) -> void;

auto matrixization(vector<int> &vec, int row, int col) -> vector<vector<int> >;

auto traverseMatrix(vector<vector<int> > &matrix) -> void;

auto traverseVectorBool(vector<bool> &vec) -> void;

auto backtracking(const vector<int> &arr, MatrixResult &matrixResult, MatrixCollection &matrixCollection);

vector<vector<int> > threeSum(vector<int>& nums);

bool sumEqualZero(vector<int>& row);

auto choose(
    const vector<int> &arr,
    MatrixState &state,
    MatrixCollection &collection,
    vector<int> &row,
    int pos
) -> void;

auto backtrack(
    const vector<int>& arr,
    MatrixState& state,
    MatrixCollection& collection
) -> void;
const int col = 3;

auto main() -> int {
    vector<int> arr = {2,-3,0,-2,-5,-5,-4,1,2,-2,2,0,2,-4,5,5,-10};

    vector<vector<int>> res ;

    // Sắp xếp để cố định thứ tự phần tử
    sort(arr.begin(), arr.end());

    MatrixState matrixState;
    matrixState.used.resize(arr.size(),false);

    MatrixCollection matrixCollection;
    backtrack(arr, matrixState, matrixCollection);

    for (int i = 0; i < matrixCollection.results.size(); ++i) {

        // Sub-matrix thứ i
        MatrixResult& result = matrixCollection.results[i];
        //printf("---------------------------------------\n");
        for (int j = 0; j < result.matrix.size(); ++j) {

            // Row thứ j
            vector<int>& row = result.matrix[j];

            /*for (int k = 0; k < row.size(); ++k) {
                std::cout << row[k] << " ";
            }*/
            if (sumEqualZero(row)) {
                //res.push_back(row);
                vector<int> temp = row;
                sort(temp.begin(), temp.end());
                bool duplicate = false;

                for (const auto& existing : res) {
                    if (existing == temp) {
                        duplicate = true;
                        break;
                    }
                }

                if (!duplicate) {
                    res.push_back(temp);
                }
            }



            //printf("---------------------------------------");
            //std::cout << '\n';
        }
    }

    /*std::cout << "Total matrices: "
         << matrixCollection.results.size() << '\n';*/

    traverseMatrix(res);

    return 0;
}

auto reVec(vector<int> &vec) -> void {
    vec.clear();
}

auto matrixization(vector<int> &vec, int row, int col) -> vector<vector<int> > {
    vector<vector<int> > res;

    for (int i = 0; i < row; i++) {
        vector<int> row;


        for (int j = 0; j < col; j++) {
            int index = i * col + j;
            if (index >= vec.size()) break;

            row.push_back(vec.at(i * col + j));
        }

        res.push_back(row);
    }

    return res;
}

auto traverseMatrix(vector<vector<int> > &matrix) -> void {
    for (const auto &row: matrix) {
        printf("---------------------------------------\n");
        for (const auto &col: row) {
            std::cout << col << " ";
        }
        std::cout << std::endl;
    }
}

auto traverseVectorBool(vector<bool> &vec) -> void {
    for (const bool &row: vec) {
        printf(" %s ", row ? "true" : "false");
    }
    std::cout << std::endl;
}

void choose(
    const vector<int>& arr,
    MatrixState& state,
    MatrixCollection& collection,
    vector<int>& row,
    int pos
) {
    // Đã chọn đủ 3 phần tử
    if (row.size() == COLS) {

        // Thêm hàng vào ma trận
        state.matrix.push_back(row);

        // Bắt đầu xây dựng hàng tiếp theo
        backtrack(arr, state, collection);

        // Quay lui
        state.matrix.pop_back();

        return;
    }

    for (int i = pos; i < arr.size(); ++i) {

        if (state.used[i]) continue;

        //if (i>pos && arr[i] == arr[i - 1] && !state.used[i-1]) continue;

        state.used[i] = true;
        row.push_back(arr[i]);

        choose(arr, state, collection, row, i + 1);

        // Khôi phục trạng thái
        row.pop_back();
        state.used[i] = false;
    }
}

void backtrack(
    const vector<int>& arr,
    MatrixState& state,
    MatrixCollection& collection
) {

    int remaining = 0;

    for (int i = 0; i < arr.size(); ++i) {
        if (!state.used[i]) {
            ++remaining;
        }
    }
    // Không đủ phần tử để tạo thêm một hàng
    if (remaining < COLS) {

        if (!state.matrix.empty()) {
            MatrixResult result;

            result.idx = collection.results.size();
            result.matrix = state.matrix;

            collection.results.push_back(result);
        }

        return;
    }

    // Kiểm tra đã sử dụng hết phần tử chưa
    if (state.matrix.size() * COLS == arr.size()) {

        MatrixResult result;

        result.idx = collection.results.size();
        result.matrix = state.matrix;

        collection.results.push_back(result);

        return;
    }

    vector<int> row;

    // Tìm phần tử nhỏ nhất chưa được sử dụng
    int start = 0;

    while (start < arr.size() && state.used[start]) {
        ++start;
    }

    /*if (start > 0 &&
    arr[start] == arr[start - 1] &&
    !state.used[start - 1]) {
        return;
    }*/

    // Cố định phần tử đầu tiên của hàng
    state.used[start] = true;
    row.push_back(arr[start]);

    // Chọn thêm 2 phần tử để hoàn thành hàng
    choose(arr, state, collection, row, start + 1);

    // Khôi phục phần tử đầu tiên
    state.used[start] = false;
}

bool sumEqualZero(vector<int>& row) {
    int sum = 0;
    for (int  k = 0; k < row.size(); ++k) {
        sum += row[k];
    }
    return sum == 0;
}
