class Disjoint {
    public:
        vector<int> parent , rank , size;
        Disjoint(int n) {
            rank.resize(n+1 , -1);
            parent.resize(n+1);
            size.resize(n+1 , 1);
            for(int i=0 ; i<=n ; i++) {
                parent[i] = i;
            }
        }

        int findParent(int node) {
            if(node == parent[node]) {
                return node;
            }

            return parent[node] = findParent(parent[node]);
        }

        void unionByRank(int u , int v) {
            int ulp_u = findParent(u);
            int ulp_v = findParent(v);

            if(ulp_u == ulp_v) return;

            if(rank[ulp_u] < rank[ulp_v]) {
                parent[ulp_u] = ulp_v;
            }
            else if(rank[ulp_u] > rank[ulp_v]) {
                parent[ulp_v] = ulp_u;
            }
            else {
                parent[ulp_v] = ulp_u;
                rank[ulp_u]++;
            }
        }

        void unionBySize(int a , int b) {
            int ulp_u = findParent(a);
            int ulp_v = findParent(b);

            if(ulp_u == ulp_v) return;

            if(size[ulp_u] < size[ulp_v]) {
                parent[ulp_u] = ulp_v;
                size[ulp_v] += size[ulp_u];
            }
            else {
                parent[ulp_v] = ulp_u;
                size[ulp_u] += size[ulp_v];
            }
        }
};

class Solution {
public:
    int removeStones(vector<vector<int>>& stones) {
        int maxRow = 0;
        int maxCol = 0;
        int n = stones.size();
        for(auto it : stones) {
            maxRow = max(maxRow , it[0]);
            maxCol = max(maxCol , it[1]);
        }

        Disjoint ds(maxRow + maxCol + 1);
        unordered_map<int , int> stonesStore;
        for(auto it : stones) {
            int nodeRow = it[0];
            int nodeCol = it[1] + maxRow + 1;
            ds.unionBySize(nodeRow , nodeCol);
            stonesStore[nodeRow] = 1;
            stonesStore[nodeCol] = 1;
        }

        int count = 0;
        for(auto it : stonesStore) {
            if(ds.findParent(it.first) == it.first) {
                count++;
            }
        }

        return n - count;
    }
};