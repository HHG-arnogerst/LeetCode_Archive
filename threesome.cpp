#include "iostream"
#include "vector""

using std::vector;
auto reVec(vector<int> &vec) -> void;
auto matrixization (vector<int> &vec,int row, int col) -> vector<vector<int>>;
auto traverseMatrix(vector<vector<int>> &matrix) -> void;
auto traverseVectorBool(vector<bool> &vec) -> void;
const int col = 3;
auto main() -> int {
    vector<int> vec = {1,2,3,4};

    int row = vec.size()/col;
    if (row*col != vec.size()) {
        row ++;
    }
    auto res = matrixization(vec,2,2);
    vector<bool> flag_flip ;
    for (auto i = 0;i<vec.size();i++) {
        flag_flip.push_back(false);
    }
    traverseMatrix(res);
    traverseVectorBool(flag_flip);

    return 0;
}

auto reVec(vector<int> &vec) -> void {
    vec.clear();
}

auto matrixization(vector<int> &vec,int row, int col) -> vector<vector<int>> {
    vector<vector<int>> res;

    for (int i = 0; i < row; i++) {
        vector<int> row;

        for (int j = 0; j < col; j++) {
            int index = i*col + j;
            if (index>=vec.size()) break;

            row.push_back(vec.at(i * col + j));
        }

        res.push_back(row);
    }

    return res;
}

auto traverseMatrix(vector<vector<int>> &matrix) -> void {
    for (const auto &row : matrix) {
        for (const auto &col : row) {
            std::cout << col << " ";
        }
        std::cout << std::endl;
    }
}

auto traverseVectorBool(vector<bool> &vec) -> void {
    for (const bool &row : vec) {
        printf(" %s ",row ? "true" : "false");
    }
    std::cout << std::endl;
}