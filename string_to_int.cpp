#include <stdexcept>

#include "stdio.h"
#include "string"

using std::string;

string getOnlyNumber(string s);
bool isPositiveInteger(string s);
bool isSign(char c);
int whichSign(char c);
bool isDigit(char c);
long long toNum(string s);
bool notStartWithSpaceOrNum(string s);
bool isSpace(char c);
bool OkInput(string s);
bool foundDigit(string s);
int main() {
    string s = "+-12";
    if (notStartWithSpaceOrNum(s) && isSign(s[0]) != true)
        printf("%d\n", 0);

    if (!OkInput(s))
        printf("%d\n", 0);




    string f_s = getOnlyNumber(s);
    printf("%s\n", f_s.c_str());

    long long num = toNum(f_s);

    //int num = std::stoi(f_s);

    if (!isPositiveInteger(s)) {
        num = -num;
    }

    if (num > INT_MAX)
        return INT_MAX;

    if (num < INT_MIN)
        return INT_MIN;
    printf("%d\n", num);

}

string getOnlyNumber(string str) {
    string s = "";
    bool flag = false;
    for (int i = 0; i < str.length(); i++) {
        if (static_cast<int>(str[i]) <=57 && static_cast<int>(str[i]) >= 48) {
            flag = true;
            s.push_back(str[i]);
        }
        if (flag == true && (static_cast<int>(str[i]) < 48 || static_cast<int>(str[i]) > 57)) {
            //printf("Kich hoat o idx = %d va str[i] = %c", i, str[i]);
            return s;
        }
    }
    return s;
}
bool isPositiveInteger(string str) {
    int curr = 0;
    if (isDigit(str[curr]))
        return true;

    if (!foundDigit(str))
        return true;
    while (curr<str.length() && isDigit(str[curr]) != true) {
        curr++;
        //printf("%d\n", curr);
    }

    if (curr == str.length()) {
        throw std::invalid_argument("Invalid input");
    }
    int tmp_idx = curr-1;
    //printf("%c\n", str[tmp_idx]);
    /*if (isSign(str[tmp_idx]))
        printf("Nhan dung\n");*/
    if (tmp_idx >=0 && isSign(str[tmp_idx])) {
        int sign_num = whichSign(str[tmp_idx]);
        //printf("%d\n", sign_num);
        if (sign_num ==  45)
            return false;
        curr++;
    }

    return true;
}
bool isSign(char c) {
    return c == '+' || c == '-' ;
}
int whichSign(char c) {
    return static_cast<int>(c);
}
bool isDigit(char c) {
    return c >= '0' && c <= '9';
}
long long toNum(string s) {
    long long num = 0;
    long long limit = (long long)INT_MAX + 1;
    for (char c : s) {
        int digit = c - '0';
        if (num > (limit - digit) / 10)
            return limit;
        num = num * 10 + digit;
    }
    return num;
}
bool notStartWithSpaceOrNum(string s){
    if (s.empty())
        return false;
    int idx = 0;
    if(isDigit(s.at(idx)) == false && isSpace(s.at(idx)) == false )
        return true;
    return false;
}

bool isSpace(char c) {
    return c == ' ' || c == '\n' || c == '\t' || c == '\r';
}

bool OkInput(string s) {
    if (s.empty())
        return false;
    int idx = 0;
    while (idx<s.length() && isSpace(s.at(idx)) == true) {
        idx++;
    }

    if (idx == s.length()) {
        return false;
    }
    if (!isDigit(s.at(idx)) && !isSign(s.at(idx))) {
        return false;
    }

    if (isSign(s.at(idx))) {
        idx++;
        if (idx ==s.length() || !isDigit(s.at(idx))) {
            return false;
        }
    }
    return true;
}

bool foundDigit(string s) {
    for (char c : s) {
        if (isDigit(c)) {
            return true;
        }
    }
    return false;
}