#include "common.hpp"

using namespace std;

class Solution {
public:
    int earliestFinishTimeImpl(vector<int> &landStartTime, vector<int> &landDuration, vector<int> &waterStartTime,
                               vector<int> &waterDuration) {
        int et = 10000;
        for (int i = 0; i < landDuration.size(); i++) {
            et = min(et, landDuration[i] + landStartTime[i]);
        }

        int ans = 10000;
        for (int i = 0; i < waterDuration.size(); i++) {
            ans = min(ans, max(waterStartTime[i], et) + waterDuration[i]);
        }
        return ans;
    }

    int earliestFinishTime(vector<int> &landStartTime, vector<int> &landDuration, vector<int> &waterStartTime,
                           vector<int> &waterDuration) {
        return min(earliestFinishTimeImpl(landStartTime, landDuration, waterStartTime, waterDuration),
                   earliestFinishTimeImpl(waterStartTime, waterDuration, landStartTime, landDuration));
    }
};

int main() {
    Solution s;
    _print();
}
