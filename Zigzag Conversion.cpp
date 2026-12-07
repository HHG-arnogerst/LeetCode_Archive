#include <format>
#include <format>
#include <iostream>
#include <vector>
#include <string>
#include <vector>
#include <algorithm>

#include "stdio.h"


struct Board {
    std::string str;
    int lenStr;
    int quot;
    int L_base;
    int H;
    int L_total;
    int debt;
    int offset;
    int total_pay;
};

void initBoard(struct Board *board, std::string s, int numRows);

std::vector<std::vector<int> > initMatrix(struct Board *board);

void printBoard(std::vector<std::vector<char> > vec);

void VaoViec(std::vector<std::vector<int> > *vec, struct Board *board);

std::vector<std::vector<char> > convert(std::vector<std::vector<int> > &vec);

std::vector<int> getLine(std::vector<std::vector<int> > *vec);

std::string toString(std::vector<int> vec);

int main() {
    std::string s = "ABCD";
    int numRows = 2;
    struct Board board;
    if (numRows == 1) { std::cout << s; return 0; }
    initBoard(&board, s, numRows);


    std::vector<std::vector<int> > matrix = initMatrix(&board);
    VaoViec(&matrix, &board);
    std::vector<std::vector<char> > char_vec = convert(matrix);
    printBoard(char_vec);
    std::vector<int> line = getLine(&matrix);
    for (auto i: line) {
        std::cout << i << " ";
    }
    std::string res = toString(line);
    std::cout << res << std::endl;
}

void initBoard(struct Board *board, std::string s, int numRows) {
    board->str = s;
    board->lenStr = s.length();
    board->H = numRows;
    board->offset = board->H - 2;
    board->total_pay = board->H + board->offset;
    board->quot = board->lenStr / board->total_pay;
    board->debt = board->lenStr % board->total_pay;
    board->L_base = board->quot * ((board->offset) + 1);
    board->L_total = board->L_base
               + (board->debt > 0 ? 1 : 0)
               + std::max(0, board->debt - board->H);

}

std::vector<std::vector<int> > initMatrix(struct Board *board) {
    return std::vector<std::vector<int> >(board->H, std::vector<int>(board->L_total));
}

std::vector<std::vector<char> > convert(std::vector<std::vector<int> > &vec) {
    std::vector<std::vector<char> > result(
        vec.size(),
        std::vector<char>(vec[0].size())
    );

    for (int i = 0; i < vec.size(); i++) {
        for (int j = 0; j < vec[i].size(); j++) {
            result[i][j] = static_cast<char>(vec[i][j]);
        }
    }

    return result;
}

void printBoard(std::vector<std::vector<char> > vec) {
    for (const auto &row: vec) {
        for (const auto &e: row) {
            std::cout << e << " ";
        }
        std::cout << std::endl;
    }
}

void VaoViec(std::vector<std::vector<int> > *vec, struct Board *board) {
    int start_idx = 0;
    int end_idx = board->L_total - 1;
    int gap = board->offset;

    int start_str = 0;
    int curr_char = 0;
    int curr_col = 0;

    for (int k = 0; k < board->quot; k++) {
        // handleCol
        for (int i = 0; i < board->H; i++) {
            (*vec)[i][start_idx] = board->str.at(curr_char);
            curr_char++;
        }

        //handleOffset
        for (int i = 0, _row = board->H - 1 - 1, _col = curr_col + 1; i < board->offset; i++, _row--, _col++) {
            (*vec)[_row][_col] = board->str.at(curr_char);
            curr_char++;
        }


        start_idx += 1 + gap;
        curr_col = start_idx;
    }
    //handleDebt
    //
    if (board->debt > 0 ) {
        int _remaining = board->debt;
        int _paid = 0;
        int _row = 0;
        int _col = curr_col;

        while (_paid < _remaining && _paid < board->H) {
            (*vec)[_row][_col] = board->str.at(curr_char);

            curr_char++;
            _paid++;
            _row++;
        }
        // handle remaining offset
        _row = board->H - 2;
        _col++;

        for (int i = 0;
             i < board->offset && _paid < _remaining;
             i++) {
            (*vec)[_row][_col] = board->str.at(curr_char);

            curr_char++;
            _paid++;

            _row--;
            _col++;
        }
    }
}

std::vector<int> getLine(std::vector<std::vector<int> > *vec) {
    std::vector<int> result;
    for (const auto &row: *vec) {
        for (const auto &e: row) {
            if (e != 0)
                result.push_back(e);
        }
    }
    return result;
}
std::string toString(std::vector<int> vec) {
    std::string result = "";
    for (const auto &e: vec) {
        result.push_back(static_cast<char>(e));
    }
    return result;
}