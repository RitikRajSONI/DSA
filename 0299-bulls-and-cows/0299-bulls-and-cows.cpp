class Solution {
public:
    string getHint(string secret, string guess) {
        int bulls = 0, cows = 0;
        int mp[10] = {0};

        // Pass 1: Count bulls and record unmatched secret digits
        for (int i = 0; i < secret.size(); i++) {
            if (secret[i] == guess[i]) {
                bulls++;
            } else {
                mp[secret[i] - '0']++;
            }
        }

        // Pass 2: Count cows from remaining non-bull positions
        for (int i = 0; i < guess.size(); i++) {
            if (secret[i] != guess[i] && mp[guess[i] - '0'] > 0) {
                cows++;
                mp[guess[i] - '0']--;
            }
        }

        return to_string(bulls) + "A" + to_string(cows) + "B";
    }
};
