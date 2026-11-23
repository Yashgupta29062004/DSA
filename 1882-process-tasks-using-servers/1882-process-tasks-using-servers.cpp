class Solution {
public:
    typedef pair<int,int>P;
    typedef tuple<long,int, int>T;

    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        
        int n=servers.size();
        int m=tasks.size();
        priority_queue<P,vector<P>,greater<P>>free_server;
        priority_queue<T,vector<T>,greater<T>>busy_server;
        for(int i=0;i<n;i++){
            free_server.push({servers[i],i});

        }
        vector<int>result(m);
        for(int i=0;i<m;i++){
            while(!busy_server.empty()&&get<0>(busy_server.top())<=i){
                auto[fintime,wt,idx]=busy_server.top();
                busy_server.pop();
                free_server.push({wt,idx});
                
            }
            if(free_server.empty()){
                auto[fintime,wt,idx]=busy_server.top();
                busy_server.pop();
                result[i]=idx;
                busy_server.push({fintime+tasks[i],wt,idx});
            }else{
                auto[wt,idx]=free_server.top();
                free_server.pop();
                result[i]=idx;
                busy_server.push({i+tasks[i],wt,idx});
            }
        }
        return result;


    }
};