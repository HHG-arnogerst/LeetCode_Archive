#include "string"
using std::string;
class Solution {
public:
    int findCharIndex(char *res, char c,int len){
        for(int i =0;i <len;i++){
            if (c == res[i]) return i;
        }
        return -1;
    }
    bool isInWindow(char *res,char c,int len){
        for (int i = 0;i<len;i++){
            if (c == res[i]) return true;
        }
        return false;
    }
    void delCharInWin(char *res,int idx,int len){
        if(idx >=0 && idx<len){
            for(int i = idx;i<len-1;i++){
                res[i] = res[i+1];
            }
            res[len-1] = '\0';
        }

    }
    void addCharOnLeft(char *res,char c,int len){
        int curr = 0;
        while(curr<len && res[curr] != '\0'){
            curr++;
        }
        if(curr <len-1){
            res[curr] = c;
            res[curr+1] = '\0';
        }
    }
    int bestOf(int a,int b){
        return (a>b) ? a : b;
    }
    int lengthOfLongestSubstring(string s) {
        int len = s.length();
        int left = 0;
        int count = INT_MIN;
        char *res = (char *)malloc((len+1)*sizeof(char));
        res[0] = '\0';
        int tmp_char = 0;
        int max = 0;
        for (char right : s){
            int win_len = tmp_char - left;
            int idx = findCharIndex(res, right, win_len);
            if (idx != -1) {
                for (int i =0; i<= idx;i++) {
                    delCharInWin(res,0,win_len);
                    win_len--;
                }
                left +=idx+1;
            }
            
            addCharOnLeft(res,right,len+1);
            max = bestOf(max,tmp_char-left+1);
            tmp_char++;
        }
        free(res);
        return max;

    }

};