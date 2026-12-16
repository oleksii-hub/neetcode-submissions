#include <cassert>

class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};

        static constexpr std::array<std::string_view, 10> k_letters {
            "",
            "",
            "abc",
            "def",
            "ghi",
            "jkl",
            "mno",
            "pqrs",
            "tuv",
            "wxyz"
        };

        std::vector<std::string> result;
        std::string path;
        path.reserve(digits.size());

        auto idx = [] (char ch) -> std::size_t {
            return static_cast<std::size_t>(ch - '0');
        };

        auto dfs = [&] (this auto& self, std::size_t k) -> void {
            if (path.size() == digits.size()) {
                result.push_back(path);
                return;
            }

            for (const char ch : k_letters[idx(digits[k])]) {
                path.push_back(ch);
                self(k + 1);
                path.pop_back();
            }
        };

        dfs(0);

        return result;
    }
};
