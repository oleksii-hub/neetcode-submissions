#include <ranges>

class Solution {
public:
    vector<vector<string>> partition(string s) {
        std::vector<std::vector<std::string>> result;
        std::vector<std::string> path;
        std::string current;

        auto isPalindrome = [&s] (std::size_t j, std::size_t i) -> bool {
            while (j < i) {
                if (s[j] != s[i])
                    return false;

                ++j;
                --i;
            }

            return true;
        };

        auto dfs = [&] (this auto& self, std::size_t start, std::size_t i)
        {
            if (start == s.size())
            {
                result.push_back(path);
                return;
            }

            while (i < s.size()) {
                if (isPalindrome(start, i)) {
                    path.push_back(s.substr(start, i - start + 1));
                    self(i + 1, i + 1);
                    path.pop_back();
                }

                ++i;
            }
        };

        dfs(0, 0);

        return result;
    }
};
