class Solution {
public:
    vector<vector<string>> partition(string s) {
        std::vector<std::vector<std::string>> result;
        std::vector<std::string> path;
        const std::size_t n = s.size();

        auto isPalindrome = [&s] (std::size_t lo, std::size_t hi) -> bool {
            while (lo < hi) {
                if (s[lo] != s[hi])
                    return false;

                ++lo;
                --hi;
            }

            return true;
        };

        auto dfs = [&] (this auto& self, std::size_t start) -> void
        {
            if (start == n)
            {
                result.push_back(path);
                return;
            }

            for (std::size_t end = start; end < n; ++end) {
                if (isPalindrome(start, end)) {
                    path.push_back(s.substr(start, end - start + 1));
                    self(end + 1);
                    path.pop_back();
                }
            }
        };

        dfs(0);

        return result;
    }
};
