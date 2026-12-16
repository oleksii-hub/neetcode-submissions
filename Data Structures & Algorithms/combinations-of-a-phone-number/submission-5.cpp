class Solution {
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};

        static constexpr std::array<std::string_view, 10> kLetters{
            "", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

        std::vector<std::string> result{""};
        for (const char d : digits) {
            const auto letters = kLetters[static_cast<std::size_t>(d - '0')];
            std::vector<std::string> next;
            next.reserve(result.size() * letters.size());

            for (const auto& prefix : result)
                for (const char ch : letters)
                    next.push_back(prefix + ch);

            result = std::move(next);
        }

        return result;
    }
};
