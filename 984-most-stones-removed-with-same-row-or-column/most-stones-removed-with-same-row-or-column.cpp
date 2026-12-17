/*

Optimized Approch : Explained and Dry run in register

*/

#include <bits/stdc++.h>
using namespace std;

class DisjointSet {
public:
    // step 1 : will create 3 vectors which helps us to know the universal
    // parent and help in unionRank and UnionSize
    vector<int> rank, parent, size;

    // step 2 : Parameterized Constructor of DisjointSet class
    DisjointSet(int n) { // n represent's the total no of node's this Disjoint
                         // set will be having
        // step 3 : Resize rank , parent ,size vector by taking them as size =
        // n+1 , kyoki what if hm indexing 1 se le rhe hai and (n+1) will work
        // for both 0 and 1 based indexing
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        size.resize(
            n + 1,
            1); // intially single node parent of itself will have size as 1
        // now assign initially parent vector each node to itself with thier
        // index no
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    // Method to find the parent of current node in connected component or any
    // DSU data stucture node
    int findParent(int node) {
        if (node == parent[node]) {
            return node;
        }
        return parent[node] = findParent(parent[node]);
    }

    // Method for unionByRank (here we are given 2 node's and are asked to make
    // them as single component with the help of rank vector)
    void UnionByRank(int u, int v) {
        // step 1 : if dono ka parent agr same hai to no need to do
        // unionByRank() -> as they are already come's under a single component
        int UltimParentU = findParent(u);
        int UltimParentV = findParent(v);
        // Simply backtrack from this method , no need to do anyrhing
        if (UltimParentU == UltimParentV)
            return;
        // step 2 : agr to u(ultimateParent) ki rank jada hai v(ultimateParent)
        // se to v(ultimateParent) ka parent u(ultimateParent) bn jayega lekin u
        // ki rank increase nhi hogi
        else if (rank[UltimParentU] > rank[UltimParentV]) {
            parent[UltimParentV] = UltimParentU;
        }
        // step 3 : same for if V ka ultimate parent ki rank jada hai u ke
        // ultimate parent ki rank se
        else if (rank[UltimParentV] > rank[UltimParentU]) {
            parent[UltimParentU] = UltimParentV;
        }
        // step  : baaki ek akhri case bachha , if dono ke ultimate parent ki
        // rank same hai to dono mai se kisi ek ko ko dusre ke ultimate parent
        // se attach krke new ultimate parent ki rank bda do
        else {
            //  sidha simply assign kra de u ya v ko dusre ke ultimate parent se
            parent[UltimParentV] = UltimParentU;
            rank[UltimParentU]++;
        }
    }

    // UnionBySize() func to answer Main question in constant T.C
    void UnionBySize(int u, int v) {
        // step 1 : to find the ultimate parent of both node
        int ultim_u = findParent(u);
        int ultim_v = findParent(v);
        // agr to dono ke parent same hai to we don't need to do unionBySize()
        // -> as it is already done
        if (ultim_u == ultim_v)
            return;
        int size_u = size[ultim_u];
        int size_v = size[ultim_v];
        // Ab kisi ek ultimate parent ka size jad ho
        if (size_u > size_v) {
            size[ultim_u] += size[ultim_v];
            parent[ultim_v] = ultim_u;
        } else { // baki agr dusra ka size bda ho ya equal ho dono case mai else
                 // work kr jayega
            size[ultim_v] += size[ultim_u];
            parent[ultim_u] = ultim_v;
        }
    }
};

class Solution {
public:
    int removeStones(vector<vector<int>>& stones) {

        // step 1 : find no of row's and col's in stone's 2d vector and find the
        // no of stone's using Stones 2d vector to know "N"
        int Maxrow = 0, Maxcol = 0, n = 0;
        for (auto& it : stones) {
            Maxrow = max(Maxrow, it[0]);
            Maxcol = max(Maxcol, it[1]);
            n++;
        }

        // step 2 : create a object of disjoint set for total node's (which are
        // no of rows and shifted col)
        DisjointSet ds(Maxrow + Maxcol + 1); // +1 for safety

        // step 3 : iterate over stone's 2d vector to form connected component
        // and store all the unique row and col in map to further count connect
        // components
        unordered_map<int, int> mpp;
        for (auto it : stones) {
            int noderowno = it[0];
            int nodecolno = Maxrow + it[1] + 1;
            // make connected component of it
            ds.UnionBySize(
                noderowno,
                nodecolno); // stones 2d vector contain position of stone ,
                            // which act as edge between row and col
            // mark it in mpp
            mpp[noderowno] = 1;
            mpp[nodecolno] = 1;
        }

        // step 4 : count connected component's using mpp which have all the
        // unique row and col markes as 1 which are there used to make connected
        // component's and hr kisi ka parent find karo and jiska bhi parent vo
        // nodeno iteself hua means it's a connected component and cnt++
        int cnt = 0;
        for (auto& it : mpp) {
            if (ds.findParent(it.first) == it.first) {
                cnt++;
            }
        }

        // Max stone's removed = Total no of stone's - Total no of connected
        // component
        return n - cnt;
    }
};