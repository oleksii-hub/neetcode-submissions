class Solution {
public:
    bool exist(std::vector<std::vector<char>>& board, std::string word) {
        const int rows = static_cast<int>(board.size());
        const int cols = static_cast<int>(board[0].size());
        if (word.size() > rows * cols) return false;

        std::vector<std::uint8_t> visited(board.size() * board[0].size(), 0);

        const auto index = [cols](int r, int c) { return static_cast<std::size_t>(r * cols + c); };
        const auto cell  = [&board](int r, int c) {
            return board[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)];
        };

        // Coordinates are signed (they legitimately reach -1); k is unsigned (never negative).
        auto dfs = [&](this auto& self, int r, int c, std::size_t k) -> bool {
            if (r < 0 || r >= rows || c < 0 || c >= cols) return false;

            if (visited[index(r, c)] || cell(r, c) != word[k]) return false;

            if (k + 1 == word.size()) return true;

            visited[index(r, c)] = 1;
            const bool found = self(r - 1, c, k + 1) || self(r + 1, c, k + 1)
                            || self(r, c - 1, k + 1) || self(r, c + 1, k + 1);
            visited[index(r, c)] = 0;
            return found;
        };

        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (dfs(r, c, 0)) return true;

        return false;
    }
};
