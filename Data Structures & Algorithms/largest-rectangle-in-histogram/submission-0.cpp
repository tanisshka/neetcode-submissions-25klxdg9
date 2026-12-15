class Solution {
private:
    vector<int> pseArray(vector<int> arr){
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

    vector<int> nseArray(vector<int> arr){
        stack<int> st;
        int n=arr.size();
        vector<int> nse (n, -1);

        for(int i=n-1;i>=0;i--){
            while(!st.empty() && arr[st.top()]>=arr[i]){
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
    int largestRectangleArea(vector<int>& heights) {
        vector<int> pse=pseArray(heights);
        vector<int> nse=nseArray(heights);
        int maxArea=INT_MIN;

        for(int i=0;i<heights.size();i++){
            int left=i-pse[i];
            int right=nse[i]-i-1;

            int width=left+right;

            int area=width*heights[i];

            maxArea=max(maxArea,area);

        }

        return maxArea;
    }
};
