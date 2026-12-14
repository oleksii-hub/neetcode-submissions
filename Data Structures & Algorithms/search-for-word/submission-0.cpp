class Solution {
public:
    bool exist(vector<vector<char>>& board, string word) {
        if (board.empty()) return false;

        std::size_t lastIdx = word.size() - 1;
        std::size_t rows = board.size();
        std::size_t cols = board[0].size();
        std::vector<bool> visited(rows * cols, false);

        auto dfs = [&] (this auto& self, std::size_t r, std::size_t c, std::size_t k) -> bool
        {
            if (r < 0 || r >= rows || c < 0 || c >= cols)
                return false;
 
            if (visited[r * cols + c]) return false;

            if (board[r][c] != word[k]) {
                return false;
            }

            if (k == lastIdx) return true;

            visited[r * cols + c] = true;
            if (self(r - 1, c, k + 1)) return true;
            if (self(r + 1, c, k + 1)) return true;
            if (self(r, c - 1, k + 1)) return true;
            if (self(r, c + 1, k + 1)) return true;

            visited[r * cols + c] = false;
            return false;
        };

        for (auto r = 0; r < rows; ++r)
            for (auto c = 0; c < cols; ++c)
                if (dfs(r, c, 0)) return true;

        return false;
    }
};
