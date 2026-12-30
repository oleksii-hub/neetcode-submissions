class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        constexpr std::size_t kMaxN = 8;
        const auto N = static_cast<std::size_t>(n);

        vector<vector<std::string>> result;
        std::vector<std::string> board(N, std::string(N, '.'));

        std::bitset<kMaxN> cols;
        std::bitset<2 * kMaxN - 1> diag; // '\'  id: r - c + n - 1
        std::bitset<2 * kMaxN - 1> anti; // '/'  id: r + c

        auto dfs = [&](this auto& self, std::size_t r) -> void {
            if (r == N) {
                result.push_back(board);
                return;
            }

            for (std::size_t c = 0; c < n; ++c)
            {
                const std::size_t d = r - c + n - 1;
                const std::size_t a = r + c;

                if (cols.test(c) || diag.test(d) || anti.test(a))
                    continue;

                cols.set(c);
                diag.set(d);
                anti.set(a);
                board[r][c] = 'Q';

                self(r + 1);

                board[r][c] = '.';
                cols.reset(c);
                diag.reset(d);
                anti.reset(a);
            }
        };

        dfs(0);

        return result;
    }
};
