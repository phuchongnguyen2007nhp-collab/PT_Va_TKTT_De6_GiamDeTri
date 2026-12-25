class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        int n = nums.size();

        vector<vector<int>> result;
        vector<int> a(n);
        vector<int> dir(n, -1);

        // Khoi tao mang chi so
        for (int i = 0; i < n; i++) {
            a[i] = i;
        }

        while (true) {
            // Luu hoan vi hien tai
            vector<int> temp;

            for (int i = 0; i < n; i++) {
                temp.push_back(nums[a[i]]);
            }

            result.push_back(temp);

            // Tim phan tu di dong lon nhat
            int mobile = -1;
            int pos = -1;

            for (int i = 0; i < n; i++) {
                int j = i + dir[a[i]];

                if (j >= 0 && j < n &&
                    a[i] > a[j] && a[i] > mobile) {

                    mobile = a[i];
                    pos = i;
                }
            }

            // Khong con phan tu di dong
            if (pos == -1)
                break;

            // Doi cho hai phan tu lien ke
            int next = pos + dir[mobile];
            swap(a[pos], a[next]);

            // Dao huong cac phan tu lon hon mobile
            for (int i = 0; i < n; i++) {
                if (a[i] > mobile) {
                    dir[a[i]] = -dir[a[i]];
                }
            }
        }

        return result;
    }
};