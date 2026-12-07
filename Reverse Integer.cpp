#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include <iostream>
#include <vector>
#include <math.h>
#include <algorithm>
#include <sstream>
int reverseInteger(int x);
int getLength(int x);
std::vector<int> slice(int x);
int test (int x);
int main() {
    int x  = 1534236469;
    printf("%d\n",test(x));

}

int getLength(int x) {
    int res = 0;
    if (x == 0)
        return 1;

    if (x<0) {
        x = -x;
    }
    if (x>0 && x<10) {
        res = 1;
        return res;
    }

    //printf("%d\n",debt);
    while (x>0) {
        //printf("%d\n",debt);

        res ++;
        x /=10;
        //printf("%d\n",debt);
    }
    return res;



}
std::vector<int> slice(int x) {
    std::vector<int> res;
    while (x>0) {
        res.push_back(x%10);
        x/=10;
    }
    return res;
}
int reverseInteger(int x) {
    bool  isNegative = false;
    if (x == 0)
        return 0;
    if (x < 0) {
        isNegative = true;
        x = -x;
    }
    long long  res = 0;
    std::vector<int> tmp = slice(x);
    int len = tmp.size();
    int idx = 0;
    while (len>0) {
        res += tmp.at(idx)*pow(10,len-1);
        idx++;
        len --;
    };
    if (isNegative)
        res = -res;
    if (res > INT_MAX || res < INT_MIN)
        return 0;
    return static_cast<int>(res);
}

int test(int x) {
    bool isNeg = false;
    if(x<0)
        isNeg = true;
    std::string str = std::to_string(x);
    std::reverse(str.begin(), str.end());
    int num = 0;

    std::stringstream ss(str);
    if (ss >> num) {
        std::cout << num << '\n';
    }
    if(isNeg)
        num = -num;
    return num;
}