class Solution {
private:
    vector<int> prevSmallerElement(vector<int> arr){
        stack<int> st;
        vector<int> pse;

        for(int i=0;i<arr.size();i++){
            while(!st.empty() && arr[st.top()]>=arr[i]){
                st.pop();
            }

            if(st.empty()){
                pse.push_back(-1);
            }else{
                pse.push_back(st.top());
            }

            st.push(i);
        }

        return pse;
    }


    vector<int> nextSmallerElement(vector<int> arr){
        stack<int> st;
        int n=arr.size();
        vector<int> nse (n,-1);

        for(int i=n-1;i>=0;i--){
            while(!st.empty() && arr[st.top()]>arr[i]){
                st.pop();
            }

            if(st.empty()){
                nse[i]=n;
            }else{
                nse[i]=st.top();
            }

            st.push(i);
        }

        return nse;

    }
public:
    int sumSubarrayMins(vector<int>& arr) {
        int mod=1e9 + 7;

        vector<int> pse= prevSmallerElement(arr);
        vector<int> nse= nextSmallerElement(arr);

        long long sum=0;

        for(int i=0;i<arr.size();i++){
            long long left= i - pse[i];
            long long right= nse[i] - i;

            long long contribution= (left*right*arr[i]) % mod;

            sum=(sum+contribution)% mod;
        }

        return sum;
    }
};
