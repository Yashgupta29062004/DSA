class Solution {
public:
    vector<int>parent;
    vector<int>rank;
    int find(int x){
        if(x==parent[x]){
            return x;
        }
        return parent[x]=find(parent[x]);
    }
    void uion(int x,int y){
        int x_parent=find(x);
        int y_parent=find(y);
        if(x_parent==y_parent){
            return;
        }
        if(rank[x_parent]>rank[y_parent]){
            parent[y_parent]=x_parent;
        }
        else if(rank[x_parent]<rank[y_parent]){
            parent[x_parent]=y_parent;

        }
        else{
            parent[x_parent]=y_parent;
            rank[y_parent]++;
        }
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n=s.length();
        parent.resize(n,0);
        for(int i=0;i<n;i++){
            parent[i]=i;
        }
        rank.resize(n,0);
        for(auto &p:pairs){
            uion(p[0],p[1]);
             
        }
        unordered_map<int,vector<int>>mp;
        for(int i=0;i<n;i++){
            int papa=find(i);
            mp[papa].push_back(i);
        }
        for(auto&[papa,ind]:mp){
            string chars;
            for(int &idx:ind){
                chars+=s[idx];
            }
            sort(begin(chars),end(chars));
            for(int k=0;k<ind.size();k++){
                int idx=ind[k];
                s[idx]=chars[k];
            }

        }
        return s;
    }
};