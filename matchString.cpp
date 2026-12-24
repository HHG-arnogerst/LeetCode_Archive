#include <algorithm>

#include "stdio.h"
#include "string"
#include "iostream"
#include <tuple>
#include "ranges"
#include "math.h"
#include <functional>

using std::string;
using std::views::zip;
using std::get;
using std::cout;
using std::endl;

bool is_match(string p, string c);

auto traverse(string c, string p) -> void;

auto getStringLength(string p) -> int;

auto main() -> int {
    //std::cout << __cplusplus << '\n';
    //is_match("bui thien khai","minh duc le");
    if (is_match("aab", "c*a*b"))
        printf("Trung\n");
    //printf("%d\n",getStringLength(""));

    cout << is_match("aab", "c*a*b") << endl;  // 1
    cout << is_match("mississippi", "mis*is*p*.") << endl; // 0
    cout << is_match("aaa", "a*a") << endl;    // 1
    cout << is_match("ab", ".*") << endl;      // 1
    cout << is_match("a", "ab*") << endl;      // 1
    return 0;
}


bool is_match(string c, string p) {
    int idx_c = 0, idx_p = 0;

    int len_c = c.length();
    int len_p = p.length();

    std::function<bool(int, int)> match =
        [&](int idx_c, int idx_p) -> bool {

            if (idx_p == len_p)
                return idx_c == len_c;

            bool first_match = false;

            if (idx_c < len_c &&
                (c.at(idx_c) == p.at(idx_p) || p.at(idx_p) == '.')) {
                first_match = true;
                }

            if (idx_p + 1 < len_p &&
                p.at(idx_p + 1) == '*') {

                // Case 1: Bỏ qua ký tự và dấu *
                if (match(idx_c, idx_p + 2))
                    return true;

                // Case 2: Dùng * để match thêm ký tự
                if (first_match) {
                    if (match(idx_c + 1, idx_p))
                        return true;
                }

                return false;
                }

            if (first_match) {
                return match(idx_c + 1, idx_p + 1);
            }

            if (idx_c >= len_c)
                return false;

            if (c.at(idx_c) != '.' && p.at(idx_p) != '.')
                return false;

            return false;
    };

    return match(idx_c, idx_p);
}
void handle_dot(string p, string c) {
    for (std::tuple<char &, char &> elem: zip(p, c)) {
        if (get<0>(elem) == '.' || get<1>(elem) == '.') {
            printf("%c ", std::get<0>(elem));
            printf("activating condition ");
        }
    }
}

auto traverse(string c, string p) -> void {
    int idx = 0;
    int len_c = getStringLength(c);
    int len_p = getStringLength(p);
    printf("len_c = %d\n len_p = %d \n", len_c, len_p);
    while (idx < std::max(len_c, len_p)) {
        printf("idx = %d ", idx);
        if (idx < len_c) printf("%c", c.at(idx));
        printf(" ");
        if (idx < len_p) printf("%c ", p.at(idx));
        printf("\n");
        idx++;
    }
}

auto getStringLength(string p) -> int {
    if (p == "") return 0;
    int count = 0;
    for (char c: p) {
        count++;
    }
    return count;
}
