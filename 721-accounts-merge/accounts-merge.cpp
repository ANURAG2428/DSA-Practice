/* 

Optimized Approch : Whole approch and dry run written in register

*/

#include<bits/stdc++.h>
using namespace std;


// step 0 : import DSU class , as we will be using Disjoint Set concept 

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
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();

        // step 1 : create a disjointSet class object of size n
        DisjointSet ds(n);
        
        // step 2 : now will iterate over accounts 2d vector and will push all the string with their index no , which have'nt been pushed in map and if any string is already in map , means this email index list belong to same person so will do their union
        unordered_map<string , int > mpp;
        for(int i = 0 ; i<n ; i++){
            for(int j = 1 ; j<accounts[i].size() ; j++){ // Note - each list will be iterated from 1st index
                if(mpp.find(accounts[i][j]) == mpp.end()){ // means not yet pushed in map
                    mpp.insert({accounts[i][j] , i});
                }   
                else{ // means this string is already assigned with some index in map , so we need to do unionBySize() of disjoint set
                    int idx = mpp[accounts[i][j]];
                    ds.UnionBySize(idx , i );
                }
            }
        } 

        // step 3 : now ab mene connected components bna diye hai index's ke and mera map store kr rha hai universal parent of  every emailid . Now will create N vectors which will store the email of particular index's . 
        vector<vector<string>>NewEmailVectors(n);
        // iterate over map to store email to their respective vector 
        for(auto it : mpp){
            string email = it.first;
            int idx = it.second;
            int rootIdx = ds.findParent(idx); //  Ultimate parent nikaalo (as union By size has updated the string parent )

             NewEmailVectors[rootIdx].push_back(email); //  Root vector mein daalo
        }

        // step 4 : now ab ek ans vector bna of 2d vector string type ki and ab input accounts vector ko dubara iterate kr and each time create a new temp vector usme hr accounts vector ka starting 0th index string daal -> then push krde us index mai stored NewEmailVectors sort krke and at the end ans return kra de
        vector<vector<string>>ans;
        for(int i = 0 ; i<n ; i++){
            if(NewEmailVectors[i].empty()) continue; // skip this iteration
            vector<string>temp;
            temp.push_back(accounts[i][0]);
            sort(NewEmailVectors[i].begin() , NewEmailVectors[i].end() ); // sort in ascending order
            for(auto it : NewEmailVectors[i]){
                temp.push_back(it);
            }
            ans.push_back(temp);
        }      
        return ans;
    }
};