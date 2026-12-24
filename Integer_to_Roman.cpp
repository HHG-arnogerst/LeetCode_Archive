#include <stdexcept>

#include "stdio.h"
#include "string"
#include <math.h>
#include <iostream>
using std::string;

string intToRoman(int num);

int lookUp(char c);

struct RomanNum {
    int num[13] = {
        1, 4, 5, 9, 10, 40, 50,
        90, 100, 400, 500, 900, 1000
    };

    string roman[13] = {
        "I", "IV", "V", "IX", "X", "XL", "L",
        "XC", "C", "CD", "D", "CM", "M"
    };
};

int getLength(int x);

RomanNum romanNum;

auto factory(int &div) -> string;

int reverseFac(string s);

int main() {
    int num = 58;
    int div = pow(10, getLength(num) - 1);
    std::cout<<factory(num);
    /*printf("%d\n", div);
    printf("%d\n", num / div);*/
    return  0;
}




int getLength(int x) {
    if (x == 0)
        return 0;
    if (x < 0) {
        x = -x;
    }

    int count = 0;
    while (x > 0) {
        count++;
        x /= 10;
    }
    return count;
}

auto factory(int &div) -> string {
    std::string result;
    if (div == 0)
        return "";
    if (div >= romanNum.num[12]) {
        result.append(romanNum.roman[12]);
        //printf("%s", romanNum.roman[12].c_str());
        div -= romanNum.num[12];
        result.append(factory(div));
        return result;
    }
    if (div >= romanNum.num[11]) {
        result.append(romanNum.roman[11]);
        //printf("%s", romanNum.roman[11].c_str());
        div -= romanNum.num[11];
        result.append(factory(div));
        return result;
    }
    if (div >= romanNum.num[10]) {
        result.append(romanNum.roman[10]);
        //printf("%s", romanNum.roman[10].c_str());
        div -= romanNum.num[10];
        result.append(factory(div));
        return result;
    }
    if (div >= romanNum.num[9]) {
        result.push_back(romanNum.roman[9].at(0));
        //printf("%s", romanNum.roman[9].c_str());
        div -= romanNum.num[9];
        result.append(factory(div));
        return result;
    }
    if (div >= romanNum.num[8]) {
        result.append(romanNum.roman[8]);
        //printf("%s", romanNum.roman[8].c_str());
        div -= romanNum.num[8];
        result.append(factory(div));
        return result;
    }
    if (div >= romanNum.num[7]) {
        result.append(romanNum.roman[7]);
        //printf("%s", romanNum.roman[7].c_str());
        div -= romanNum.num[7];
        result.append(factory(div));
        return result;
    }
    if (div >= romanNum.num[6]) {
        result.append(romanNum.roman[6]);
        //printf("%s", romanNum.roman[6].c_str());

        div -= romanNum.num[6];
        result.append(factory(div));
        return result;
    }
    if (div >= romanNum.num[5]) {
        result.append(romanNum.roman[5]);
        //printf("%s", romanNum.roman[5].c_str());
        div -= romanNum.num[5];
        result.append(factory(div));
        return result;
    }
    if (div >= 10) {
        result.append(romanNum.roman[4]);
        div -= romanNum.num[4];
        result.append(intToRoman(div));
        return result;
    }
    switch (div) {
        case 1:
            result.append(romanNum.roman[0]);
            //printf("%s", romanNum.roman[0].c_str());
            div -= romanNum.num[0];
            break;

        case 2:
            result.append("II");
            //printf("II");
            div = 0;
            break;

        case 3:
            result.append("III");
            //printf("III");
            div = 0;
            break;

        case 4:
            result.append(romanNum.roman[1]);
            //printf("%s", romanNum.roman[1].c_str());
            div = 0;
            break;

        case 5:
            result.append(romanNum.roman[2]);
            //printf("%s", romanNum.roman[2].c_str());
            div = 0;
            break;

        case 6:
            result.append("VI");
            //printf("VI");
            div = 0;
            break;

        case 7:
            result.append("VII");
            //printf("VII");
            div = 0;
            break;

        case 8:
            result.append("VIII");
            //printf("VIII");
            div = 0;
            break;

        case 9:
            result.append(romanNum.roman[3]);
            //printf("%s", romanNum.roman[3].c_str());
            div = 0;
            break;

        case 10:
            result.append(romanNum.roman[4]);
            //printf("%s", romanNum.roman[4].c_str());
            div = 0;
            break;
    }
    if (div > 0)
        factory(div);
    return result;
}

int lookUp(char c) {
    switch (c) {
        case 'I':
            return 1;
        case 'V':
            return 5;
        case 'X':
            return 10;
        case 'L':
            return 50;
        case 'C':
            return 100;
        case 'D':
            return 500;
        case 'M':
            return 1000;
        default:
            return 0;
    }

}

int reverseFac(string s) {
    // check constraint
    int len = s.length();
    if (len < 1 || len > 15)
        throw std::invalid_argument("Invalid Input");
    int idx = 0;

    int res = 0;


    while (idx < len) {
        int curr = lookUp(s[idx++]);
        printf("curr : %d", curr);
        int nxt = lookUp(s[idx]);
        printf(" next:  %d\n", nxt);


        int gap = nxt - curr;
        if (gap == 4  || gap == 9 || gap == 40 || gap == 90 || gap == 400 || gap == 900) {
            res += gap;
            //printf("Res activate when couple: %d \n",res);
            idx++;
        }


        else {
            res += curr;
            //printf("Res default: %d \n", res);
        }

    }


    return res;
}
