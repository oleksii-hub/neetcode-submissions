class Solution {
public:
    vector<string> generateParenthesis(int n) {
        const auto N = static_cast<std::size_t>(n);

        std::size_t catalan = 1;
        for (std::size_t k = 0; k < N; ++k)
            catalan = catalan * 2 * (2 * k + 1) / (k + 2);

        std::vector<std::string> result;
        result.reserve(catalan);

        std::size_t open = 0;
        std::size_t close = 0;
        std::string path;
        path.reserve(N * 2);

        auto dfs = [&](this auto& self, std::size_t open, std::size_t close) -> void {
            if (path.size() == 2 * N) {
                result.push_back(path);
                return;
            }

            if (open < N) {
                path.push_back('(');
                self(open + 1, close);
                path.pop_back();
            }

            if (close < open) {
                path.push_back(')');
                self(open, close + 1);
                path.pop_back();
            }
        };

        dfs(0, 0);

        return result;
    }
};
