/* 

Optimized Approch : Written and Dry Run in Register

*/


#include<bits/stdc++.h>
using namespace std;

class DisjointSet{
    public:
    // step 1 : will create 3 vectors which helps us to know the universal parent and help in unionRank and UnionSize
    vector<int>rank , parent ,size;

    // step 2 : Parameterized Constructor of DisjointSet class
    DisjointSet(int n){ // n represent's the total no of node's this Disjoint set will be having
        // step 3 : Resize rank , parent ,size vector by taking them as size =  n+1 , kyoki what if hm indexing 1 se le rhe hai and (n+1) will work for both 0 and 1 based indexing
        rank.resize(n+1, 0);
        parent.resize(n+1);
        size.resize(n+1 ,1); // intially single node parent of itself will have size as 1
        // now assign initially parent vector each node to itself with thier index no 
        for(int i = 0 ;i<=n ; i++){
            parent[i] = i;
        }
    }

    // Method to find the parent of current node in connected component or any DSU data stucture node
    int findParent(int node){
        if(node == parent[node]){
            return node;
        }
        return parent[node] = findParent(parent[node]);
    }


    // Method for unionByRank (here we are given 2 node's and are asked to make them as single component with the help of rank vector)
    void UnionByRank(int u , int v){
        // step 1 : if dono ka parent agr same hai to no need to do unionByRank() -> as they are already come's under a single component
        int UltimParentU = findParent(u);
        int UltimParentV = findParent(v);
        // Simply backtrack from this method , no need to do anyrhing
        if(UltimParentU == UltimParentV) return;
        // step 2 : agr to u(ultimateParent) ki rank jada hai v(ultimateParent) se to v(ultimateParent) ka parent u(ultimateParent) bn jayega lekin u ki rank increase nhi hogi
        else if(rank[UltimParentU] > rank[UltimParentV]){
            parent[UltimParentV] = UltimParentU;
        }
        // step 3 : same for if V ka ultimate parent ki rank jada hai u ke ultimate parent ki rank se
        else if(rank[UltimParentV] > rank[UltimParentU]){
            parent[UltimParentU] = UltimParentV;
        }
        // step  : baaki ek akhri case bachha , if dono ke ultimate parent ki rank same hai to dono mai se kisi ek ko ko dusre ke ultimate parent se attach krke new ultimate parent ki rank bda do
        else{
            //  sidha simply assign kra de u ya v ko dusre ke ultimate parent se
            parent[UltimParentV] = UltimParentU;
            rank[UltimParentU]++; 
        }
    }


    // UnionBySize() func to answer Main question in constant T.C
    void UnionBySize(int u , int v){
        // step 1 : to find the ultimate parent of both node
        int ultim_u = findParent(u);
        int ultim_v = findParent(v);
        // agr to dono ke parent same hai to we don't need to do unionBySize() -> as it is already done 
        if(ultim_u == ultim_v) return;
        int size_u = size[ultim_u];
        int size_v = size[ultim_v];
        // Ab kisi ek ultimate parent ka size jad ho 
        if(size_u > size_v){
            size[ultim_u] += size[ultim_v];
            parent[ultim_v] = ultim_u;    
        }
        else{ // baki agr dusra ka size bda ho ya equal ho dono case mai else work kr jayega
            size[ultim_v] += size[ultim_u];
            parent[ultim_u] = ultim_v;
        }
    }

};



class Solution {
    private:
    bool ValidateRowCol(int nrow , int ncol ,int n){
        return nrow>=0 && nrow<n && ncol>=0 && ncol<n;
    }
public:
    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        // step 0 : make object of size(n) for disjointSet class
        DisjointSet ds(n*n);

        // step 1 : ab given input 2d grid ko iterate kr aur jaha-jaha 1 hai uske liye uske 4 neighbour explore kr and unko UnionBysize() mai call krde via NodeNo
        vector<int>drow = {-1 , 0 , 1 , 0}; 
        vector<int>dcol = {0 , 1 ,0 ,-1};
        for(int i = 0 ;i<n ; i++){
            for(int j = 0 ; j<n ; j++){
                // if grid[i][j] == 0 , skip this iteration
                if(grid[i][j] == 0) continue;
                else{
                    for(int k = 0 ; k< 4 ; k++){
                        int nrow = i + drow[k];
                        int ncol = j + dcol[k];
                        if(ValidateRowCol(nrow , ncol , n) && grid[nrow][ncol] == 1){
                            // means will call for their union using their node no
                            int nodeno = i*n + j;
                            int adjnodeno = nrow*n + ncol;
                            //  now call for unionBySize()
                            ds.UnionBySize(nodeno , adjnodeno);
                        }
                    }
                }
            }
        } 

        // step 2 : now iterate over input 2d vector , where we got 0 , will make it 1 and will iterate over 4 direction to look for 1 and if any direction be 1 will add its universal parent to set and after that will do sum of universal parent size and store it in maxSize 
        int maxSize = 0;
        for(int i = 0 ;i<n ; i++){
            for(int j = 0 ; j<n ; j++){
                if(grid[i][j] == 1) continue;
                else{ // means 0 then
                    unordered_set<int>st; 
                    for(int k = 0 ; k< 4 ; k++){
                        int nrow = i + drow[k];
                        int ncol = j + dcol[k];
                        if(ValidateRowCol(nrow , ncol , n) && grid[nrow][ncol] == 1){
                            int nodeno = nrow*n + ncol;
                            int parentnode = ds.findParent(nodeno);
                            st.insert(parentnode);
                        }
                    }

                    // now do the sum of st using size vector 
                    int sum = 0;
                    for(auto it : st){
                        sum+= ds.size[it];
                    }
                    
                    maxSize = max(maxSize , sum + 1); // +1 for converting at most one 0 -> 1

                }
            }
        }
        // VV IMP EDGE CASE : What if grid mai sare cell pai 1 present hai no 0 , is present -> so in this case mai hr CellNo pai iterate karunga and will store the size of its ultimate parent size using size vector and will update maxSize variable
        for(int i = 0 ;i< n*n ; i++){ // iterating over all CellNo
            maxSize = max (maxSize , ds.size[ds.findParent(i)]);

        }

        return maxSize;

    }
};