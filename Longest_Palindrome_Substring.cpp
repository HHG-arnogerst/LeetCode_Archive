#include <vector>
#include <string>
using std::string, std::vector;
class Solution {
public:
    bool is_even(int n){
        return (n%2 ==0) ? true : false;
    }
    bool isPalindrome(string s,int l_idx,int r_idx){
        while(l_idx < r_idx){
            if(s.at(l_idx) != s.at(r_idx)){
                return false;
                break;
            }
            l_idx ++;
            r_idx --;
    

        }
        return true;
    }
    vector<int> findIndexChar(string s, char c,int st,int en){
        vector<int> indexes;
        if(st>=0 && en<s.length()){
            for(int i =st ; i<=en;i++){
                if (s.at(i) == c) 
                    indexes.push_back(i);
            }
        }
        
        return indexes;
    }
    int bestOf(int a,int b){
        return (a>b) ? a : b;
    }
    
    string longestPalindrome(string s) {
        int len = s.length();
        ///
        if (isPalindrome(s,0,len-1)) 
            return s;
        ///
        int left = 0;
        int max = 0;
        std::string res;
        /// base case
        res =s.substr(left,left+1);
        while(left<len){
            vector<int> idxes = findIndexChar(s, s.at(left), left + 1, len - 1);
            for(int i = idxes.size()-1; i>=0; i--){
                int right = idxes[i];

                if((right -left +1 )<=max)
                    break;
                
                if(isPalindrome(s,left,right)){
                    int curr_len = right -left +1;
                    max = curr_len;
                    res = s.substr(left,curr_len);
                    break;
                }
            }
            left++;
        }

        return res;
    }
};