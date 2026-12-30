class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> result;
        std::vector<string> path;

        constexpr std::size_t kMaxN = 8;
        std::bitset<kMaxN> dirtyColumns;
        std::bitset<2 * kMaxN - 1> dirtyDiag;      // '\'  ID: r - c + n - 1
        std::bitset<2 * kMaxN - 1> dirtyAntiDiag;  // '/'  ID: r + c
        std::string rowStr(n, '.');

        auto dfs = [&](this auto& self, int row) -> void {
            if (row == n) {
                result.push_back(path);
                return;
            }

            for (int col = 0; col < n; ++col)
            {
                std::size_t diagIdx = row - col + n - 1;
                std::size_t antiDiagIdx = row + col;
                if (dirtyColumns.test(col) || dirtyDiag.test(diagIdx) || dirtyAntiDiag.test(antiDiagIdx))
                    continue;

                rowStr[col] = 'Q';
                path.push_back(rowStr);
                rowStr[col] = '.';
                dirtyColumns.set(col);
                dirtyDiag.set(diagIdx);
                dirtyAntiDiag.set(antiDiagIdx);
                self(row + 1);
                path.pop_back();
                dirtyColumns.reset(col);
                dirtyDiag.reset(diagIdx);
                dirtyAntiDiag.reset(antiDiagIdx);
            }
        };

        dfs(0);

        return result;
    }
};
