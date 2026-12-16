#include <cassert>

class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};

        std::array<std::string, 8> k_chars {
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

        auto getChar = [&] (std::size_t i) -> const std::string& {
            char digit = digits[i];
            assert(digit >= '2' && digit <= '9');
            const auto idx = static_cast<std::size_t>(digit - '0') - 2;
            return k_chars[idx];
        };

        auto dfs = [&] (this auto& self, std::size_t start) -> void {
            if (path.size() == digits.size()) {
                result.push_back(path);
                return;
            }

            for (std::size_t i = start; i < digits.size(); ++i) {
                const auto& chars = getChar(i);
                for (char ch : chars) {
                    path.push_back(ch);
                    self(i + 1);
                    path.pop_back();
                }
            }
        };

        dfs(0);

        return result;
    }
};
