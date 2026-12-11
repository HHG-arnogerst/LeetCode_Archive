#include <iostream>
#include <ostream>
#include "math.h"
#include "stdio.h"
#include "vector"
using std::vector;

bool isPalindrome(int x);
vector<int> sliceNum(int x);
int getTail(int x);
int getHead(int x,int div);
int getLength(int x);
int main() {
    int input = -12321;

    /*if (isPalindrome(input)) {
        printf("Palindrome\n");
    }*/
    /*vector<int> nums = sliceNum(input);
    for (int i = 0; i < nums.size(); i++) {
        printf("%d ", nums[i]);
    }*/
    /*int len = getLength(input);
    int div = pow(10, len-1);
    printf("%d\n", div);
    for (int i = 0; i <len/2; i++) {
        printf("Head: %d ",getHead(input,div));
        printf("Tail: %d ",getTail(input));

        input = (input %div) /10;
        div /=100;

    }*/
    if (isPalindrome(input)) {
        printf("Palindrome\n");
    }
}

bool isPalindrome(int x) {
    if (x < 0) {
        return false;
    }
    int len = getLength(x);
    int div = pow(10, len-1);
    printf("%d\n", len);
    //printf("%d\n", div);
    for (int i = 0; i <len/2; i++) {
        printf("Head: %d ",getHead(x,div));
        printf("Tail: %d ",getTail(x));

        if (getHead(x,div) != getTail(x))
            return false;


        x = (x %div) /10;
        div /=100;

    }
    return true;
}
vector<int> sliceNum(int x) {
    vector<int> res;
    while (x>0) {
        res.push_back(x%10);
        x/=10;
    }
    return res;
}
int getTail(int x) {
    return x%10;
}
int getHead(int x,int div) {
    int res = x / div;
    return res;
}
int getLength(int x) {
    int count = 0;
    while (x>0) {
        count++;
        x/=10;
    }
    return count;
}