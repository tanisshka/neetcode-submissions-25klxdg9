class Solution {
private:
    vector<int> leftMaxArray(vector<int> nums){
        vector<int> leftMax;
        int maxEl=INT_MIN;
        for(int i=0;i<nums.size();i++){
            maxEl=max(maxEl,nums[i]);
            leftMax.push_back(maxEl);
        }
        return leftMax;
    }

    vector<int> rightMaxArray(vector<int> nums){
        int n=nums.size();
        vector<int> rightMax(n,-1);
        int maxEl=INT_MIN;
        for(int i=n-1;i>=0;i--){
            maxEl=max(maxEl,nums[i]);
            rightMax[i]=maxEl;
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
