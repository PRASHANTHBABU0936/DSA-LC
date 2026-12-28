class Solution {
public:
    int minLights(vector<int>& lights) {
        int n=lights.size();
        vector<int> d(n+1);
        for(int i=0;i<n;i++){
            int v=lights[i];
            if(!v) continue;
            d[max(0,i-v)]++;
            d[min(n-1,i+v)+1]--;
        }
        int cur=0,len=0,res=0;
        for(int i=0;i<n;i++){
            cur+=d[i];
            if(cur){
                res+=(len+2)/3;
                len=0;
            } else len++;
        }
        return res+(len+2)/3;
    }
};