class Solution {
private:
    vector<int> leftMaxArray(vector<int> nums){
        vector<int> leftMax;
        stack<int> st;

        for(int i=0;i<nums.size();i++){
            while(!st.empty() && st.top()<nums[i]){
                st.pop();
            }
            if(st.empty()){
                leftMax.push_back(-1);
                st.push(nums[i]);
            }else{
                leftMax.push_back(st.top());
            }
        }
        return leftMax;
    }

    vector<int> rightMaxArray(vector<int> nums){
        stack<int> st;
        int n=nums.size();
        vector<int> rightMax(n ,-1);

        for(int i=n-1;i>=0;i--){
            while(!st.empty() && st.top()<nums[i]){
                st.pop();
            }

            if(st.empty()){
                rightMax[i]=-1;
                st.push(nums[i]);
            }else{
                rightMax[i]=st.top();
            }
        }
        return rightMax;
    }
public:
    int trap(vector<int>& height) {
        vector<int> leftMax=leftMaxArray(height);
        vector<int> rightMax=rightMaxArray(height);

        int trap=0;

        for(int i=0;i<height.size();i++){
            if(height[i]<leftMax[i] && height[i]<rightMax[i]){
                trap+=min(leftMax[i],rightMax[i])-height[i];
            }
        }

        return trap;
    }
};
