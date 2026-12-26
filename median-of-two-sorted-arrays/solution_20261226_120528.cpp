#include <algorithm>
#include <limits>
#include <vector>

class Solution {
public:
    double findMedianSortedArrays(std::vector<int>& nums1, std::vector<int>& nums2) {
        if (nums1.size() > nums2.size()) {
            return findMedianSortedArrays(nums2, nums1);
        }

        const int m = static_cast<int>(nums1.size());
        const int n = static_cast<int>(nums2.size());
        const int half = (m + n + 1) / 2;

        int lo = 0;
        int hi = m;
        constexpr int NEG_INF = std::numeric_limits<int>::min();
        constexpr int POS_INF = std::numeric_limits<int>::max();

        while (lo <= hi) {
            const int i = lo + (hi - lo) / 2;
            const int j = half - i;

            const int maxLeftA = (i == 0) ? NEG_INF : nums1[i - 1];
            const int minRightA = (i == m) ? POS_INF : nums1[i];
            const int maxLeftB = (j == 0) ? NEG_INF : nums2[j - 1];
            const int minRightB = (j == n) ? POS_INF : nums2[j];

            if (maxLeftA <= minRightB && maxLeftB <= minRightA) {
                const int maxLeft = std::max(maxLeftA, maxLeftB);
                if ((m + n) % 2 == 1) {
                    return static_cast<double>(maxLeft);
                }
                const int minRight = std::min(minRightA, minRightB);
                return (maxLeft + minRight) / 2.0;
            } else if (maxLeftA > minRightB) {
                hi = i - 1;
            } else {
                lo = i + 1;
            }
        }

        return 0.0;
    }
};