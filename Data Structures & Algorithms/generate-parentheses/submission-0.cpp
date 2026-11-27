class Solution {
public:
    vector<string> generateParenthesis(int n) {
        std::vector<std::string> result;

        // (()(
        std::size_t open = 0;
        std::size_t close = 0;
        std::string path;
        
        auto dfs = [&](this auto& self) -> void
        {
            if (open == n && close == n) {
                result.push_back(path);
                return;
            }

            if (open < n) {
                path.push_back('(');
                ++open;
                self();
                path.pop_back();
                --open;
            }

            if (close < open) {
                path.push_back(')');
                ++close;
                self();
                path.pop_back();
                --close;
            }
        };

        dfs();

        return result;
    }
};
