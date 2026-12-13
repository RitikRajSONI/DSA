class Solution {
public:
    char shift(char c, int x){
        return c+x;
    }
    string replaceDigits(string s) {
        int n=s.size();
        for(int i=1; i<n; i+=2){
            s[i] = shift(s[i-1],s[i]-'0');
        }
        return s;
    }
};