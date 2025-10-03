class Solution {
public:
    // --- Paste the UnionFind class from above here ---
    class UnionFind {
    private:
        vector<int> parent;
        vector<int> rank;
        int count;
    public:
        UnionFind(vector<vector<char>>& grid) {
            int m = grid.size();
            int n = grid[0].size();
            count = 0;
            parent.resize(m * n);
            rank.resize(m * n, 0);
            for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) {
                    if (grid[i][j] == '1') {
                        int id = i * n + j;
                        parent[id] = id;
                        count++;
                    }
                }
            }
        }
        int find(int i) {
            if (parent[i] == i) return i;
            return parent[i] = find(parent[i]);
        }
        void unite(int i, int j) {
            int rootI = find(i);
            int rootJ = find(j);
            if (rootI != rootJ) {
                if (rank[rootI] > rank[rootJ]) {
                    parent[rootJ] = rootI;
                } else if (rank[rootI] < rank[rootJ]) {
                    parent[rootI] = rootJ;
                } else {
                    parent[rootJ] = rootI;
                    rank[rootI]++;
                }
                count--;
            }
        }
        int getCount() {
            return count;
        }
    };
    // --- End of pasted UnionFind class ---

    int numIslands(vector<vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) {
            return 0;
        }

        int m = grid.size();
        int n = grid[0].size();

        // 1. Initialize the UnionFind structure.
        // The constructor automatically sets the initial 'count'
        // to the total number of '1' cells.
        UnionFind uf(grid);

        // 2. Iterate through the grid to unite adjacent land cells
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                
                // If this cell is land
                if (grid[i][j] == '1') {
                    int id1 = i * n + j;

                    // Check neighbor DOWN
                    if (i + 1 < m && grid[i + 1][j] == '1') {
                        int id2 = (i + 1) * n + j;
                        uf.unite(id1, id2);
                    }
                    
                    // Check neighbor RIGHT
                    if (j + 1 < n && grid[i][j + 1] == '1') {
                        int id2 = i * n + (j + 1);
                        uf.unite(id1, id2);
                    }
                }
            }
        }

        // 3. The final count is managed by the UnionFind object
        return uf.getCount();
    }
};