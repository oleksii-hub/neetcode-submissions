#include <ranges>

class Solution {
public:
    vector<vector<string>> partition(string s) {
        std::vector<std::vector<std::string>> result;
        std::vector<std::string> path;
        std::size_t n = s.size();

        auto isPalindrome = [&s] (std::size_t j, std::size_t i) -> bool {
            while (j < i) {
                if (s[j] != s[i])
                    return false;

                ++j;
                --i;
            }

            return true;
        };

        auto dfs = [&] (this auto& self, std::size_t start)
        {
            if (start == n)
            {
                result.push_back(path);
                return;
            }

            std::size_t i = start;
            for (std::size_t i = start; i < n; ++i) {
                if (isPalindrome(start, i)) {
                    path.push_back(s.substr(start, i - start + 1));
                    self(i + 1);
                    path.pop_back();
                }
            }
        };

        dfs(0);

        return result;
    }
};
