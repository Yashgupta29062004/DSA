class Solution {
public:
    bool checkString(string s) {
        int n=s.length();
        int last_a=-1;
        int first_b=n;
        
        for(int i=0;i<n;i++){
            if(s[i]=='a'){
                last_a=i;
               
                
            }
            else if(s[i]=='b'&& first_b==n){
                first_b=i;
                continue;
            }

        }
        if(first_b>last_a){
            return true;
        }
        return false;
        
    }
};